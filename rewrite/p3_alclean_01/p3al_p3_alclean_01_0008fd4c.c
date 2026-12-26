/* GT PSP EBOOT 0x0008fd4c - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_0008fd4c(Arg0Object_016eae *object, u32 value2, Arg2Object_e52fd5 *object3)
{
  Arg2Object_e52fd5 *object_ptr;
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  value = object3->u32_4;
  data_word = object3->u32_8;
  field_value = object3->u32_c;
  raw_word = object3->u32_10;
  bits = object3->u32_14;
  code_word = object3->u32_18;
  word = object3->u32_0;
  object_ptr = (value2 * 0x20) + GT_LOAD_P(void, GT_LOAD_P(Arg2Object_e52fd5, object->ptr_0)->voidptr_8);
  object_ptr->u32_1c = object3->u32_1c;
  object_ptr->u32_0 = word;
  object_ptr->u32_4 = value;
  object_ptr->u32_8 = data_word;
  object_ptr->u32_c = field_value;
  object_ptr->u32_10 = raw_word;
  object_ptr->u32_14 = bits;
  object_ptr->u32_18 = code_word;
  if (GT_LOAD_P(Arg2Object_e52fd5, object->ptr_0)->u32_4 < value2)
  {
    GT_LOAD_P(Arg2Object_e52fd5, object->ptr_0)->u32_4 = value2;
  }
  return;
}
