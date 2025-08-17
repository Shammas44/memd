#include "check.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

bool MEMD_check_zeroed(const void *ptr, size_t size) {
  /*#region*/
  const uint8_t *bytes = (const uint8_t *)ptr;

  for (size_t i = 0; i < size; ++i) {
    if (bytes[i] != 0x00) {
      return false;
    }
  }

  return true;
  /*#endregion*/
}

bool MEMD_check_zeroed_verbose(const void *ptr, size_t size,
                               size_t *first_bad_index) {
  /*#region*/
  const uint8_t *bytes = (const uint8_t *)ptr;

  for (size_t i = 0; i < size; ++i) {
    if (bytes[i] != 0x00) {
      if (first_bad_index != NULL) {
        *first_bad_index = i;
      }
      return false;
    }
  }

  // If requested, indicate "none bad"
  if (first_bad_index != NULL) {
    *first_bad_index = MEMD_INDEX_NONE;
  }

  return true;
  /*#endregion*/
}

bool MEMD_check_pattern(const void *ptr, size_t size, uint8_t pattern) {
  /*#region*/
  const uint8_t *bytes = (const uint8_t *)ptr;

  for (size_t i = 0; i < size; ++i) {
    if (bytes[i] != pattern) {
      return false;
    }
  }

  return true;
  /*#endregion*/
}

bool MEMD_check_pattern_verbose(const void *ptr, size_t size, uint8_t pattern,
                                size_t *first_mismatch) {
  /*#region*/
  const uint8_t *bytes = (const uint8_t *)ptr;

  for (size_t i = 0; i < size; ++i) {
    if (bytes[i] != pattern) {
      if (first_mismatch) {
        *first_mismatch = i;
      }
      return false;
    }
  }

  if (first_mismatch) {
    *first_mismatch = MEMD_INDEX_NONE; // Sentinel value: no mismatch
  }

  return true;
  /*#endregion*/
}
