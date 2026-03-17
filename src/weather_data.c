#include "weather_data.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <cjson/cJSON.h>

WcResult weather_data_create(
    const char* city,
    double temperature_celsius,
    const char* description,
    WeatherData* weather_data
) {
    if (!city || !description || !weather_data) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    if (strlen(city) == 0 || strlen(city) >= sizeof(weather_data->city)) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    if (strlen(description) >= sizeof(weather_data->description)) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    // Initialize structure to zero
    memset(weather_data, 0, sizeof(WeatherData));
    
    // Copy strings safely
    strncpy(weather_data->city, city, sizeof(weather_data->city) - 1);
    strncpy(weather_data->description, description, sizeof(weather_data->description) - 1);
    
    weather_data->temperature_celsius = temperature_celsius;
    weather_data->feels_like_celsius = temperature_celsius; // Default to same as temperature
    weather_data->humidity = 0;
    weather_data->pressure_hpa = 0.0;
    weather_data->wind_speed_ms = 0.0;
    weather_data->wind_direction_deg = 0;
    weather_data->timestamp = time(NULL);
    weather_data->is_valid = true;
    
    return WC_SUCCESS;
}

WcResult weather_data_create_extended(
    const char* city,
    double temperature_celsius,
    double feels_like_celsius,
    const char* description,
    int humidity,
    double pressure_hpa,
    double wind_speed_ms,
    int wind_direction_deg,
    WeatherData* weather_data
) {
    // First create basic weather data
    WcResult result = weather_data_create(city, temperature_celsius, description, weather_data);
    if (result != WC_SUCCESS) {
        return result;
    }
    
    // Add extended fields
    weather_data->feels_like_celsius = feels_like_celsius;
    weather_data->humidity = humidity;
    weather_data->pressure_hpa = pressure_hpa;
    weather_data->wind_speed_ms = wind_speed_ms;
    weather_data->wind_direction_deg = wind_direction_deg;
    
    return WC_SUCCESS;
}

bool weather_data_is_valid(const WeatherData* weather_data) {
    if (!weather_data) {
        return false;
    }
    
    if (!weather_data->is_valid) {
        return false;
    }
    
    if (strlen(weather_data->city) == 0) {
        return false;
    }
    
    if (strlen(weather_data->description) == 0) {
        return false;
    }
    
    // Temperature sanity check (-100 to +60 Celsius)
    if (weather_data->temperature_celsius < -100.0 || weather_data->temperature_celsius > 60.0) {
        return false;
    }
    
    return true;
}

double weather_data_celsius_to_fahrenheit(double celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;
}

double weather_data_fahrenheit_to_celsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

WcResult weather_data_to_string(
    const WeatherData* weather_data,
    char* buffer,
    size_t buffer_size
) {
    if (!weather_data || !buffer || buffer_size == 0) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    if (!weather_data_is_valid(weather_data)) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    int result = snprintf(buffer, buffer_size,
        "Weather in %s: %.1f°C (feels like %.1f°C), %s\n"
        "Humidity: %d%%, Pressure: %.1f hPa\n"
        "Wind: %.1f m/s at %d degrees",
        weather_data->city,
        weather_data->temperature_celsius,
        weather_data->feels_like_celsius,
        weather_data->description,
        weather_data->humidity,
        weather_data->pressure_hpa,
        weather_data->wind_speed_ms,
        weather_data->wind_direction_deg
    );
    
    if (result < 0 || (size_t)result >= buffer_size) {
        return WC_ERROR_MEMORY;
    }
    
    return WC_SUCCESS;
}

