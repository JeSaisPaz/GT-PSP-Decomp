/* GT PSP EBOOT 0x002ac0e8 - leaf helper */
#include "r5u_core.h"

void r5u_core_002ac0e8(u32 value, u32 value2, s32 value3, R5uObj_002ac0e8_object4 *object4)
{
  R5uFrame_002ac0e8 frame;
  u32 result;
  R5uObj_002ac0e8_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    r5u_callee_002ac068(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afaac);
    }
    entry = GT_LOAD_P(R5uObj_002ac0e8_ptr, object4->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afa78);
    }
    result = GT_LOAD_FN(R5uVfn_002ac0e8_1, GT_LOAD_P(R5uVt_002ac0e8_ptr, entry->f_0)->f_48)(entry);
    r5u_callee_002abd04(frame.f_20[0], result);
    r5u_callee2_002579ec(frame.f_20);
  }
  return;
}
