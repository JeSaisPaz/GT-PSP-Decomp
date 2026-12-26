/* GT PSP EBOOT 0x003f533c - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f533c(GenObj_3d_k_arg0_20387f *object, s32 value2, s32 value3)
{
  s32 result;
  s64 state;
  s32 result2;
  result = (value3 - value2) >> 3;
  object->f_0 = result;
  object->f_4 = 0;
  object->f_8 = 0;
  state = gen_callee_003f5270(result, 0);
  result2 = (s32) (((u64) state) >> 0x20);
  object->f_4 = result2;
  object->f_8 = (s32) state;
  if (state < 0x100000000)
  {
    return;
  }
  gen_callee_003f530c((s32) state, result2, value2, object);
  return;
}
