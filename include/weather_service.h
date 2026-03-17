#ifndef WEATHER_SERVICE_H
#define WEATHER_SERVICE_H

#include "weather_data.h"

/**
 * @brief Opaque weather service structure
 */
typedef struct WeatherService WeatherService;

/**
 * @brief Create a new weather service
 * @return Pointer to weather service or NULL on error
 */
WeatherService* weather_service_create(void);

/**
 * @brief Destroy a weather service
 * @param service Service to destroy
 */
void weather_service_destroy(WeatherService* service);

/**
 * @brief Get weather data for a city
 * 
 * @param service Weather service
 * @param city City name
 * @param weather_data Output parameter
 * @return WcResult status code
 */
WcResult weather_service_get_weather(WeatherService* service, const char* city, WeatherData* weather_data);

#endif // WEATHER_SERVICE_H
