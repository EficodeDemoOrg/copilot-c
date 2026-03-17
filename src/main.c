#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "weather_data.h"
#include "weather_service.h"
#include "config_util.h"

/**
 * @brief Print usage information
 */
static void print_usage(const char* program_name) {
    printf("Usage: %s [OPTIONS] <city>\n\n", program_name);
    printf("Get current weather information for a city.\n\n");
    printf("Arguments:\n");
    printf("  city                 Name of the city to get weather for\n\n");
    printf("Options:\n");
    printf("  -h, --help          Show this help message\n");
    printf("  -v, --version       Show version information\n");
    printf("  -d, --debug         Enable debug logging\n");
    printf("  -f, --fahrenheit    Show temperature in Fahrenheit\n");
    printf("  -j, --json          Output in JSON format\n\n");
    printf("Supported Cities:\n");
    printf("  London, Paris, New York, Tokyo, Berlin, Amsterdam,\n");
    printf("  Stockholm, Helsinki, Madrid, Rome\n\n");
    printf("Examples:\n");
    printf("  %s London\n", program_name);
    printf("  %s --fahrenheit \"New York\"\n", program_name);
    printf("  %s --json --debug Helsinki\n", program_name);
    printf("\nNote: Uses OpenMeteo API (no API key required)\n");
}

/**
 * @brief Print version information
 */
static void print_version(void) {
    printf("Weather CLI (C) version 1.0.0\n");
    printf("A simple command-line weather application\n");
}

/**
 * @brief Parse command line arguments
 */
typedef struct {
    char city[256];
    bool show_help;
    bool show_version;
    bool debug_mode;
    bool fahrenheit;
    bool json_output;
} CliArgs;

static WcResult parse_arguments(int argc, char* argv[], CliArgs* args) {
    if (!args) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    // Initialize arguments
    memset(args, 0, sizeof(CliArgs));
    
    if (argc < 2) {
        args->show_help = true;
        return WC_SUCCESS;
    }
    
    int city_index = -1;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            args->show_help = true;
            return WC_SUCCESS;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            args->show_version = true;
            return WC_SUCCESS;
        } else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--debug") == 0) {
            args->debug_mode = true;
        } else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--fahrenheit") == 0) {
            args->fahrenheit = true;
        } else if (strcmp(argv[i], "-j") == 0 || strcmp(argv[i], "--json") == 0) {
            args->json_output = true;
        } else if (argv[i][0] != '-') {
            // This is the city name
            if (city_index == -1) {
                city_index = i;
            } else {
                fprintf(stderr, "Error: Multiple city names specified\n");
                return WC_ERROR_INVALID_INPUT;
            }
        } else {
            fprintf(stderr, "Error: Unknown option '%s'\n", argv[i]);
            return WC_ERROR_INVALID_INPUT;
        }
    }
    
    if (city_index == -1 && !args->show_help && !args->show_version) {
        fprintf(stderr, "Error: City name is required\n");
        return WC_ERROR_INVALID_INPUT;
    }
    
    if (city_index >= 0) {
        strncpy(args->city, argv[city_index], sizeof(args->city) - 1);
        args->city[sizeof(args->city) - 1] = '\0';
    }
    
    return WC_SUCCESS;
}

/**
 * @brief Format and print weather data
 */
static void print_weather_data(const WeatherData* weather_data, bool fahrenheit, bool json_output) {
    char buffer[2048];
    WcResult result;
    
    if (json_output) {
        result = weather_data_to_json(weather_data, buffer, sizeof(buffer));
        if (result == WC_SUCCESS) {
            printf("%s\n", buffer);
        } else {
            fprintf(stderr, "Error: Failed to format weather data as JSON\n");
        }
    } else {
        if (fahrenheit) {
            // Create a copy with Fahrenheit temperatures
            WeatherData fahrenheit_data = *weather_data;
            fahrenheit_data.temperature_celsius = weather_data_celsius_to_fahrenheit(weather_data->temperature_celsius);
            fahrenheit_data.feels_like_celsius = weather_data_celsius_to_fahrenheit(weather_data->feels_like_celsius);
            
            printf("Weather in %s: %.1f°F (feels like %.1f°F), %s\n",
                fahrenheit_data.city,
                fahrenheit_data.temperature_celsius,  // Now in Fahrenheit
                fahrenheit_data.feels_like_celsius,   // Now in Fahrenheit
                fahrenheit_data.description);
        } else {
            result = weather_data_to_string(weather_data, buffer, sizeof(buffer));
            if (result == WC_SUCCESS) {
                printf("%s\n", buffer);
            } else {
                fprintf(stderr, "Error: Failed to format weather data\n");
            }
        }
    }
}

/**
 * @brief Main application function
 */
static WcResult run_weather_cli(const CliArgs* args) {
    if (!args) {
        return WC_ERROR_INVALID_INPUT;
    }
    
    // Initialize configuration
    WcResult config_result = config_util_initialize();
    if (config_result != WC_SUCCESS) {
        fprintf(stderr, "Error: Failed to initialize configuration\n");
        return config_result;
    }
    
    // Create weather service
    WeatherService* service = weather_service_create();
    if (!service) {
        fprintf(stderr, "Error: Failed to create weather service\n");
        return WC_ERROR_MEMORY;
    }
    
    // Get weather data
    WeatherData weather_data;
    WcResult result = weather_service_get_weather(service, args->city, &weather_data);
    
    if (result == WC_SUCCESS) {
        print_weather_data(&weather_data, args->fahrenheit, args->json_output);
    } else {
        switch (result) {
            case WC_ERROR_NETWORK:
                fprintf(stderr, "Error: Network connection failed\n");
                break;
            case WC_ERROR_API_KEY:
                fprintf(stderr, "Error: API configuration error. Please check WEATHER_API_BASE_URL environment variable\n");
                break;
            case WC_ERROR_NOT_FOUND:
                fprintf(stderr, "Error: City '%s' not found\n", args->city);
                break;
            case WC_ERROR_PARSE:
                fprintf(stderr, "Error: Failed to parse weather data\n");
                break;
            default:
                fprintf(stderr, "Error: Failed to get weather data (code: %d)\n", result);
                break;
        }
    }
    
    // Cleanup
    weather_service_destroy(service);
    
    return result;
}

/**
 * @brief Main entry point
 */
int main(int argc, char* argv[]) {
    CliArgs args;
    
    WcResult parse_result = parse_arguments(argc, argv, &args);
    if (parse_result != WC_SUCCESS) {
        fprintf(stderr, "Try '%s --help' for more information.\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    if (args.show_help) {
        print_usage(argv[0]);
        return EXIT_SUCCESS;
    }
    
    if (args.show_version) {
        print_version();
        return EXIT_SUCCESS;
    }
    
    WcResult result = run_weather_cli(&args);
    
    return (result == WC_SUCCESS) ? EXIT_SUCCESS : EXIT_FAILURE;
}
