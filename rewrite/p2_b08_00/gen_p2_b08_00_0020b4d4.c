/* GT PSP EBOOT 0x0020b4d4 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020b4d4(Arg0Object_9bfe9b *object, u32 value2_word, u32 value3)
{
  u8 value2 = (u8) value2_word;
  GT_LOAD_FN(Vcall_0020b4d4_1, GT_LOAD_P(Vtable_0020b4d4_object, object->ptr_0)->ptr_1a8)(object, value2 ^ 1, gt_ptr_from_u32(value3));
  return GT_LOAD_FN(Vcall_0020b4d4_2, GT_LOAD_P(Vtable_0020b4d4_object, object->ptr_0)->ptr_1b0)(object);
}
