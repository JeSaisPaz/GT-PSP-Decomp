/* GT PSP EBOOT 0x00342444 - locate the first free slot among eight records */
#include "gen_bulk2_33_a_nt.h"

s32 gen_33_a_nt_00342444(u8 *base, s32 variant)
{
  s32 status;
  s32 index;
  u8 entry_status;

  status = (s32)gen_callee_00343ce0(base, variant);
  if (status != 0)
  {
    base = base + 0x489c;
    for (index = 0; index < 8; index++)
    {
      entry_status = gen_callee_0033b910(base);
      if (entry_status == 0)
      {
        gen_callee2_0033b7cc((u16 *)(void *)base, (u32)(variant + 0x1a));
        return status;
      }
      base = base + 0x16;
    }
  }
  return status;
}
