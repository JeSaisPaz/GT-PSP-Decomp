/* GT PSP EBOOT 0x00318b80 - leaf helper */
#include "p2r9g_b12_00.h"
Arg0Object_8ac776 *p2r9g_p2r9g_b12_00_00318b80(Arg0Object_8ac776 *object)
{
  s32 result;
  *((u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u32, object->ptr_0))) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object->voidptr_4))))) + (-1)))) = 0;
  result = FUN_00331f60(GT_LOAD_P(u32, object->ptr_0));
  object->s32_8 = result;
  return object;
}
