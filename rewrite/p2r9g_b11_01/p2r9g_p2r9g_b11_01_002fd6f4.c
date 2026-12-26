/* GT PSP EBOOT 0x002fd6f4 - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fd6f4(Arg0Object_e43763 *value, Arg1Object_1e14fe *value2)
{
  s16 word;
  FUN_002fd070(value2, value);
  value2->u16_6 = value->u16_50;
  word = -1;
  if (value2 != 0)
  {
    word = (s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) value2))) - GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd6f4_1, value->ptr_58)->u32_0)) >> 3)));
  }
  if (value->s16_50 == (-1))
  {
    value->s16_52 = word;
  }
  value->s16_50 = word;
  value->s32_54 = value->s32_54 + 1;
  return;
}
