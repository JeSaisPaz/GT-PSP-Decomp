/* GT PSP EBOOT 0x0033e100 - forward a replacement identifier when the event kind matches */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033e100(u32 entity, u32 reserved_a, u32 reserved_b, GenObj_33_a_nt_arg3_b82320 *replacement, s32 event_kind)
{
  (void)reserved_a;
  (void)reserved_b;
  if (event_kind == 0xc)
  {
    gen_callee3_0033daf4((s32)entity, (s32)replacement->f_8);
    return;
  }
  return;
}
