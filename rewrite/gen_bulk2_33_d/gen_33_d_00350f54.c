/* GT PSP EBOOT 0x00350f54 - raise one request bit in the 0x568e00 state block (shared tail of 0x350fb8) */
#include "gen_bulk2_33_d.h"

u32 gen_33_d_00350f54(void *object, u32 mask)
{
  u32 *word = (u32 *) object;
  u32 seen = word[0x48 / 4];
  u32 old = word[0x70 / 4];
  u32 cleared = old & ~mask;
  if (mask != (mask & seen))
  {
    word[0x48 / 4] = mask | seen;
    word[0x44 / 4] = word[0x44 / 4] | (mask ^ (mask & seen));
    word[0x6c / 4] = word[0x6c / 4] | 1;
    word[0x70 / 4] = cleared;
  }
  else if (old != cleared)
  {
    word[0x70 / 4] = cleared;
    word[0x6c / 4] = word[0x6c / 4] | 1;
  }
  return old;
}
