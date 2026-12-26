/* GT PSP EBOOT 0x001795d0 - leaf helper */
#include "p2r8_b05_00.h"
u32 p2r8_p2r8_b05_00_001795d0(Arg0Object_1b9052 *object, u32 value2, void *value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  u8 word;
  void *cursor;
  LocalView_p2r8_b05_00_001795d0_tmp2 *object_ptr;
  cursor = (void *) GT_LOAD_FN(Vcall_001795d0_1, GT_LOAD_P(Vtable_001795d0_object, object->ptr_0)->ptr_c)(object, gt_ptr_from_u32(value2), value3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
  object_ptr = FUN_003ea8b8(cursor, value3);
  word = (cursor + 4) != object_ptr;
  if (word)
  {
    GT_LOAD_FN(Vcall_001795d0_2, GT_LOAD_P(Vtable_001795d0_object, object->ptr_0)->ptr_10)(object, object_ptr->u32_14, value2);
  }
  return (u8) (word);
}
