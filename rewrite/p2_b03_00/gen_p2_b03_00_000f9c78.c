/* GT PSP EBOOT 0x000f9c78 - leaf helper */
#include "p2_b03_00.h"
float gen_p2_b03_00_000f9c78(u32 *object, s32 value2)
{
  s32 state;
  u32 *aux_ptr;
  u32 word;
  u32 value;
  value = 0xbf800000;
  word = *object;
  if (((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) == 0x47636966)
  {
    state = FUN_000f9a60(object);
    value = 0xbf800000;
    if (value2 < state)
    {
      aux_ptr = FUN_000f9a84(object, value2);
      word = *aux_ptr;
      value = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
    }
  }
  return gt_fpu_from_bits(value);
}
