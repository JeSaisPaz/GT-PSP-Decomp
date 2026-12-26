/* GT PSP EBOOT 0x000ae1b4 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_000ae1b4(Arg0Object_370bf2 *value, u32 value2, u32 value3)
{
  u32 *aux_ptr;
  u32 word;
  if (((-1) < ((s32) value2)) && (((s32) value2) < value->s32_2e0))
  {
    word = 0;
    if (((s32) value2) < 0)
    {
      aux_ptr = (void *) ((((u8 *) GT_LOAD_P(void, value->voidptr_2f0)) + ((s32) (((~value2) >> 5) * (-4)))) + (-4));
    }
    else
    {
      aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_2f0)) + ((value2 >> 5) * 4));
      word = value2 & 0x1f;
    }
    if (((*aux_ptr) & (1 << word)) != 0)
    {
      FUN_000b0568(value->s32_2dc + (value2 * 0x400), value3);
      return;
    }
  }
  return;
}
