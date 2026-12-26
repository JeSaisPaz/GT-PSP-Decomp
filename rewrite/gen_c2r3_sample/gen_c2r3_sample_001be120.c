/* GT PSP EBOOT 0x001be120 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_c2r3_sample_001be120(void *value, GenObj_c2r3_sample_arg1_9eba0d *object2)
{
  u32 result;
  void *handle;
  handle = GT_LOAD_P(void, object2->f_0);
  if (handle != 0)
  {
    result = gen_callee_001bd6f4();
    handle = gen_callee_00272f20(handle, result);
    if (handle != 0)
    {
      gen_callee2_00257ad8(value, GT_LOAD_P(void, object2->f_0));
      return 1;
    }
  }
  return 0;
}
