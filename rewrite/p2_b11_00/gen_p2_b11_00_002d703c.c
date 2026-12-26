/* GT PSP EBOOT 0x002d703c - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002d703c(Arg0Object_ce6098 *value)
{
  if (((value->s8_16 < '\x01') && (GT_LOAD_FN(Vcall_002d703c_1, value->ptr_48) != 0)) && (value->s32_40 <= value->s32_54))
  {
    FUN_002e7808();
    value->s8_16 = value->s8_16 + '\x01';
    FUN_002e782c();
    GT_LOAD_FN(Vcall_002d703c_1, value->ptr_48)(value->u32_50, value->u32_4c);
    FUN_002e7808();
    value->s8_16 = value->s8_16 + (-1);
    FUN_002e782c();
  }
  return;
}
