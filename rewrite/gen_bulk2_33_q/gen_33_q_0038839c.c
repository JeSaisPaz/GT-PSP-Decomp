/* GT PSP EBOOT 0x0038839c - leaf helper */
#include "gen_bulk2_33_q.h"

void gen_33_q_0038839c(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_002579ec(((void *) value2) + 0xc);
  gen_callee_002579ec(((void *) value2) + 8);
  gen_callee_0005a31c(value2);
  gen_callee2_00360654(value2);
  return;
}
