/* GT PSP EBOOT 0x003083dc - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_003083dc(Arg0Object_b48200 *value, Arg1Object_d921c4 *value2)
{
  s32 state;
  GT_STORE_P(value->ptr_8 , value2);
  if (GT_LOAD_FN(Vcall_003083dc_1, value->ptr_18) != 0)
  {
    state = GT_LOAD_FN(Vcall_003083dc_1, value->ptr_18)(value->u32_1c, value);
    if ((-1) < state)
    {
      value2->s32_b8 = state;
      value2->s32_bc = state >> 0x1f;
    }
  }
  value2->u32_a8 = value->u32_4;
  return;
}
