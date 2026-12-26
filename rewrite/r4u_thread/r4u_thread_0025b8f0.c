/* GT PSP EBOOT 0x0025b8f0 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025b8f0(u32 value, u32 value2, s32 value3, R4uObj_0025b8f0_object4 *object4)
{
  R4uFrame_0025b8f0 frame;
  u32 result;
  R4uObj_0025b8f0_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    r4u_callee_0025b8b0(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ac12c);
    }
    entry = GT_LOAD_P(R4uObj_0025b8f0_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ac0f8);
    }
    result = GT_LOAD_FN(R4uVfn_0025b8f0_1, GT_LOAD_P(R4uVt_0025b8f0_ptr, entry->f_0)->f_4c)(entry);
    r4u_callee_0025b504(frame.f_20[0], result);
    r4u_callee_002579ec(frame.f_20);
  }
  return;
}
