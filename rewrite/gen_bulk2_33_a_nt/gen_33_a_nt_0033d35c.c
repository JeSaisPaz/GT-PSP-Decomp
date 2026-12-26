/* GT PSP EBOOT 0x0033d35c - dispatch a construction event for a matching kind */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033d35c(GenObj_33_a_nt_arg0_9abd91 *object, u32 lookup_key, u32 reserved_a, u32 reserved_b, s32 event_kind, u32 reserved_c, u32 lookup_arg_a, u32 lookup_arg_b)
{
  u32 event_payload[3];
  GenObj_33_a_nt_0033d35c_tmp *slot;
  u64 start_time;
  u8 *base = (u8 *)object;

  (void)reserved_a;
  (void)reserved_b;
  (void)reserved_c;
  if (event_kind == 0xc)
  {
    slot = gen_callee2_0033b098(base + 0x8dc, lookup_key, (s32)lookup_arg_a, (s32)lookup_arg_b);
    if (slot != 0)
    {
      start_time = GT_LOAD_FN(GenVfn_0033d35c_1, GT_LOAD_P(GenVt_0033d35c_object, object->f_0)->f_8c)(object, 0);
      slot->f_30 = start_time;
      event_payload[0] = 0;
      event_payload[1] = 0;
      event_payload[2] = 0;
      gen_callee2_0033c950(object, slot, 0x2711, event_payload, 0xc, 1);
    }
  }
  return;
}
