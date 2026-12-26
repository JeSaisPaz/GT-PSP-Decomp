/* GT PSP EBOOT 0x002409f8 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_002409f8(u32 value, u32 value2, s32 value3, R4uObj_002409f8_object4 *object4)
{
  R4uFrame_002409f8 frame;
  u32 result;
  u32 result2;
  R4uObj_002409f8_ptr *entry;
  R4uFp_002409f8_ptr2 word;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    r4u_callee_002409b8(frame.f_30, value2);
    if (GT_LOAD_P(R4uObj_002409f8_obj1, frame.f_30[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9e28);
    }
    entry = GT_LOAD_P(R4uObj_002409f8_ptr, object4->f_0);
    word = GT_LOAD_FN(R4uFp_002409f8_ptr2, GT_LOAD_P(R4uVt_002409f8_obj1, GT_LOAD_P(R4uObj_002409f8_obj1, frame.f_30[0])->f_0)->f_e0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9df4);
    }
    result = GT_LOAD_FN(R4uVfn_002409f8_1, GT_LOAD_P(R4uVt_002409f8_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(R4uObj_002409f8_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9df4);
    }
    result2 = GT_LOAD_FN(R4uVfn_002409f8_2, GT_LOAD_P(R4uVt_002409f8_ptr, entry->f_0)->f_d8)(entry);
    (*word)(GT_LOAD_P(R4uObj_002409f8_obj1, frame.f_30[0]), 0, result, result2);
    r4u_callee_002579ec(frame.f_30);
  }
  return;
}
