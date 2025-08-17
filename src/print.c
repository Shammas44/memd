#include "print.h"
#include <ctype.h>   // For isprint
#include <stdbool.h> // For bool type
#include <stddef.h>  // For size_t
#include <stdint.h>  // For uint8_t
#include <stdio.h>   // For printf, putchar
#include <string.h>  // For strlen, memcmp, memset

// --- ANSI color codes ---
#define COLOR_RESET "\033[0m"
#define COLOR_BLACK "\033[30m"
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"

// --- Static Helper Function Prototypes ---
// These helpers now take an additional 'is_pattern_byte_in_line' array and
// 'pattern_color'
static void __print_hex(const uint8_t *bytes, size_t size, const size_t columns,
                        size_t current_offset,
                        const bool *is_pattern_byte_in_line,
                        const char *pattern_color);
static void __print_binary(const uint8_t *bytes, size_t size,
                           const size_t columns, size_t current_offset,
                           const bool *is_pattern_byte_in_line,
                           const char *pattern_color);
static void __print_ascii_representation(const uint8_t *bytes, size_t size,
                                         const size_t columns,
                                         size_t current_offset,
                                         const bool *is_pattern_byte_in_line,
                                         const char *pattern_color);

// Helper to mark bytes that are part of the pattern within a given line
static void __mark_pattern_bytes(const uint8_t *data, size_t data_size,
                                 size_t current_offset, const size_t columns,
                                 const uint8_t *pattern, size_t pattern_size,
                                 bool *is_pattern_byte_in_line);

// --- Public API Functions Implementations ---

/**
 * @brief Prints a memory segment in hexadecimal format.
 * @param data Pointer to the memory segment.
 * @param size The size of the memory segment in bytes.
 * @param columns The number of bytes to display per line.
 */
void MEMD_print_hex(const void *data, size_t size, const size_t columns) {
  /*#region*/
  // Calls the pattern version without a pattern
  MEMD_print_hex_with_pattern(data, size, columns, NULL, 0, NULL);
  /*#endregion*/
}

/**
 * @brief Prints a memory segment in binary format.
 * @param data Pointer to the memory segment.
 * @param size The size of the memory segment in bytes.
 * @param columns The number of bytes to display per line.
 */
void MEMD_print_binary(const void *data, size_t size, const size_t columns) {
  /*#region*/
  // CORRECTED: Now calls the binary pattern function without a pattern
  MEMD_print_binary_with_pattern(data, size, columns, NULL, 0, NULL);
  /*#endregion*/
}

/**
 * @brief Prints a memory segment in hexadecimal format, with a label.
 * @param data Pointer to the memory segment.
 * @param size The size of the memory segment in bytes.
 * @param columns The number of bytes to display per line.
 * @param label A string label for the struct dump. Can be NULL or empty.
 */
void MEMD_print_struct_hex(const void *data, size_t size, const size_t columns,
                           char *label) {
  /*#region*/
  if (label && strlen(label) > 0) {
    printf(COLOR_WHITE "=== Dump of struct: %s (%zu bytes) ===\n" COLOR_RESET,
           label, size);
  } else {
    printf(COLOR_WHITE
           "=== Dump of unnamed struct (%zu bytes) ===\n" COLOR_RESET,
           size);
  }

  MEMD_print_hex(data, size, columns);

  printf(COLOR_WHITE "=== End of dump ===\n\n" COLOR_RESET);
  /*#endregion*/
}

/**
 * @brief Prints a memory segment in binary format, with a label.
 * @param data Pointer to the memory segment.
 * @param size The size of the memory segment in bytes.
 * @param columns The number of bytes to display per line.
 * @param label A string label for the struct dump. Can be NULL or empty.
 */
void MEMD_print_struct_binary(const void *data, size_t size,
                              const size_t columns, char *label) {
  /*#region*/
  if (label && strlen(label) > 0) {
    printf(COLOR_WHITE "=== Dump of struct: %s (%zu bytes) ===\n" COLOR_RESET,
           label, size);
  } else {
    printf(COLOR_WHITE
           "=== Dump of unnamed struct (%zu bytes) ===\n" COLOR_RESET,
           size);
  }

  MEMD_print_binary(data, size, columns); // Calls the fixed MEMD_print_binary

  printf(COLOR_WHITE "=== End of dump ===\n\n" COLOR_RESET);
  /*#endregion*/
}

/**
 * @brief Prints a memory segment in hexadecimal format, highlighting a specific
 * byte pattern.
 * @param data Pointer to the memory segment.
 * @param size The size of the memory segment in bytes.
 * @param columns The number of bytes to display per line.
 * @param pattern A pointer to the byte pattern to search for. Can be NULL if no
 * pattern.
 * @param pattern_size The size of the pattern in bytes. Must be > 0 if pattern
 * is not NULL.
 * @param pattern_color The ANSI color code string to use for highlighting the
 * pattern. e.g., COLOR_RED. Can be NULL, in which case default colors are used.
 */
