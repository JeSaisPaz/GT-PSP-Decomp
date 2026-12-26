/* GT PSP EBOOT 0x00060ac8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00060ac8(GenObj_front_06_arg0_9eba0d *object, u32 value2, u32 value3)
{
  s32 state;
  u32 word;
  state = (u32) gen_callee_629981_0008d124(value2, value3);
  word = 0;
  if (state != 0)
  {
    gen_callee_ec444d_00060a74(object);
    gen_callee_7d2ae3_0008dc54(((void *) GT_LOAD_P(void, object->f_0)) + 0x3f80, value3);
    state = gen_callee_6d27ed_0008d798(((void *) GT_LOAD_P(void, object->f_0)) + 0x3f80, value2, value3);
    word = 1;
    if (state == 0)
    {
      gen_callee_ded81c_0008d6c0(((void *) GT_LOAD_P(void, object->f_0)) + 0x3f80);
      word = 0;
    }
  }
  return word;
}
