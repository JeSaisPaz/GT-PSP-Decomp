/* GT PSP EBOOT 0x00041a0c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00041a0c(void *value, GenObj_front_04_arg1_9eba0d *object2)
{
  u32 result;
  void *handle;
  handle = GT_LOAD_P(void, object2->f_0);
  if (handle != 0)
  {
    result = gen_callee_3b9838_00041790();
    handle = gen_callee_2796d8_00272f20(handle, result);
    if (handle != 0)
    {
      gen_callee_05ffee_00257ad8(value, GT_LOAD_P(void, object2->f_0));
      return 1;
    }
  }
  return 0;
}
