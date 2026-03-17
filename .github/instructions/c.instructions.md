---
applyTo: "**/*.c,**/*.h"
---

# C Systems Programming Rules

- **Standard**: C11 minimum, following POSIX standards where applicable
- **Memory Management**: RAII-like patterns with `_create()` and `_destroy()` functions
- **Error Handling**: Use WcResult error codes, not exceptions
- **Strings**: Always use `strncpy()` with explicit bounds, fixed-size buffers
- **Buffers**: Validate all buffer sizes, prevent stack overrun
- **Testing**: Unity framework for all unit tests
- **API Keys**: Never log secrets, use redaction functions
- **Code Format**: clang-format compatible, 100-char line limit
- **Documented**: Doxygen comments for all public functions
- **Security**: Input validation, safe string handling, no unsafe functions