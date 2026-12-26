/* GT PSP EBOOT 0x00076cdc - leaf helper */
#include "g2x_extra.h"
s32 gen_g2x_extra_00076cdc(Arg0Object_a5acdf *value, s32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  s32 word;
  u8 *aux_ptr;
  value = (Arg0Object_a5acdf *) (((u8 *) (((void *) value) + (value2 * 0x38))) + 0x20);
  aux_ptr = ((void *) value) + 0x28;
  word = (s32) gt_u32_from_ptr(aux_ptr);
  if (value3 == '\0')
  {
    word = value->s32_1c;
  }
  return word;
}
