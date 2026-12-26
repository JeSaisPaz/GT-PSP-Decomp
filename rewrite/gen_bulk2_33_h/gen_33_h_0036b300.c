/* GT PSP EBOOT 0x0036b300 - adjust the high sign bit when the comparison reports a negative result */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036b300(u32 tag, u32 payload)
{
  s32 comparison;
  comparison = gen_callee_0036dbd0(tag, payload, 0, 0);
  if (comparison < 0)
  {
    return gen_callee_0036b1b8(tag, payload ^ 0x80000000);
  }
  return gen_callee_0036b1b8(tag, payload);
}
