/* GT PSP EBOOT 0x00252e8c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00252e8c(u32 value, u32 value2, R4uObj_00252e8c_object3 *object3)
{
  R4uFrame_00252e8c frame;
  R4uObj_00252e8c_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00252e8c_ptr, object3->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab778);
  }
  GT_LOAD_FN(R4uVfn_00252e8c_1, GT_LOAD_P(R4uVt_00252e8c_ptr, entry->f_0)->f_5c)(frame.f_20, entry);
  r4u_callee2_00252630(value, value2, frame.f_20);
  r4u_callee_00265d68(frame.f_20);
  return value;
}
