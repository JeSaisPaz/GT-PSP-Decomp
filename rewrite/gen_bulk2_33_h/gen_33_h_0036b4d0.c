/* GT PSP EBOOT 0x0036b4d0 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036b4d0(float fvalue)
{
  if (fvalue < 0.0f)
  {
    return gen_callee_0036b37c(-fvalue);
  }
  return gen_callee2_0036b37c(fvalue);
}
