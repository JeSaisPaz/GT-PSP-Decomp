/* GT PSP EBOOT 0x003531f4 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_003531f4(Arg0Object_b293d0 *object)
{
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  s32 offset;
  offset = 0xe2;
  do
  {
    value = object->u32_c;
    field_value = object->u32_8;
    raw_word = object->u32_4;
    if (((s32) value) < (-8))
    {
      value = 0xfffffff8;
    }
    if (7 < ((s32) value))
    {
      value = 7;
    }
    word = offset << 0x18;
    data_word = object->u32_0;
    if (((s32) field_value) < (-8))
    {
      field_value = 0xfffffff8;
    }
    if (7 < ((s32) field_value))
    {
      field_value = 7;
    }
    if (((s32) raw_word) < (-8))
    {
      raw_word = 0xfffffff8;
    }
    if (7 < ((s32) raw_word))
    {
      raw_word = 7;
    }
    if (((s32) data_word) < (-8))
    {
      data_word = 0xfffffff8;
    }
    if (7 < ((s32) data_word))
    {
      data_word = 7;
    }
    offset = offset + 1;
    *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (((word | ((value & 0xf) << 0xc)) | ((field_value & 0xf) << 8)) | ((raw_word & 0xf) << 4)) | (data_word & 0xf);
    object = ((void *) object) + 0x10;
    GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  }
  while (offset != 0xe6);
  return;
}
