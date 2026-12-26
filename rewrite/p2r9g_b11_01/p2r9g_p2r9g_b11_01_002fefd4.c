/* GT PSP EBOOT 0x002fefd4 - leaf helper */
#include "p2r9g_b11_01.h"
s16 *p2r9g_p2r9g_b11_01_002fefd4(s32 *object, Arg1Object_80885a *object2, Arg2Object_67e3e4 *value3, Arg3Object_003ccc *value4)
{
  u16 word;
  s16 *aux_ptr;
  if (object2 != 0)
  {
    if ((value4->u16_e2 & 0x4000) != 0)
    {
      aux_ptr = (void *) FUN_002fefa4(object, value3, value4);
      return aux_ptr;
    }
    word = value3->u16_ea;
    value4->u16_e2 = value4->u16_e2 | 0x4000;
    value4->u16_ea = word;
    value4->s16_ee = object2->u16_0;
    object2->u16_0 = ((s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) value4))) - (*object))) >> 4)))) * (-0x1111);
    object2->u16_2 = (object2->u16_2 & 0xc000U) | ((((s16) (((s32) (((u32) ((u16) object2->u16_2)) << 0x12)) >> 0x12)) + 1U) & 0x3fff);
  }
  return (void *) object2;
}
