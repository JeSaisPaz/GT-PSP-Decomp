/* GT PSP EBOOT 0x00318dc8 - leaf helper */
#include "p2r9g_b12_00.h"
void *p2r9g_p2r9g_b12_00_00318dc8(Arg0Object_cc58eb *object, void *value2, u32 value3)
{
  u32 state;
  void *aux_ptr;
  aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object->voidptr_8))));
  state = object->s32_4 - object->s32_8;
  FUN_00378830(aux_ptr, value2, state);
  if (value3 < state)
  {
    *(((u8 *) aux_ptr) + value3) = 0;
  }
  return FUN_00318b80(object);
}
