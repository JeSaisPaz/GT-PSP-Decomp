/* GT PSP EBOOT 0x00290b90 - leaf helper */
#include "p2r9g_b10_00.h"
void p2r9g_p2r9g_b10_00_00290b90(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_4656df *object3)
{
  u8 result;
  s32 offset;
  LocalView_p2r9g_b10_00_00290b90_ptr *object_ptr;
  offset = value->s32_14;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_00290b90_ptr, object3->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ae11c);
  }
  result = GT_LOAD_FN(Vcall_00290b90_1, GT_LOAD_P(Vtable_00290b90_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  *((u8 *) ((__INTPTR_TYPE__) (offset + value2))) = result;
  return;
}
