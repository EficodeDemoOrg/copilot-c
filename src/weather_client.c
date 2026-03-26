#include "weather_client.h"
#include "config_util.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>

/* Platform-specific includes for case-insensitive string comparison */
#ifdef _WIN32
    #define strcasecmp _stricmp
#else
    #include <strings.h>
#endif

/**
 * @brief City coordinates for OpenMeteo API (lat, long)
 */
typedef struct {
    const char* city;
    double latitude;
    double longitude;
} CityCoords;

/**
 * @brief Hardcoded city coordinates database for demo
 */
static const CityCoords CITY_DATABASE[] = {
    {"London", 51.5074, -0.1278},
    {"Paris", 48.8566, 2.3522},
    {"New York", 40.7128, -74.0060},
    {"Tokyo", 35.6762, 139.6503},
    {"Berlin", 52.5200, 13.4050},
    {"Amsterdam", 52.3676, 4.9041},
    {"Stockholm", 59.3293, 18.0686},
    {"Helsinki", 60.1695, 24.9354},
    {"Madrid", 40.4168, -3.7038},
    {"Rome", 41.9028, 12.4964},
    {NULL, 0.0, 0.0}
};

/**
 * @brief Buffer for CURL response
 */
typedef struct {
    char* data;
    size_t size;
} CurlBuffer;

/**
 * @brief Callback for CURL to write response data
 */
static size_t write_response_data(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    CurlBuffer* buf = (CurlBuffer*)userp;
    
    char* ptr = realloc(buf->data, buf->size + realsize + 1);
    if (!ptr) {
        fprintf(stderr, "Error: Not enough memory for CURL response\n");
        return 0;
    }
    
    buf->data = ptr;
    memcpy(&(buf->data[buf->size]), contents, realsize);
    buf->size += realsize;
    buf->data[buf->size] = 0;
    
    return realsize;
}

/**
 * @brief Get latitude and longitude for a city
 * 
 * @param city City name
 * @param latitude Output latitude
 * @param longitude Output longitude
 * @return WC_SUCCESS if found, WC_ERROR_NOT_FOUND otherwise
 */
static WcResult get_city_coordinates(const char* city, double* latitude, double* longitude) {
    if (!city || !latitude || !longitude) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    for (int i = 0; CITY_DATABASE[i].city != NULL; i++) {
        if (strcasecmp(CITY_DATABASE[i].city, city) == 0) {
            *latitude = CITY_DATABASE[i].latitude;
            *longitude = CITY_DATABASE[i].longitude;
            return WC_SUCCESS;
        }
    }
    
    return WC_ERROR_NOT_FOUND;
}

/**
 * @brief Get weather description from OpenMeteo weather code
 * 
 * @param weather_code Weather code from OpenMeteo API
 * @return Description string
 */
static const char* get_weather_description(int weather_code) {
    // WMO Weather interpretation codes
    // https://www.open-meteo.com/en/docs
    if (weather_code == 0) return "Clear sky";
    if (weather_code == 1 || weather_code == 2) return "Mainly clear";
    if (weather_code == 3) return "Overcast";
    if (weather_code == 45 || weather_code == 48) return "Foggy";
    if (weather_code == 51 || weather_code == 53 || weather_code == 55) return "Light drizzle";
    if (weather_code == 61 || weather_code == 63 || weather_code == 65) return "Rain";
    if (weather_code == 71 || weather_code == 73 || weather_code == 75) return "Snow";
    if (weather_code == 80 || weather_code == 81 || weather_code == 82) return "Rain showers";
    if (weather_code == 85 || weather_code == 86) return "Snow showers";
    if (weather_code == 95 || weather_code == 96 || weather_code == 99) return "Thunderstorm";
    return "Unknown conditions";
}

