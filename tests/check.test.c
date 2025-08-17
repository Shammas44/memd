#include <criterion/criterion.h>
#include <memd/memd.h>
#define T MEMD

static void setup(void) {
  /*#region*/

  /*#endregion*/
}

static void teardown(void) {
  /*#region*/

  /*#endregion*/
}

Test(T, check, .fini = teardown, .init = setup) {
  /*#region*/
  char msg[10];
  memset((void *)msg, 0, sizeof(char) * 10);
  size_t index;
  memset(&index, 0, sizeof(size_t));
  MEMD_print_hex(&index, sizeof(size_t), sizeof(size_t));
  MEMD_check_zeroed_verbose(&msg, sizeof(char) * 10, &index);
  MEMD_print_hex(&index, sizeof(size_t), sizeof(size_t));
  size_t num1 = 10000;
  MEMD_print_binary(&num1, sizeof(size_t), sizeof(size_t));
  /*#endregion*/
}
