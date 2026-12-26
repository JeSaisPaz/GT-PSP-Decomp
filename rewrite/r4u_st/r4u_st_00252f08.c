/* GT PSP EBOOT 0x00252f08 - leaf helper */
#include "r4u_st.h"

void r4u_st_00252f08(u32 value, R4uObj_00252f08_object2 *object2, u32 value3)
{
  R4uFrame_00252f08 frame;
  R4uObj_00252f08_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00252f08_ptr, object2->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab778);
  }
  GT_LOAD_FN(R4uVfn_00252f08_1, GT_LOAD_P(R4uVt_00252f08_ptr, entry->f_0)->f_5c)(frame.f_20, entry);
  r4u_callee2_002525c0(value, frame.f_20, value3);
  r4u_callee_00265d68(frame.f_20);
  return;
}
