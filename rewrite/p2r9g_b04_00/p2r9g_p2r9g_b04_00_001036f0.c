/* GT PSP EBOOT 0x001036f0 - leaf helper */
#include "p2r9g_b04_00.h"
u32 p2r9g_p2r9g_b04_00_001036f0(Arg0Object_123f48 *value, s32 value2)
{
  u32 word;
  u32 data_word;
  word = value->u32_4;
  data_word = 0;
  if (((u32) ((__UINTPTR_TYPE__) value)) == ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)))
  {
    word = value->u32_18;
    if (value2 < ((s32) ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18))))
    {
      word = value->u32_1c;
      word = *((u32 *) ((__INTPTR_TYPE__) ((((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) + (value2 * 0x20)) + 4)));
      data_word = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
    }
  }
  return data_word;
}
