/* GT PSP EBOOT 0x000b2600 - indexed table entry selection */
#include "r2_leaf_ptr.h"
#pragma GCC diagnostic ignored "-Wcast-align"

GenObj_mech_lp_000b2600_tmp2 *r2_leafp_000b2600_op(GenObj_mech_lp_000b2600_tmp2 *base, R2LeafpSelector_000b2600 *selector)
{
  GenObj_mech_lp_000b2600_tmp2 *entry;
  s32 next_index;
  u8 first = selector->first;
  u8 second = selector->second;

  entry = (GenObj_mech_lp_000b2600_tmp2 *) (((u8 *) base) + 0xa4 + ((u32) first * 0x48));
  if (first == 0xff)
  {
    entry = (GenObj_mech_lp_000b2600_tmp2 *) (((u8 *) base) + 0x90);
    if ((((u16) second) << 8 | (u16) first) != 0x1ff)
      entry = (GenObj_mech_lp_000b2600_tmp2 *) (((u8 *) base) + 0x88);
  }
  else
  {
    next_index = (s32) second + 1;
    if ((entry->f_40 - 1U) <= (u32) second)
      next_index = 0;
    entry = (GenObj_mech_lp_000b2600_tmp2 *) (((u8 *) entry) + (next_index * 8));
  }
  return entry;
}
