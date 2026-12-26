/* GT PSP EBOOT 0x002b0cec - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b0cec(u8 *object, R5uObj_002b0cec_object2 *object2)
{
  R5uFrame_002b0cec frame;
  u32 result;
  R5uObj_002b0cec_ptr *entry;
  entry = GT_LOAD_P(R5uObj_002b0cec_ptr, object2->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afe0c);
  }
  result = GT_LOAD_FN(R5uVfn_002b0cec_1, GT_LOAD_P(R5uVt_002b0cec_ptr, entry->f_0)->f_3c)(entry);
  r5u_callee_00281b1c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    r5u_callee_00257ad8(object, frame.f_20[0]);
  }
  return r5u_callee_002579ec(frame.f_20);
}
