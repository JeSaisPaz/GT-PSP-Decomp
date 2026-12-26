/* GT PSP EBOOT 0x0035d540 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_33_retry_arg0_b6a3ff *gen_33_retry_0035d540(GenObj_33_retry_arg0_b6a3ff *object, s32 value2, u32 value3)
{
  void *handle;
  s32 state;
  handle = gen_callee_678a8f_0035d3d8(value3);
  if ((handle != 0) && ((state = gen_callee_b568a3_0035d534(object), state == 0)))
  {
    handle = gen_callee_88b486_00374040(value2, handle);
    GT_STORE_P(object->f_0_ptr1 , handle);
    if (handle != 0)
    {
      object->f_4 = 1;
      if (value2 == 0)
      {
        gen_callee_1bf5d3_003773c0(handle, 0, 2, 0);
        return object;
      }
      return object;
    }
  }
  return 0;
}
