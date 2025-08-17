#include <memd/memd.h>
#include <stdio.h>

#define COLOR_RESET "\033[0m"
#define COLOR_BLACK "\033[30m"
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"

// --- Example Usage (main function for testing) ---
int main() {
  // Sample data
  uint8_t data[] = {
      0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C,
      0x0D, 0x0E, 0x0F, 0x10, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x00, 0x11,
      0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x1A, 0x2B, 0x3C, 0x4D,
      0x5E, 0x6F, 0x70, 0x81, 0x92, 0xA3, 0xB4, 0xC5, 0xD6, 0xE7, 0xF8, 0x00,
      0xDE, 0xAD, 0xBE, 0xEF, 0x12, 0x34, 0x56, 0x78, 0xDE, 0xAD, 0xBE, 0xEF,
      0x9A, 0xBC, 0xDE, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04,
      0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 'H',  'E',  'L',  'L',
      'O',  ' ',  'W',  'O',  'R',  'L',  'D',  '!',  0x00, 0x00, 0x00, 0x00};
  size_t data_size = sizeof(data);
  size_t columns = 16; // Display 16 bytes per line

  printf("--- Original MEMD_print_hex (no pattern) ---\n");
  MEMD_print_hex(data, data_size, columns);
  printf("\n");

  printf(
      "--- MEMD_print_hex_with_pattern (Pattern: 0xDE AD BE EF in RED) ---\n");
  uint8_t pattern1[] = {0xDE, 0xAD, 0xBE, 0xEF};
  MEMD_print_hex_with_pattern(data, data_size, columns, pattern1,
                              sizeof(pattern1), COLOR_RED);
  printf("\n");

  printf("--- MEMD_print_hex_with_pattern (Pattern: 'HELLO' in MAGENTA) ---\n");
  uint8_t pattern2[] = {'H', 'E', 'L', 'L', 'O'};
  MEMD_print_hex_with_pattern(data, data_size, columns, pattern2,
                              sizeof(pattern2), COLOR_MAGENTA);
  printf("\n");

  printf("--- MEMD_print_binary (no pattern) ---\n");
  MEMD_print_binary(data, data_size, 8);
  printf("\n");

  printf("--- MEMD_print_binary_with_pattern (Pattern: 0x00 0x00 0x00 in "
         "YELLOW) ---\n");
  uint8_t pattern3[] = {0x00, 0x00, 0x00};
  MEMD_print_binary_with_pattern(data, data_size, 8, pattern3,
                                 sizeof(pattern3), COLOR_YELLOW);
  printf("\n");

  printf("--- MEMD_print_binary_with_pattern (Pattern: 0x0F 0x10 0xAA in BLUE, "
         "spanning lines) ---\n");
  uint8_t pattern4[] = {0x0F, 0x10, 0xAA};
  MEMD_print_binary_with_pattern(data, data_size, 8, pattern4,
                                 sizeof(pattern4), COLOR_BLUE);
  printf("\n");

  printf("--- MEMD_print_struct_hex (with label) ---\n");
  MEMD_print_struct_hex(data, data_size, columns, "My Sample Data (Hex)");
  printf("\n");

  printf("--- MEMD_print_struct_binary (with label) ---\n");
  MEMD_print_struct_binary(data, data_size, 8, "My Sample Data (Binary)");
  printf("\n");

  return 0;
}
