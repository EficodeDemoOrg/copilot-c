#include "weather_service.h"
#include "weather_client.h"
#include <stdlib.h>

/**
 * @brief Weather service implementation
 */
struct WeatherService {
    int _dummy;  /* Placeholder to avoid empty struct */
};

WeatherService* weather_service_create(void) {
    WeatherService* service = (WeatherService*)malloc(sizeof(WeatherService));
    if (!service) {
        return NULL;
    }
    
    // Initialize service
    return service;
}

void weather_service_destroy(WeatherService* service) {
    if (service) {
        free(service);
    }
}

WcResult weather_service_get_weather(WeatherService* service, const char* city, WeatherData* weather_data) {
    if (!service || !city || !weather_data) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    // Delegate to client
    return weather_client_get_weather(city, weather_data);
}
