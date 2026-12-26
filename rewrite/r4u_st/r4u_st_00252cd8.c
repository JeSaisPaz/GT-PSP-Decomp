/* GT PSP EBOOT 0x00252cd8 - leaf helper */
#include "r4u_st.h"

void r4u_st_00252cd8(R4uObj_00252cd8_object *object, R4uObj_00252cd8_object2 *object2, u32 value3)
{
  s32 state;
  R4uObj_00252cd8_ptr *entry;
  R4uFp_00252cd8_ptr2 word;
  entry = GT_LOAD_P(R4uObj_00252cd8_ptr, object->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  state = GT_LOAD_FN(R4uVfn_00252cd8_1, GT_LOAD_P(R4uVt_00252cd8_ptr, entry->f_0)->f_160)(entry);
  if (state == 0)
  {
    entry = GT_LOAD_P(R4uObj_00252cd8_ptr, object->f_14);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab798);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(R4uVfn_00252cd8_1, GT_LOAD_P(R4uVt_00252cd8_ptr, entry->f_0)->f_164)(entry);
    if (state == 0)
    {
      return;
    }
    word = GT_LOAD_FN(R4uFp_00252cd8_ptr2, GT_LOAD_P(R4uVt_00252cd8_object, object->f_0)->f_a0);
  }
  else
  {
    entry = GT_LOAD_P(R4uObj_00252cd8_ptr, object2->f_0);
    word = GT_LOAD_FN(R4uFp_00252cd8_ptr2, GT_LOAD_P(R4uVt_00252cd8_object, object->f_0)->f_88);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    object2 = (R4uObj_00252cd8_object2 *) GT_LOAD_FN(R4uVfn_00252cd8_2, GT_LOAD_P(R4uVt_00252cd8_ptr, entry->f_0)->f_4c)(entry);
  }
  (*word)(object, object2, value3);
  return;
}
