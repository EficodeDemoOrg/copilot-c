#include "config_util.h"
#include <stdlib.h>
#include <string.h>

WcResult config_util_initialize(void) {
    // Note: OpenMeteo API does not require authentication
    // Configuration is minimal and mostly handled in weather_client.c
    return WC_SUCCESS;
}

WcResult config_util_get_api_key(char* api_key, size_t buffer_size) {
    if (!api_key || buffer_size == 0) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    // API key not required for OpenMeteo (kept for backward compatibility)
    // This function now just returns an empty string or environment variable if set
    const char* key = getenv("OPENWEATHERMAP_API_KEY");
    if (!key) {
        // Return empty string - no error, as OpenMeteo doesn't require a key
        if (buffer_size > 0) {
            api_key[0] = '\0';
        }
        return WC_SUCCESS;
    }
    
    strncpy(api_key, key, buffer_size - 1);
    api_key[buffer_size - 1] = '\0';
    
    return WC_SUCCESS;
}

WcResult config_util_get_api_base_url(char* base_url, size_t buffer_size) {
    if (!base_url || buffer_size == 0) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    // OpenMeteo base URL (no longer configurable, kept for consistency)
    const char* url = "https://api.open-meteo.com/v1";
    
    strncpy(base_url, url, buffer_size - 1);
    base_url[buffer_size - 1] = '\0';
    
    return WC_SUCCESS;
}
