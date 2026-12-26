/* GT PSP EBOOT 0x0000af48 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_0000af48(void *value, GenObj_front_arg1_9eba0d *object2)
{
  u32 result;
  void *handle;
  handle = GT_LOAD_P(void, object2->f_0);
  if (handle != 0)
  {
    result = gen_callee_00009b84();
    handle = gen_callee_00272f20(handle, result);
    if (handle != 0)
    {
      gen_callee4_00257ad8(value, GT_LOAD_P(void, object2->f_0));
      return 1;
    }
  }
  return 0;
}
