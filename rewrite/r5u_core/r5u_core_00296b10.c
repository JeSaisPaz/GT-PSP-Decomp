/* GT PSP EBOOT 0x00296b10 - leaf helper */
#include "r5u_core.h"

void r5u_core_00296b10(u32 value, u32 value2, s32 value3, R5uObj_00296b10_object4 *object4)
{
  R5uFrame_00296b10 frame;
  u32 result;
  R5uObj_00296b10_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    r5u_callee_00294674(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae3cc);
    }
    entry = GT_LOAD_P(R5uObj_00296b10_ptr, object4->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae328);
    }
    result = GT_LOAD_FN(R5uVfn_00296b10_1, GT_LOAD_P(R5uVt_00296b10_ptr, entry->f_0)->f_3c)(entry);
    r5u_callee_00296ad4(frame.f_20[0], result);
    r5u_callee2_002579ec(frame.f_20);
  }
  return;
}
