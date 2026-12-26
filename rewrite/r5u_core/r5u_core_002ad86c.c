/* GT PSP EBOOT 0x002ad86c - leaf helper */
#include "r5u_core.h"

void r5u_core_002ad86c(u32 value, u32 value2, s32 value3, R5uObj_002ad86c_object4 *object4)
{
  R5uFrame_002ad86c frame;
  u32 result;
  R5uObj_002ad86c_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    r5u_callee_002ad7ec(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afb24);
    }
    entry = GT_LOAD_P(R5uObj_002ad86c_ptr, object4->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afaf0);
    }
    result = GT_LOAD_FN(R5uVfn_002ad86c_1, GT_LOAD_P(R5uVt_002ad86c_ptr, entry->f_0)->f_44)(entry);
    r5u_callee_002ad488(frame.f_20[0], result);
    r5u_callee2_002579ec(frame.f_20);
  }
  return;
}
