# Memd

A simple C library for debuggig memory issues.

## 📦 Core Goals of the Library

* Print memory in readable ways (hex, ASCII, structs)
* Detect memory corruption / overwrites
* Inspect raw pointers, structs, buffers
* Help with debugging malloc/free and initialization issues

---

### ✅ Suggested Functions for the Library

- [x] print_hex
- [x] print_binary
- [x] dump_struct
- [x] check_zeroed
- [x] check_pattern
- [ ] memory_snapshot
- [ ] detect_overflow_guard
- [ ] memory_diff
- [ ] assert_aligned
- [ ] print_allocation_stats
- [ ] bonuses

---

## How to Build

This project uses a `Makefile` to build a static library (`.a`) and a shared library (`.so`).

### Dependencies

Before building, ensure you have `gcc` and `make` installed.

### Standard Build

To build the static and shared libraries, run `make` from the project root.

```bash
make
```

### Build with Debugging Symbols

For development, you can build with debugging symbols by setting the `OPTION` variable.

```bash
make OPTION=dev
```

### Building for CI

The project is configured to run tests in a CI environment (e.g., GitHub Actions) using a specific `OPTION` value that enables position-independent code (PIC) for shared libraries. You can manually run this command:

```bash
make OPTION=test
```

---

## How to Install

The `Makefile` includes `install` and `uninstall` targets to place the compiled libraries and header files in the correct system directories (`/usr/local/lib` and `/usr/local/include`).

**Install the libraries:**

```bash
sudo make install
```

**Uninstall the libraries:**

```bash
sudo make uninstall
```

---

## How to Use

To use the `memd` in your C project, you need to include the header and link against the shared library.

1.  **Include the header file**:

    ```c
    #include <memd/memd.h>
    ```

2.  **Link against the library**: When compiling your application, link with the `-l` flag and specify the library's location if it's not in a standard path.

    ```bash
    gcc your_app.c -o your_app -l memd
    ```
---

## Testing

The project's `Makefile` includes a `test` target to build and run the unit tests using the Criterion C test framework.

**Running tests:**

```bash
make OPTION=test run_test
```

---

## Important Considerations

* **Compiler Flags**: The `Makefile` includes checks for `OPTION=test` to add the `-fPIC` flag, which is crucial for building shared libraries on Linux. Ensure your build environment is configured correctly.

* **Dynamic Linking**: When you run an application that links dynamically to `lilogger.so`, the system needs to know where to find the shared library at runtime. Running `sudo make install` places it in `/usr/local/lib`, a standard location. If you install it elsewhere, you may need to add the path to your `LD_LIBRARY_PATH` environment variable.

---

#### 🔍 1. `print_hex(const void *data, size_t size)`

* Colored hex + ASCII view.
* Consider supporting:

  * Custom width (e.g., 8, 16, 32 bytes per row)
  * Output to file or string

---

#### 📄 2. `print_binary(const void *data, size_t size)`

* Shows memory in **binary** format per byte.

```c
// 01000001 01000010 00000000 ...
```

---

#### 📦 3. `dump_struct(const void *ptr, size_t size, const char *label)`

* Wrapper around `print_hex()` that:

  * Labels the struct
  * Optionally logs type name

```c
dump_struct(&my_struct, sizeof(my_struct), "MyStruct");
```

---

#### 🧪 4. `check_zeroed(const void *ptr, size_t size)`

* Verifies if memory is fully zero-initialized.
* Helpful to detect uninitialized memory.

```c
if (!check_zeroed(buf, 256)) { puts("Buffer not clean"); }
```

---

#### 🔁 5. `check_pattern(const void *ptr, size_t size, uint8_t pattern)`

* Verifies if memory is filled with a repeated pattern.

```c
check_pattern(buf, 128, 0xCC); // Detect stack marker overwrites
```

---

#### 💥 6. `detect_overflow_guard(uint8_t *buf, size_t size, uint8_t guard)`

* Appends a guard byte or region (e.g., `0xDEADBEAF`)
* Later, checks if guard region was overwritten

Useful for:

* Overflow detection in dynamic allocations
* Stack guard pattern checking

---

#### 🧠 7. `memory_snapshot(const void *data, size_t size, char *out_str, size_t max_len)`

* Converts memory to printable string form (like `xxd -p`)
* Useful in tests, logs, or CI output

---

#### 📏 8. `memory_diff(const void *a, const void *b, size_t size)`

* Shows where two memory regions differ.

```c
memory_diff(buf1, buf2, 32); // Print first difference
```

---

#### 🛑 9. `assert_aligned(const void *ptr, size_t alignment)`

* Assert a pointer is aligned to 4, 8, 16 bytes
* Useful for SIMD, networking, etc.

---

#### 📈 10. `print_allocation_stats()`

* If wrapping `malloc/free`, track:

  * Allocated size
  * Unfreed blocks
  * Peak memory usage
* Optional but very useful in debugging memory leaks

---

### 🔧 Bonus (If You Wrap malloc/free):

```c
void *dbg_malloc(size_t size);
void  dbg_free(void *ptr);
void  dbg_mem_report();
```

---

### 🔐 Optional Debugging Tools

| Feature                 | Use Case                                     |
| ----------------------- | -------------------------------------------- |
| `trace_allocs()`        | Log each malloc/free with stack trace        |
| `validate_heap_block()` | Check integrity of a known malloc region     |
| `memcpy_safe()`         | Checked `memcpy` with bounds guard           |
| `debug_fill()`          | Fill buffers with `0xAA`/`0xCC`/`0xDEADBEEF` |

---

### 🗂 Recommended Structure

```
memdebug/
├── memdebug.h            # Main public API (umbrella header)
├── print.h               # Hex/binary/ASCII output
├── check.h               # Memory validation helpers
├── snapshot.h            # Memory diff, snapshot, comparison
├── guard.h               # Overflow/underflow protection
├── alloc.h               # (Optional) Allocation tracking
```
