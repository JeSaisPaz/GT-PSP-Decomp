/* GT PSP EBOOT 0x0008dd28 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008dd28(u32 value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  (void) value;
  if (value2 == '\x01')
  {
    gen_callee_94aa92_0008dc5c(gt_ptr_from_u32(value));
  }
  else
  {
    gen_callee_1334c1_0008d8f8(gt_ptr_from_u32(value));
  }
  return;
}
