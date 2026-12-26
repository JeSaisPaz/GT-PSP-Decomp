/* GT PSP EBOOT 0x002575c0 - leaf helper */
#include "r4u_st.h"

void *r4u_st_002575c0(void *value, R4uObj_002575c0_value2 *value2, R4uObj_002575c0_value3 *value3, s32 value4)
{
  R4uFrame_002575c0 frame;
  s32 result;
  R4uObj_002575c0_tmp2 *entry;
  R4uObj_002575c0_ptr *entry2;
  entry2 = GT_LOAD_P(R4uObj_002575c0_ptr, value2->f_38);
  if (entry2 == 0)
  {
    r4u_callee_00257b7c(r4u_str_004abb04);
  }
  result = GT_LOAD_FN(R4uVfn_002575c0_1, GT_LOAD_P(R4uVt_002575c0_ptr, entry2->f_0)->f_120)(entry2);
  entry = GT_LOAD_P(R4uObj_002575c0_tmp2, value3->f_1c);
  if (entry == 0)
  {
    entry = GT_LOAD_P(R4uObj_002575c0_tmp2, value3->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004abb0c);
    }
    entry = GT_LOAD_P(R4uObj_002575c0_tmp2, entry->f_c);
  }
  r4u_callee_00253b54(frame.f_30, &value2->f_38, &value3->f_18, ((void *) entry) + (result * value4));
  r4u_callee_00257a78(value, frame.f_30);
  r4u_callee_002579ec(frame.f_30);
  return value;
}