WcResult weather_data_to_json(
    const WeatherData* weather_data,
    char* buffer,
    size_t buffer_size
) {
    if (!weather_data || !buffer || buffer_size == 0) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    if (!weather_data_is_valid(weather_data)) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    cJSON* json = cJSON_CreateObject();
    if (!json) {
        return WC_ERROR_MEMORY;
    }
    
    cJSON* city_json = cJSON_CreateString(weather_data->city);
    cJSON* temp_json = cJSON_CreateNumber(weather_data->temperature_celsius);
    cJSON* feels_like_json = cJSON_CreateNumber(weather_data->feels_like_celsius);
    cJSON* desc_json = cJSON_CreateString(weather_data->description);
    cJSON* humidity_json = cJSON_CreateNumber(weather_data->humidity);
    cJSON* pressure_json = cJSON_CreateNumber(weather_data->pressure_hpa);
    cJSON* wind_speed_json = cJSON_CreateNumber(weather_data->wind_speed_ms);
    cJSON* wind_dir_json = cJSON_CreateNumber(weather_data->wind_direction_deg);
    cJSON* timestamp_json = cJSON_CreateNumber(weather_data->timestamp);
    
    if (!city_json || !temp_json || !feels_like_json || !desc_json ||
        !humidity_json || !pressure_json || !wind_speed_json || !wind_dir_json || !timestamp_json) {
        cJSON_Delete(json);
        return WC_ERROR_MEMORY;
    }
    
    cJSON_AddItemToObject(json, "city", city_json);
    cJSON_AddItemToObject(json, "temperature_celsius", temp_json);
    cJSON_AddItemToObject(json, "feels_like_celsius", feels_like_json);
    cJSON_AddItemToObject(json, "description", desc_json);
    cJSON_AddItemToObject(json, "humidity", humidity_json);
    cJSON_AddItemToObject(json, "pressure_hpa", pressure_json);
    cJSON_AddItemToObject(json, "wind_speed_ms", wind_speed_json);
    cJSON_AddItemToObject(json, "wind_direction_deg", wind_dir_json);
    cJSON_AddItemToObject(json, "timestamp", timestamp_json);
    
    char* json_string = cJSON_Print(json);
    cJSON_Delete(json);
    
    if (!json_string) {
        return WC_ERROR_MEMORY;
    }
    
    size_t json_length = strlen(json_string);
    if (json_length >= buffer_size) {
        free(json_string);
        return WC_ERROR_MEMORY;
    }
    
    strcpy(buffer, json_string);
    free(json_string);
    
    return WC_SUCCESS;
}

WcResult weather_data_from_json(const char* json_str, WeatherData* weather_data) {
    if (!json_str || !weather_data) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    cJSON* json = cJSON_Parse(json_str);
    if (!json) {
        return WC_ERROR_PARSE;
    }
    
    cJSON* city_json = cJSON_GetObjectItem(json, "city");
    cJSON* temp_json = cJSON_GetObjectItem(json, "temperature_celsius");
    cJSON* feels_like_json = cJSON_GetObjectItem(json, "feels_like_celsius");
    cJSON* desc_json = cJSON_GetObjectItem(json, "description");
    cJSON* humidity_json = cJSON_GetObjectItem(json, "humidity");
    cJSON* pressure_json = cJSON_GetObjectItem(json, "pressure_hpa");
    cJSON* wind_speed_json = cJSON_GetObjectItem(json, "wind_speed_ms");
    cJSON* wind_dir_json = cJSON_GetObjectItem(json, "wind_direction_deg");
    cJSON* timestamp_json = cJSON_GetObjectItem(json, "timestamp");
    
    if (!cJSON_IsString(city_json) || !cJSON_IsNumber(temp_json) || !cJSON_IsString(desc_json)) {
        cJSON_Delete(json);
        return WC_ERROR_PARSE;
    }
    
    memset(weather_data, 0, sizeof(WeatherData));
    
    strncpy(weather_data->city, city_json->valuestring, sizeof(weather_data->city) - 1);
    weather_data->temperature_celsius = temp_json->valuedouble;
    strncpy(weather_data->description, desc_json->valuestring, sizeof(weather_data->description) - 1);
    
    if (cJSON_IsNumber(feels_like_json)) {
        weather_data->feels_like_celsius = feels_like_json->valuedouble;
    } else {
        weather_data->feels_like_celsius = weather_data->temperature_celsius;
    }
    
    if (cJSON_IsNumber(humidity_json)) {
        weather_data->humidity = humidity_json->valueint;
    }
    
    if (cJSON_IsNumber(pressure_json)) {
        weather_data->pressure_hpa = pressure_json->valuedouble;
    }
    
    if (cJSON_IsNumber(wind_speed_json)) {
        weather_data->wind_speed_ms = wind_speed_json->valuedouble;
    }
    
    if (cJSON_IsNumber(wind_dir_json)) {
        weather_data->wind_direction_deg = wind_dir_json->valueint;
    }
    
    if (cJSON_IsNumber(timestamp_json)) {
        weather_data->timestamp = (time_t)timestamp_json->valueint;
    } else {
        weather_data->timestamp = time(NULL);
    }
    
    weather_data->is_valid = true;
    
    cJSON_Delete(json);
    return WC_SUCCESS;
}
