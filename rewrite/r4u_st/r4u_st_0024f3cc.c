/* GT PSP EBOOT 0x0024f3cc - leaf helper */
#include "r4u_st.h"

R4uObj_0024f3cc_ptr *r4u_st_0024f3cc(R4uObj_0024f3cc_value *value, u32 value2)
{
  R4uFrame_0024f3cc frame;
  R4uObj_0024f3cc_ptr *entry;
  u32 word;
  word = value->f_44;
  entry = r4u_callee_0035e344(0x18);
  GT_STORE_P(entry->f_0 , r4u_tbl_004cdf30);
  r4u_callee_00272aa0(((void *) entry) + 4);
  GT_STORE_P(entry->f_0 , r4u_tbl_004cdf18);
  frame.f_30[0] = value2;
  r4u_callee_00257ab8(((void *) entry) + 8, frame.f_30);
  GT_STORE_P(entry->f_10 , ((void *) value) + 0x3c);
  entry->f_14 = word;
  entry->f_c = word;
  return entry;
}
