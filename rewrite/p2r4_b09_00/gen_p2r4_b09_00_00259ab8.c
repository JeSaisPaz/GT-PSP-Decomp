/* GT PSP EBOOT 0x00259ab8 - leaf helper */
#include "p2r4_b09_00.h"
void gen_p2r4_b09_00_00259ab8(Arg0Object_6bbb4f *object, u32 value2, void *value3, u32 value4)
{
  u32 state;
  s32 offset;
  state = GT_LOAD_FN(Vcall_00259ab8_1, GT_LOAD_P(Vtable_00259ab8_object, object->ptr_0)->ptr_d8)(object);
  if (state <= value2)
  {
    return;
  }
  offset = GT_LOAD_FN(Vcall_00259ab8_1, GT_LOAD_P(Vtable_00259ab8_object, object->ptr_0)->ptr_d8)(object);
  if (value4 < (offset - value2))
  {
    offset = GT_LOAD_FN(Vcall_00259ab8_1, GT_LOAD_P(Vtable_00259ab8_object, object->ptr_0)->ptr_d8)(object);
    value4 = offset - value2;
  }
  FUN_3c4d_00375a88((((u8 *) object) + value2) + 0x18, value3, value4);
  return;
}