void MEMD_print_hex_with_pattern(const void *data, size_t size,
                                 const size_t columns, const void *pattern,
                                 size_t pattern_size,
                                 const char *pattern_color) {
  /*#region*/
  const uint8_t *bytes = (const uint8_t *)data;
  const uint8_t *p_pattern = (const uint8_t *)pattern;

  // VLA (Variable Length Array) for marking pattern bytes within a line.
  bool is_pattern_byte_in_line[columns];

  for (size_t i = 0; i < size; i += columns) {
    printf("%08zx  ", i); // Offset

    // Mark pattern bytes for the current line
    __mark_pattern_bytes(bytes, size, i, columns, p_pattern, pattern_size,
                         is_pattern_byte_in_line);

    // Hex byte display
    __print_hex(bytes, size, columns, i, is_pattern_byte_in_line,
                pattern_color);
    // ASCII column
    __print_ascii_representation(bytes, size, columns, i,
                                 is_pattern_byte_in_line, pattern_color);
  }
  /*#endregion*/
}

/**
 * @brief Prints a memory segment in binary format, highlighting a specific byte
 * pattern. This is the NEW function for binary output with pattern.
 * @param data Pointer to the memory segment.
 * @param size The size of the memory segment in bytes.
 * @param columns The number of bytes to display per line.
 * @param pattern A pointer to the byte pattern to search for. Can be NULL if no
 * pattern.
 * @param pattern_size The size of the pattern in bytes. Must be > 0 if pattern
 * is not NULL.
 * @param pattern_color The ANSI color code string to use for highlighting the
 * pattern. e.g., COLOR_RED. Can be NULL, in which case default colors are used.
 */
void MEMD_print_binary_with_pattern(const void *data, size_t size,
                                    const size_t columns, const void *pattern,
                                    size_t pattern_size,
                                    const char *pattern_color) {
  /*#region*/
  const uint8_t *bytes = (const uint8_t *)data;
  const uint8_t *p_pattern = (const uint8_t *)pattern;

  // VLA (Variable Length Array) for marking pattern bytes within a line.
  bool is_pattern_byte_in_line[columns];

  for (size_t i = 0; i < size; i += columns) {
    printf("%08zx  ", i); // Offset

    // Mark pattern bytes for the current line
    __mark_pattern_bytes(bytes, size, i, columns, p_pattern, pattern_size,
                         is_pattern_byte_in_line);

    // Binary byte display (calls the correct helper)
    __print_binary(bytes, size, columns, i, is_pattern_byte_in_line,
                   pattern_color);
    // ASCII column
    __print_ascii_representation(bytes, size, columns, i,
                                 is_pattern_byte_in_line, pattern_color);
  }
  /*#endregion*/
}

// --- Static Helper Function Implementations ---

/**
 * @brief Marks bytes within the current line that are part of the specified
 * pattern.
 * @param data The full memory segment.
 * @param data_size The total size of the memory segment.
 * @param current_offset The starting offset of the current line in the data.
 * @param columns The number of bytes per line.
 * @param pattern The byte pattern to search for.
 * @param pattern_size The size of the pattern.
 * @param is_pattern_byte_in_line A boolean array (size 'columns') to mark
 * pattern bytes.
 */
static void __mark_pattern_bytes(const uint8_t *data, size_t data_size,
                                 size_t current_offset, const size_t columns,
                                 const uint8_t *pattern, size_t pattern_size,
                                 bool *is_pattern_byte_in_line) {
  /*#region*/
  // Initialize all flags for the current line to false
  memset(is_pattern_byte_in_line, 0, columns * sizeof(bool));

  if (pattern == NULL || pattern_size == 0) {
    return; // No pattern to mark
  }

  // Determine the effective start of the search window for patterns that might
  // extend into the current line.
  // A pattern could start up to (pattern_size - 1) bytes before current_offset
  // and still have part of it visible on the current line.
  size_t search_window_start = 0;
  if (current_offset > (pattern_size - 1)) {
    search_window_start = current_offset - (pattern_size - 1);
  }

  // Determine the effective end of the search window.
  // A pattern starting here must still have its first byte within the current
  // line's display.
  size_t search_window_end =
      current_offset + columns; // One past the last byte of the current line

  // Cap the search window to the actual data size
  if (search_window_end > data_size) {
    search_window_end = data_size;
  }

  // Iterate through all possible starting positions of the pattern within this
  // wider window and check if any part of the found pattern falls within the
  // current line's display.
  for (size_t i = search_window_start; i < search_window_end;) {
    if (i + pattern_size <= data_size) { // Ensure pattern fits in data
      if (memcmp(data + i, pattern, pattern_size) == 0) {
        // Pattern found starting at global index 'i'
        // Now, mark the bytes of this pattern that fall within the current line
        // (current_offset to current_offset + columns - 1)
        for (size_t k = 0; k < pattern_size; ++k) {
          size_t global_byte_idx = i + k;
          // Check if this byte is within the current line's display range
          if (global_byte_idx >= current_offset &&
              global_byte_idx < (current_offset + columns)) {
            // Calculate its relative index within the 'is_pattern_byte_in_line'
            // array
            is_pattern_byte_in_line[global_byte_idx - current_offset] = true;
          }
        }
        // Advance 'i' by pattern_size to prevent overlapping matches
        i += pattern_size;
      } else {
        i++; // No match, move to the next byte
      }
    } else {
      break; // Not enough data remaining for a full pattern match
    }
  }
  /*#endregion*/
}

