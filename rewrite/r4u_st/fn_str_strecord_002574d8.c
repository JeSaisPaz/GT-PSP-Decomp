/* GT PSP EBOOT 0x002574d8 - leaf helper */
#include "r4u_st.h"

u32 fn_str_strecord_002574d8(R4uObj_002574d8_value *value, R4uObj_002574d8_value2 *value2, s32 value3, u32 value4)
{
  R4uFrame_002574d8 frame;
  s32 result;
  R4uObj_002574d8_tmp2 *entry;
  R4uObj_002574d8_ptr *entry2;
  entry2 = GT_LOAD_P(R4uObj_002574d8_ptr, value->f_38);
  if (entry2 == 0)
  {
    r4u_callee_00257b7c(r4u_str_004abb04);
  }
  result = GT_LOAD_FN(R4uVfn_002574d8_1, GT_LOAD_P(R4uVt_002574d8_ptr, entry2->f_0)->f_120)(entry2);
  entry = GT_LOAD_P(R4uObj_002574d8_tmp2, value2->f_1c);
  if (entry == 0)
  {
    entry = GT_LOAD_P(R4uObj_002574d8_tmp2, value2->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004abb0c);
    }
    entry = GT_LOAD_P(R4uObj_002574d8_tmp2, entry->f_c);
  }
  r4u_callee_00253b54(frame.f_30, &value->f_38, &value2->f_18, ((void *) entry) + (result * value3));
  if (frame.f_30[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004abbb4);
  }
  r4u_callee_00252824(frame.f_30[0], value4);
  return r4u_callee2_002579ec(frame.f_30);
}
