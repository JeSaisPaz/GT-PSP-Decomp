/* GT PSP EBOOT 0x00322b74 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00322b74(Arg0Object_8a93e8 *object, s32 value2, u32 value3, u8 value4)
{
  FUN_00322a80(object);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d5648);
  object->u8_28 = value4;
  FUN_00322b28(object, value3, 0xffffffff);
  object->u32_1c = value2 + (-1);
  object->u32_24 = ((s32) ((__INTPTR_TYPE__) object)) + 0x2a;
  object->u32_14 = value2;
  object->u32_18 = value2;
  object->u32_10 = 0;
  FUN_00321968(object);
  return;
}