/**
 * @brief Prints the hexadecimal representation of bytes for a line.
 * @param bytes Pointer to the memory segment.
 * @param size The total size of the memory segment.
 * @param columns The number of bytes per line.
 * @param current_offset The starting offset of the current line.
 * @param is_pattern_byte_in_line Boolean array indicating pattern bytes in this
 * line.
 * @param pattern_color The color for pattern bytes.
 */
static void __print_hex(const uint8_t *bytes, size_t size, const size_t columns,
                        size_t current_offset,
                        const bool *is_pattern_byte_in_line,
                        const char *pattern_color) {
  /*#region*/
  for (size_t j = 0; j < columns; j++) {
    size_t byte_idx = current_offset + j;
    if (byte_idx < size) {
      uint8_t byte = bytes[byte_idx];
      const char *color_to_use = COLOR_RESET; // Default to reset

      if (is_pattern_byte_in_line[j] && pattern_color != NULL) {
        color_to_use = pattern_color; // Use pattern color if marked
      } else {
        // Apply default coloring if not part of a pattern or no pattern color
        // specified
        if (byte == 0x00)
          color_to_use = COLOR_CYAN; // null byte
        else
          color_to_use = COLOR_GREEN; // non-null byte
      }
      printf("%s%02x " COLOR_RESET, color_to_use, byte);
    } else {
      printf("   "); // Padding for short final line
    }

    if (j == 7)
      printf(" "); // Extra space in the middle for 16-column layout
  }
  /*#endregion*/
}

/**
 * @brief Prints the binary representation of bytes for a line.
 * @param bytes Pointer to the memory segment.
 * @param size The total size of the memory segment.
 * @param columns The number of bytes per line.
 * @param current_offset The starting offset of the current line.
 * @param is_pattern_byte_in_line Boolean array indicating pattern bytes in this
 * line.
 * @param pattern_color The color for pattern bytes.
 */
static void __print_binary(const uint8_t *bytes, size_t size,
                           const size_t columns, size_t current_offset,
                           const bool *is_pattern_byte_in_line,
                           const char *pattern_color) {
  /*#region*/
  for (size_t j = 0; j < columns; ++j) {
    size_t byte_idx = current_offset + j;
    if (byte_idx < size) {
      uint8_t b = bytes[byte_idx];
      const char *color_to_use = COLOR_RESET; // Default to reset

      if (is_pattern_byte_in_line[j] && pattern_color != NULL) {
        color_to_use = pattern_color; // Use pattern color if marked
      } else {
        // Apply default coloring if not part of a pattern or no pattern color
        // specified
        color_to_use = (b == 0x00) ? COLOR_CYAN : COLOR_GREEN;
      }
      printf("%s", color_to_use);

      // Print bits (MSB first)
      for (int k = 7; k >= 0; --k) {
        putchar((b & (1 << k)) ? '1' : '0');
      }

      printf(COLOR_RESET " "); // Reset color and add space
    } else {
      printf("         "); // Align for missing byte (8 bits + space)
    }
  }
  /*#endregion*/
}

/**
 * @brief Prints the ASCII representation of bytes for a line.
 * @param bytes Pointer to the memory segment.
 * @param size The total size of the memory segment.
 * @param columns The number of bytes per line.
 * @param current_offset The starting offset of the current line.
 * @param is_pattern_byte_in_line Boolean array indicating pattern bytes in this
 * line.
 * @param pattern_color The color for pattern bytes.
 */
static void __print_ascii_representation(const uint8_t *bytes, size_t size,
                                         const size_t columns,
                                         size_t current_offset,
                                         const bool *is_pattern_byte_in_line,
                                         const char *pattern_color) {
  /*#region*/
  printf(" |");
  for (size_t j = 0; j < columns; j++) {
    size_t byte_idx = current_offset + j;
    if (byte_idx < size) {
      uint8_t ch = bytes[byte_idx];
      const char *color_to_use = COLOR_RESET; // Default to reset

      if (is_pattern_byte_in_line[j] && pattern_color != NULL) {
        color_to_use = pattern_color; // Use pattern color if marked
      } else {
        // Apply default coloring if not part of a pattern or no pattern color
        // specified
        color_to_use = isprint(ch) ? COLOR_GREEN : COLOR_CYAN;
      }
      printf("%s%c" COLOR_RESET, color_to_use, isprint(ch) ? ch : '.');
    } else {
      printf(" "); // Padding for short final line
    }
  }
  printf("|\n");
  /*#endregion*/
}
