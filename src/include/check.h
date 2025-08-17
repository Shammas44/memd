#ifndef CHECK_MEMD_H
#define CHECK_MEMD_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define MEMD_INDEX_NONE ((size_t)(-1))

bool MEMD_check_zeroed(const void *ptr, size_t size);

/**
 * Checks if the memory region [ptr, ptr + size) is fully zeroed (0x00).
 *
 * @param ptr Memory pointer to inspect
 * @param size Size in bytes
 * @param first_bad_index Optional output: index of the first non-zero byte (if
 * any)
 * @return true if fully zeroed, false otherwise
 */
bool MEMD_check_zeroed_verbose(const void *ptr, size_t size,
                               size_t *first_bad_index);

/**
 * Checks if a memory region is entirely filled with a given byte pattern.
 *
 * @param ptr Pointer to the memory region
 * @param size Size of the region in bytes
 * @param pattern Byte value to check against (e.g. 0xFF, 0x00)
 * @return true if all bytes match the pattern, false otherwise
 */
bool MEMD_check_pattern(const void *ptr, size_t size, uint8_t pattern);


/**
 * Checks if the memory region [ptr, ptr + size) is entirely filled with a given
 * byte pattern.
 *
 * @param ptr Pointer to memory
 * @param size Number of bytes to check
 * @param pattern The byte pattern to compare against
 * @param first_mismatch Optional: output index of the first mismatching byte
 * @return true if all bytes match the pattern, false otherwise
 */
bool MEMD_check_pattern_verbose(const void *ptr, size_t size, uint8_t pattern,
                                size_t *first_mismatch);
#endif
