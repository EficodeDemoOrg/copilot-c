#ifndef WEATHER_DATA_H
#define WEATHER_DATA_H

#include <stdbool.h>
#include <time.h>

/**
 * @brief Error codes for weather operations
 */
typedef enum {
    WC_SUCCESS = 0,
    WC_ERROR_INVALID_INPUT,
    WC_ERROR_NETWORK,
    WC_ERROR_API_KEY,
    WC_ERROR_PARSE,
    WC_ERROR_NOT_FOUND,
    WC_ERROR_MEMORY
} WcResult;

/**
 * @brief Weather data structure
 */
typedef struct {
    char city[256];               ///< City name
    double temperature_celsius;   ///< Temperature in Celsius
    double feels_like_celsius;    ///< Feels like temperature in Celsius
    char description[512];        ///< Weather description
    int humidity;                ///< Humidity percentage (0-100)
    double pressure_hpa;         ///< Atmospheric pressure in hPa
    double wind_speed_ms;        ///< Wind speed in m/s
    int wind_direction_deg;      ///< Wind direction in degrees
    time_t timestamp;            ///< Data timestamp
    bool is_valid;               ///< Data validity flag
} WeatherData;

/**
 * @brief Create a new WeatherData structure
 * 
 * @param city City name (must not be NULL or empty)
 * @param temperature_celsius Temperature in Celsius
 * @param description Weather description (must not be NULL)
 * @param weather_data Output parameter for created weather data
 * @return WC_SUCCESS on success, error code on failure
 */
WcResult weather_data_create(
    const char* city,
    double temperature_celsius,
    const char* description,
    WeatherData* weather_data
);

/**
 * @brief Create weather data with extended information
 * 
 * @param city City name
 * @param temperature_celsius Temperature in Celsius
 * @param feels_like_celsius Feels like temperature
 * @param description Weather description
 * @param humidity Humidity percentage
 * @param pressure_hpa Atmospheric pressure
 * @param wind_speed_ms Wind speed
 * @param wind_direction_deg Wind direction
 * @param weather_data Output parameter for created weather data
 * @return WC_SUCCESS on success, error code on failure
 */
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
);

/**
 * @brief Validate weather data structure
 * 
 * @param weather_data Weather data to validate
 * @return true if valid, false otherwise
 */
bool weather_data_is_valid(const WeatherData* weather_data);

/**
 * @brief Convert temperature from Celsius to Fahrenheit
 * 
 * @param celsius Temperature in Celsius
 * @return Temperature in Fahrenheit
 */
double weather_data_celsius_to_fahrenheit(double celsius);

/**
 * @brief Convert temperature from Fahrenheit to Celsius
 * 
 * @param fahrenheit Temperature in Fahrenheit
 * @return Temperature in Celsius
 */
double weather_data_fahrenheit_to_celsius(double fahrenheit);

/**
 * @brief Format weather data as string
 * 
 * @param weather_data Weather data to format
 * @param buffer Output buffer
 * @param buffer_size Size of output buffer
 * @return WC_SUCCESS on success, error code on failure
 */
WcResult weather_data_to_string(
    const WeatherData* weather_data,
    char* buffer,
    size_t buffer_size
);

/**
 * @brief Format weather data as JSON string
 * 
 * @param weather_data Weather data to format
 * @param buffer Output buffer
 * @param buffer_size Size of output buffer
 * @return WC_SUCCESS on success, error code on failure
 */
WcResult weather_data_to_json(
    const WeatherData* weather_data,
    char* buffer,
    size_t buffer_size
);

/**
 * @brief Parse weather data from JSON string
 * 
 * @param json_str JSON string to parse
 * @param weather_data Output parameter for parsed weather data
 * @return WC_SUCCESS on success, error code on failure
 */
WcResult weather_data_from_json(const char* json_str, WeatherData* weather_data);

#endif // WEATHER_DATA_H
