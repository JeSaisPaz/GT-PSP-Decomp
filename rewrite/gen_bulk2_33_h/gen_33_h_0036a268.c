/* GT PSP EBOOT 0x0036a268 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036a268(u32 value, u32 value2)
{
  return ((((u64) value2) << 32) | ((u32) value)) & 0x7fffffffffffffff;
}
