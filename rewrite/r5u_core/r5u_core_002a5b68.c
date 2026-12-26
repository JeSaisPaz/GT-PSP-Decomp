/* GT PSP EBOOT 0x002a5b68 - leaf helper */
#include "r5u_core.h"

void *r5u_core_002a5b68(u32 value, u8 *object2)
{
  R5uFrame_002a5b68 frame;
  u32 result;
  R5uObj_002a5b68_ptr *entry;
  result = r5u_callee_002a4f38(gt_ptr_from_u32(value));
  entry = r5u_callee_002a5ac8(value, result);
  if (entry == 0)
  {
    r5u_callee2_00272aa0(frame.f_20, value, object2);
    if (((void *) object2) != frame.f_20)
    {
      r5u_callee_00257ad8(object2, frame.f_20[0]);
    }
    return gt_ptr_from_u32(r5u_callee_002579ec(frame.f_20));
  }
  else
  {
    return GT_LOAD_FN(R5uVfn_002a5b68_1, GT_LOAD_P(R5uVt_002a5b68_ptr, entry->f_0)->f_c)(entry, gt_ptr_from_u32(value), object2);
  }
}
