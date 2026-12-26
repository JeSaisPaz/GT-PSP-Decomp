/* GT PSP EBOOT 0x00252f80 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00252f80(u32 value, R4uObj_00252f80_value2 *value2, R4uObj_00252f80_object3 *object3)
{
  R4uFrame_00252f80 frame;
  R4uObj_00252f80_ptr *entry;
  R4uObj_00252f80_ptr2 *entry2;
  R4uFp_00252f80_ptr3 word;
  entry2 = GT_LOAD_P(R4uObj_00252f80_ptr2, value2->f_14);
  if (entry2 == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  entry = GT_LOAD_P(R4uObj_00252f80_ptr, object3->f_0);
  word = GT_LOAD_FN(R4uFp_00252f80_ptr3, GT_LOAD_P(R4uVt_00252f80_ptr2, entry2->f_0)->f_148);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab778);
  }
  GT_LOAD_FN(R4uVfn_00252f80_1, GT_LOAD_P(R4uVt_00252f80_ptr, entry->f_0)->f_5c)(frame.f_30, entry);
  (*word)(value, entry2, value2, frame.f_30);
  r4u_callee_00265d68(frame.f_30);
  return value;
}
