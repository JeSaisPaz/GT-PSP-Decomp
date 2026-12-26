/* GT PSP EBOOT 0x0025b674 - leaf helper */
#include "p2r4_b09_00.h"
void gen_p2r4_b09_00_0025b674(Arg0Object_47d98c *object, u32 value2, void *value3, u32 value4)
{
  u32 state;
  s32 offset;
  state = GT_LOAD_FN(Vcall_0025b674_1, GT_LOAD_P(Vtable_0025b674_object, object->ptr_0)->ptr_d8)(object);
  if (state <= value2)
  {
    return;
  }
  offset = GT_LOAD_FN(Vcall_0025b674_1, GT_LOAD_P(Vtable_0025b674_object, object->ptr_0)->ptr_d8)(object);
  if (value4 < (offset - value2))
  {
    offset = GT_LOAD_FN(Vcall_0025b674_1, GT_LOAD_P(Vtable_0025b674_object, object->ptr_0)->ptr_d8)(object);
    value4 = offset - value2;
  }
  FUN_3c4d_00375a88((((u8 *) object) + value2) + 0x14, value3, value4);
  return;
}
