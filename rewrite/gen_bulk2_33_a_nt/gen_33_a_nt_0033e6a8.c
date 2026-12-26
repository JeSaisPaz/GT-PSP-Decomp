/* GT PSP EBOOT 0x0033e6a8 - query status for a base object and dispatch on match */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_0033e6a8(s32 base, u32 reserved, u32 mode, u8 flags)
{
  u32 lookup_state;
  u32 query_result;
  (void)reserved;
  lookup_state = gen_callee2_0033ae18((u32)(base + 0x8dc), reserved);
  query_result = 0;
  if (lookup_state != 0)
  {
    query_result = gen_callee_0033e618(base, (s32)lookup_state, (s32)mode, flags);
  }
  return query_result;
}
