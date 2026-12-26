/* GT PSP EBOOT 0x0012546c - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_0012546c(Arg0Object_7b899c *value)
{
  u32 result;
  u32 word;
  s32 state;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  result = FUN_0012395c(GT_LOAD_P(LocalView_b04_course_03_NestedView_0012546c_1, value->ptr_8));
  field_value = 0x1000;
  if ((result & 0x400) == 0)
  {
    field_value = 0;
  }
  word = 0x2000;
  if ((result & 0x800) == 0)
  {
    word = 0;
  }
  bits = 0x800;
  if (GT_LOAD_P(LocalView_b04_course_03_NestedView_0012546c_1, value->ptr_8)->s8_1fce == '\0')
  {
    bits = 0;
  }
  state = FUN_f5f9_001237bc(gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x8))));
  raw_word = 0x400;
  if (state != 0)
  {
    raw_word = 0;
  }
  data_word = 0x4000;
  if ((result & 0x1000) == 0)
  {
    data_word = 0;
  }
  return ((((data_word | raw_word) | bits) | word) | field_value) | (result & 0x3ff);
}
