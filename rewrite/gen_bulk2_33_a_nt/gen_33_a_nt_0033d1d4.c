/* GT PSP EBOOT 0x0033d1d4 - dispatch a guarded event to a looked-up object */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_0033d1d4(u8 *base, u32 query_key, u32 event_id, u32 first_arg, u32 second_arg, u8 flags)
{
  void *lookup_handle;
  u32 event_result;

  gen_callee_003304e0(base + 0x12c);
  lookup_handle = gen_callee_0033ae18(base + 0x8dc, (s32)query_key);
  event_result = 0;
  if (lookup_handle != 0)
  {
    event_result = gen_callee_0033c950((s32 *)(void *)base, (u16 *)(void *)lookup_handle, event_id, first_arg, second_arg, flags);
  }
  gen_callee_0033057c(base + 0x12c);
  return event_result;
}
