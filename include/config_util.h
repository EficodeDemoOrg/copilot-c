#ifndef CONFIG_UTIL_H
#define CONFIG_UTIL_H

#include "weather_data.h"

/**
 * @brief Initialize configuration from environment
 * @return WcResult status code
 */
WcResult config_util_initialize(void);

/**
 * @brief Get API key from configuration
 * @param api_key Output buffer for API key
 * @param buffer_size Size of buffer
 * @return WcResult status code
 */
WcResult config_util_get_api_key(char* api_key, size_t buffer_size);

/**
 * @brief Get API base URL from configuration
 * @param base_url Output buffer for base URL
 * @param buffer_size Size of buffer
 * @return WcResult status code
 */
WcResult config_util_get_api_base_url(char* base_url, size_t buffer_size);

#endif // CONFIG_UTIL_H
