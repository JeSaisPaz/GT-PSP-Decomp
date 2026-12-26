/* GT PSP EBOOT 0x002fe018 - leaf helper */
#include "p2r9g_b11_01.h"
void *p2r9g_p2r9g_b11_01_002fe018(Arg0Object_8f1087 *value, Arg1Object_3677d2 *value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)
{
  LocalView_p2r9g_b11_01_002fe018_tmp *object_ptr;
  object_ptr = (void *) FUN_002fdb2c(value, value3, value4, value5, value6, value7);
  if (object_ptr != 0)
  {
    object_ptr->u16_52 = value2->u16_4;
    value2->u16_4 = ((s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - value->s32_60)) >> 2)))) * (-0x30c3);
  }
  return object_ptr;
}
