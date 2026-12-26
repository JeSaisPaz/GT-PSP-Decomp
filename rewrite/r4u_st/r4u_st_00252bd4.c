/* GT PSP EBOOT 0x00252bd4 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00252bd4(u32 value, R4uObj_00252bd4_object2 *object2, R4uObj_00252bd4_object3 *object3)
{
  s32 state;
  u32 result;
  R4uObj_00252bd4_ptr *entry;
  R4uFp_00252bd4_ptr2 word;
  entry = GT_LOAD_P(R4uObj_00252bd4_ptr, object2->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  state = GT_LOAD_FN(R4uVfn_00252bd4_2, GT_LOAD_P(R4uVt_00252bd4_ptr, entry->f_0)->f_160)(entry);
  if (state == 0)
  {
    entry = GT_LOAD_P(R4uObj_00252bd4_ptr, object2->f_14);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab798);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(R4uVfn_00252bd4_2, GT_LOAD_P(R4uVt_00252bd4_ptr, entry->f_0)->f_164)(entry);
    if (state == 0)
    {
      r4u_callee3_00272aa0(value, object2);
    }
    else
    {
      GT_LOAD_FN(R4uVfn_00252bd4_1, GT_LOAD_P(R4uVt_00252bd4_object2, object2->f_0)->f_9c)(value, object2, object3);
    }
  }
  else
  {
    entry = GT_LOAD_P(R4uObj_00252bd4_ptr, object3->f_0);
    word = GT_LOAD_FN(R4uFp_00252bd4_ptr2, GT_LOAD_P(R4uVt_00252bd4_object2, object2->f_0)->f_84);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    result = GT_LOAD_FN(R4uVfn_00252bd4_3, GT_LOAD_P(R4uVt_00252bd4_ptr, entry->f_0)->f_4c)(entry);
    (*word)(value, object2, result);
  }
  return value;
}
