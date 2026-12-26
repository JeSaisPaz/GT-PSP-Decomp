/* GT PSP EBOOT 0x0021e1a4 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021e1a4(void *value, GenObj_save_21_arg1_9eba0d *object2)
{
  u32 result;
  void *handle;
  handle = GT_LOAD_P(void, object2->f_0);
  if (handle != 0)
  {
    result = gen_callee_2e8507_0021de34();
    handle = gen_callee_2796d8_00272f20(handle, result);
    if (handle != 0)
    {
      gen_callee_05ffee_00257ad8(value, GT_LOAD_P(void, object2->f_0));
      return 1;
    }
  }
  return 0;
}
