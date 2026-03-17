#include "exceptions.h"

const char* wc_error_to_string(WcResult error) {
    switch (error) {
        case WC_SUCCESS:
            return "Success";
        case WC_ERROR_INVALID_INPUT:
            return "Invalid input";
        case WC_ERROR_NETWORK:
            return "Network error";
        case WC_ERROR_API_KEY:
            return "API key error";
        case WC_ERROR_PARSE:
            return "Parse error";
        case WC_ERROR_NOT_FOUND:
            return "Not found";
        case WC_ERROR_MEMORY:
            return "Memory error";
        default:
            return "Unknown error";
    }
}
