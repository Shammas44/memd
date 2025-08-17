#ifndef PRINT_MEMD_H
#define PRINT_MEMD_H
#include <stddef.h>

void MEMD_print_hex(const void *data, size_t size, const size_t columns);

void MEMD_print_binary(const void *data, size_t size, const size_t columns);

void MEMD_print_struct_hex(const void *data, size_t size, const size_t columns,
                           char *label);

void MEMD_print_struct_binary(const void *data, size_t size,
                              const size_t columns, char *label);

void MEMD_print_hex_with_pattern(const void *data, size_t size, const size_t columns,
                                 const void *pattern, size_t pattern_size, const char *pattern_color);

void MEMD_print_binary_with_pattern(const void *data, size_t size,
                                    const size_t columns, const void *pattern,
                                    size_t pattern_size,
                                    const char *pattern_color);
#endif
