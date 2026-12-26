/* GT PSP EBOOT 0x004188f0 - leaf helper */
#include "p2r8_b16_00.h"
s32 fn_str_abcdefghijklmnopqrstuvwxyzab_004188f0(u32 value, Arg1Object_34a840 *object2, Arg2Object_2c39a4 *object3, u32 value4)
{
  u32 word;
  u32 data_word;
  u8 field_value;
  u32 raw_word;
  u32 bits;
  s32 offset;
  (void) value;
  bits = 0;
  offset = 0;
  for (; 2 < value4; value4 = value4 - 3)
  {
    raw_word = (u32) object3->u8_2;
    data_word = ((u32) object3->u8_0) << 0x10;
    word = ((u32) object3->u8_1) << 8;
    bits = (data_word | word) | raw_word;
    object2->u8_0 = ((u32 *) GT_LOAD_P(void, gen_ptr_004dd298))[object3->u8_0 >> 2];
    object3 = ((void *) object3) + 3;
    offset = offset + 4;
    object2->u8_1 = ((u32 *) GT_LOAD_P(void, gen_ptr_004dd298))[((data_word & 0x3ffff) | word) >> 0xc];
    object2->u8_2 = ((u32 *) GT_LOAD_P(void, gen_ptr_004dd298))[((word & 0xfff) | raw_word) >> 6];
    object2->u8_3 = ((u32 *) GT_LOAD_P(void, gen_ptr_004dd298))[raw_word & 0x3f];
    object2 = ((void *) object2) + 4;
  }

  if (value4 != 0)
  {
    bits = ((s32) ((s8) object3->u8_0)) << 0x10;
  }
  if (value4 == 2)
  {
    bits = bits | (((s32) ((s8) object3->u8_1)) << 8);
  }
  else
    if (value4 == 0)
  {
    return offset;
  }
  field_value = 0x3d;
  object2->u8_0 = ((u32 *) GT_LOAD_P(void, gen_ptr_004dd298))[(bits & 0xffffff) >> 0x12];
  object2->u8_1 = ((u32 *) GT_LOAD_P(void, gen_ptr_004dd298))[(bits & 0x3ffff) >> 0xc];
  if (value4 == 2)
  {
    field_value = ((u32 *) GT_LOAD_P(void, gen_ptr_004dd298))[(bits & 0xfff) >> 6];
  }
  object2->u8_2 = field_value;
  object2->u8_3 = 0x3d;
  return offset + 4;
}
