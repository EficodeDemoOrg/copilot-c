#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

/**
 * @brief Exception types and error codes
 */

typedef enum {
    WC_SUCCESS = 0,
    WC_ERROR_INVALID_INPUT = 1,
    WC_ERROR_NETWORK = 2,
    WC_ERROR_API_KEY = 3,
    WC_ERROR_PARSE = 4,
    WC_ERROR_NOT_FOUND = 5,
    WC_ERROR_MEMORY = 6
} WcResult;

/**
 * @brief Convert error code to string message
 * @param error Error code
 * @return Error message string
 */
const char* wc_error_to_string(WcResult error);

#endif // EXCEPTIONS_H
