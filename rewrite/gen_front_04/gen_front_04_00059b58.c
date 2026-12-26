/* GT PSP EBOOT 0x00059b58 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059b58(GenObj_front_04_arg0_a87b1a *value, u32 value2, void *value3)
{
  GenObj_front_04_00059b58_tmp *entry;
  s32 offset;
  GenObj_front_04_00059b58_tmp3 *entry2;
  (void) value2;
  entry2 = ((void *) value) + 0x50;
  gen_callee_8a99bb_000a2c18(entry2, gt_ptr_from_u32(value2));
  gen_callee_ff4da1_000a1938(entry2, 0);
  gen_callee_5e9de0_000a2c18(((void *) value) + 0x120, entry2);
  value->f_15 = 0;
  offset = 0;
  entry2 = (void *) value;
  entry = (void *) value;
  do
  {
    offset = offset + 1;
    entry->f_40 = 0;
    entry = ((void *) entry) + 1;
    entry2->f_44 = 0xffffffff;
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 2);
  gen_callee_e1fc69_00093470(((void *) value) + 0x58, value3);
  value->f_40 = 1;
  return;
}
