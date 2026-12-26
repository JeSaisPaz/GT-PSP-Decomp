/* GT PSP EBOOT 0x000ae994 - leaf helper */
#include "g2s_split.h"
s32 gen_g2s_split_000ae994(Arg0Object_0e3854 *value, u32 value2)
{
  u32 *aux_ptr;
  s32 word;
  u32 data_word;
  data_word = 0;
  if (((s32) value2) < 0)
  {
    aux_ptr = (void *) ((((u8 *) GT_LOAD_P(void, value->voidptr_2f0)) + ((s32) (((~value2) >> 5) * (-4)))) + (-4));
  }
  else
  {
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_2f0)) + ((value2 >> 5) * 4));
    data_word = value2 & 0x1f;
  }
  word = 0;
  if (((*aux_ptr) & (1 << data_word)) != 0)
  {
    word = value->s32_2dc + (value2 * 0x400);
  }
  return word;
}
