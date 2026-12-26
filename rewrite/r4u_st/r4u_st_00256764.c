/* GT PSP EBOOT 0x00256764 - leaf helper */
#include "r4u_st.h"

R4uObj_00256764_ptr *r4u_st_00256764(u32 value, u32 value2)
{
  R4uFrame_00256764 frame;
  R4uObj_00256764_ptr *entry;
  (void) value;
  entry = r4u_callee_0035e344(0x14);
  GT_STORE_P(entry->f_0 , r4u_tbl_004cdf30);
  r4u_callee_00272aa0(((void *) entry) + 4);
  GT_STORE_P(entry->f_0 , r4u_tbl_004ce2b8);
  frame.f_20[0] = value2;
  r4u_callee_00257ab8(((void *) entry) + 8, frame.f_20);
  entry->f_c = 0;
  entry->f_10 = 0;
  return entry;
}
