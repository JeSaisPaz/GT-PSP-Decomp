/* GT PSP EBOOT 0x00254c2c - leaf helper */
#include "r4u_st.h"

void fn_str_stobject_00254c2c(u32 value, u32 value2, s32 value3, u32 value4)
{
  R4uFrame_00254c2c frame;
  R4uObj_00254c2c_ptr *entry;
  (void) value;
  if (value3 == 1)
  {
    r4u_callee_0028e548(frame.f_1c, value4);
    r4u_callee_00254b38(&frame.f_20, value2);
    if (frame.f_20 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab8d8);
    }
    if (frame.f_1c[0] == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab8e4);
    }
    entry = r4u_callee_0035e344(8);
    GT_STORE_P(entry->f_0 , r4u_tbl_004ce168);
    entry->f_4 = frame.f_1c[0];
    r4u_callee_00254928(frame.f_20, entry);
    r4u_callee2_002579ec(&frame.f_20);
    r4u_callee2_002579ec(frame.f_1c);
  }
  return;
}
