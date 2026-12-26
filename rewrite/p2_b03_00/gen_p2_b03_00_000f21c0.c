/* GT PSP EBOOT 0x000f21c0 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f21c0(Arg0Object_ee9a91 *value, s32 value2)
{
  u8 word;
  s32 *aux_ptr;
  s32 offset;
  FUN_000f20dc(value);
  aux_ptr = FUN_0036061c((value2 * 0x10c) + 4);
  *aux_ptr = value2;
  aux_ptr = (s32 *) (((u8 *) aux_ptr) + 4);
  if (value2 != 0)
  {
    offset = 1;
    do
    {
      word = value2 != offset;
      offset = offset + 1;
    }
    while (word);
  }
  GT_STORE_P(value->ptr_c , aux_ptr);
  if (aux_ptr != 0)
  {
    value->s32_10 = value2;
    value->u8_14 = 1;
    FUN_000f1bd8(value);
  }
  return (u8) (aux_ptr != 0);
}
