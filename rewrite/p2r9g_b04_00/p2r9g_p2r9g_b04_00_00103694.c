/* GT PSP EBOOT 0x00103694 - leaf helper */
#include "p2r9g_b04_00.h"
u32 p2r9g_p2r9g_b04_00_00103694(Arg0Object_cc88d6 *value, u32 value2)
{
  u8 word;
  u32 data_word;
  u32 field_value;
  LocalView_p2r9g_b04_00_00103694_ptr *object_ptr;
  s32 offset;
  s32 delta;
  data_word = value->u32_4;
  delta = 0;
  if (((u32) ((__UINTPTR_TYPE__) value)) == ((((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18)))
  {
    data_word = value->u32_10;
    data_word = (((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18);
    word = 0 < ((s32) data_word);
    while (1)
    {
      offset = delta * 0x20;
      delta = delta + 1;
      if (!word)
        break;
      field_value = value->u32_14;
      object_ptr = (LocalView_p2r9g_b04_00_00103694_ptr *) ((__INTPTR_TYPE__) (offset + ((((field_value << 0x18) | (((field_value >> 8) & 0xff) << 0x10)) | (((field_value >> 0x10) & 0xff) << 8)) | (field_value >> 0x18))));
      field_value = object_ptr->u32_0;
      if (((((field_value << 0x18) | (((field_value >> 8) & 0xff) << 0x10)) | (((field_value >> 0x10) & 0xff) << 8)) | (field_value >> 0x18)) == value2)
      {
        data_word = object_ptr->u32_4;
        return (((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18);
      }
      word = delta < ((s32) data_word);
    }

  }
  return 0;
}