WcResult weather_client_get_weather(const char* city, WeatherData* weather_data) {
    if (!city || !weather_data) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    // Validate city name length
    if (strlen(city) > 255) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    // Get coordinates for city
    double latitude, longitude;
    WcResult coord_result = get_city_coordinates(city, &latitude, &longitude);
    if (coord_result != WC_SUCCESS) {
        fprintf(stderr, "Error: City '%s' not found in database\n", city);
        return coord_result;
    }
    
    // Build URL for OpenMeteo API
    char url[512];
    snprintf(url, sizeof(url),
             "https://api.open-meteo.com/v1/forecast?"
             "latitude=%.4f&longitude=%.4f"
             "&hourly=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m"
             "&temperature_unit=celsius"
             "&timezone=auto"
             "&forecast_days=1",
             latitude, longitude);
    
    // Initialize CURL
    CURL* curl = curl_easy_init();
    if (!curl) {
        return WC_ERROR_NETWORK;
    }
    
    CurlBuffer response = {NULL, 0};
    
    // Set CURL options
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_response_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void*)&response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Weather-CLI/1.0");
    
    // Perform request
    CURLcode res = curl_easy_perform(curl);
    
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: CURL request failed: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        if (response.data) free(response.data);
        return WC_ERROR_NETWORK;
    }
    
    // Check HTTP response code
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    
    curl_easy_cleanup(curl);
    
    if (http_code != 200) {
        fprintf(stderr, "Error: HTTP %ld from OpenMeteo API\n", http_code);
        if (response.data) free(response.data);
        return WC_ERROR_NETWORK;
    }
    
    // Parse JSON response
    cJSON* root = cJSON_Parse(response.data);
    free(response.data);
    
    if (!root) {
        fprintf(stderr, "Error: Failed to parse JSON response\n");
        return WC_ERROR_PARSE;
    }
    
    // Extract hourly data
    cJSON* hourly = cJSON_GetObjectItem(root, "hourly");
    if (!hourly) {
        fprintf(stderr, "Error: 'hourly' field not found in response\n");
        cJSON_Delete(root);
        return WC_ERROR_PARSE;
    }
    
    cJSON* temps = cJSON_GetObjectItem(hourly, "temperature_2m");
    cJSON* humidities = cJSON_GetObjectItem(hourly, "relative_humidity_2m");
    cJSON* weather_codes = cJSON_GetObjectItem(hourly, "weather_code");
    cJSON* wind_speeds = cJSON_GetObjectItem(hourly, "wind_speed_10m");
    
    if (!temps || !humidities || !weather_codes || !wind_speeds ||
        !cJSON_IsArray(temps) || !cJSON_IsArray(humidities) ||
        !cJSON_IsArray(weather_codes) || !cJSON_IsArray(wind_speeds)) {
        fprintf(stderr, "Error: Missing required fields in hourly data\n");
        cJSON_Delete(root);
        return WC_ERROR_PARSE;
    }
    
    // Extract first hourly data
    cJSON* temp_item = cJSON_GetArrayItem(temps, 0);
    cJSON* humidity_item = cJSON_GetArrayItem(humidities, 0);
    cJSON* weather_code_item = cJSON_GetArrayItem(weather_codes, 0);
    cJSON* wind_item = cJSON_GetArrayItem(wind_speeds, 0);
    
    if (!temp_item || !humidity_item || !weather_code_item || !wind_item ||
        !cJSON_IsNumber(temp_item) || !cJSON_IsNumber(humidity_item) ||
        !cJSON_IsNumber(weather_code_item) || !cJSON_IsNumber(wind_item)) {
        fprintf(stderr, "Error: Invalid data types in hourly array\n");
        cJSON_Delete(root);
        return WC_ERROR_PARSE;
    }
    
    double temperature = temp_item->valuedouble;
    int humidity = (int)humidity_item->valuedouble;
    int weather_code = (int)weather_code_item->valuedouble;
    double wind_speed = wind_item->valuedouble;
    
    cJSON_Delete(root);
    
    // Get description from weather code
    const char* description = get_weather_description(weather_code);
    
    // Create extended weather data
    WcResult create_result = weather_data_create_extended(
        city,
        temperature,
        temperature,  // feels_like = actual temp (OpenMeteo doesn't provide feels_like in forecast)
        description,
        humidity,
        1013.25,      // avg pressure at sea level
        wind_speed,
        0,            // wind_direction not available in basic forecast
        weather_data
    );
    
    return create_result;
}
