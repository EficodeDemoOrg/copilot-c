#ifndef WEATHER_CLIENT_H
#define WEATHER_CLIENT_H

#include "weather_data.h"

/**
 * @brief OpenMeteo API client for fetching weather data
 */

/**
 * @brief Get weather data from OpenMeteo API
 * 
 * @param city City name to get weather for
 * @param weather_data Output parameter for weather data
 * @return WcResult status code
 */
WcResult weather_client_get_weather(const char* city, WeatherData* weather_data);

#endif // WEATHER_CLIENT_H
