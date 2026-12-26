/* GT PSP EBOOT 0x002d4cb0 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002d4cb0(Arg0Object_80885a *object, u32 value2, s32 value3)
{
  u16 word;
  /* s16 slots at object + value2*2 (sll s2,a1,1; lh/sh) */
  if (((value2 - 2) < 0xb) && ((((((s32) ((s16) object->u16_2)) >> (value2 & 0x1f)) & 1U) == 0) || (((s16 *) object)[value2] != value3)))
  {
    FUN_002e7808();
    ((u16 *) object)[value2] = (u16) value3;
    word = (u16) (1 << (value2 & 0x1f));
    object->u16_0 = object->u16_0 | word;
    object->u16_2 = object->u16_2 | word;
    FUN_002e782c();
  }
  return;
}
