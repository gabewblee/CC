#pragma once

#include <stdarg.h>
#include <stdio.h>

/**
 * errorf() - Prints an error message to stderr.
 * @format: The format string to print.
 * @...: The format string arguments.
 */
void errorf(const char *format, ...);

/**
 * fatalf() - Prints an error message to stderr and exits.
 * @format: The format string to print.
 * @...: The format string arguments.
 */
_Noreturn void fatalf(const char *format, ...);