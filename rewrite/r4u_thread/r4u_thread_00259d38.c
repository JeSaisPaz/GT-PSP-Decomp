/* GT PSP EBOOT 0x00259d38 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00259d38(u32 value, u32 value2, s32 value3, R4uObj_00259d38_object4 *object4)
{
  R4uFrame_00259d38 frame;
  R4uObj_00259d38_ptr *entry;
  u64 result;
  (void) value;
  if (value3 == 1)
  {
    r4u_callee_00259cf8(frame.f_20, value2);
    if (frame.f_20[0] == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ac0b4);
    }
    entry = GT_LOAD_P(R4uObj_00259d38_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ac080);
    }
    result = GT_LOAD_FN(R4uVfn_00259d38_1, GT_LOAD_P(R4uVt_00259d38_ptr, entry->f_0)->f_50)(entry);
    r4u_callee_002598d4(frame.f_20[0], value2, (s32) result, (s32) (((u64) result) >> 0x20));
    r4u_callee_002579ec(frame.f_20);
  }
  return;
}
