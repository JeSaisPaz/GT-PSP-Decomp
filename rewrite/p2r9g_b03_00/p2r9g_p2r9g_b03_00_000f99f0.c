/* GT PSP EBOOT 0x000f99f0 - leaf helper */
#include "p2r9g_b03_00.h"
void p2r9g_p2r9g_b03_00_000f99f0(Arg0Object_cd63f9 *object, s32 value2)
{
  u8 word;
  u32 value;
  u32 offset;
  s32 delta;
  u32 *aux_ptr;
  u32 distance;
  u32 data_word;
  value = object->u32_4;
  data_word = object->u32_0;
  distance = 0;
  value = ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)) + value2;
  object->u32_4 = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
  while (1)
  {
    word = ((((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18)) <= distance;
    delta = distance * 4;
    distance = distance + 1;
    if (word)
      break;
    value = object->u32_4;
    aux_ptr = (u32 *) ((__INTPTR_TYPE__) (delta + ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18))));
    value = *aux_ptr;
    offset = (((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
    value = value2 + offset;
    if (offset != 0)
    {
      *aux_ptr = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
      data_word = object->u32_0;
    }
  }

  return;
}
