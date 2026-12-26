/* GT PSP EBOOT 0x00253894 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_00253894(u32 value, u32 value2, s32 value3, R4uObj_00253894_object4 *object4)
{
  R4uFrame_00253894 frame;
  u32 result;
  R4uObj_00253894_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    r4u_callee_00253854(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab7ec);
    }
    entry = GT_LOAD_P(R4uObj_00253894_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    result = GT_LOAD_FN(R4uVfn_00253894_1, GT_LOAD_P(R4uVt_00253894_ptr, entry->f_0)->f_3c)(entry);
    r4u_callee2_0025270c(frame.f_20[0], result, ((void *) object4) + 4);
    r4u_callee2_002579ec(frame.f_20);
  }
  return;
}
