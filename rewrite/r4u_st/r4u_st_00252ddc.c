/* GT PSP EBOOT 0x00252ddc - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00252ddc(R4uObj_00252ddc_value *value, R4uObj_00252ddc_object2 *object2)
{
  R4uFrame_00252ddc frame;
  u8 word;
  s32 state;
  R4uObj_00252ddc_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00252ddc_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  state = GT_LOAD_FN(R4uVfn_00252ddc_1, GT_LOAD_P(R4uVt_00252ddc_ptr, entry->f_0)->f_164)(entry);
  word = 0;
  if (state != 0)
  {
    entry = GT_LOAD_P(R4uObj_00252ddc_ptr, object2->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    GT_LOAD_FN(R4uVfn_00252ddc_2, GT_LOAD_P(R4uVt_00252ddc_ptr, entry->f_0)->f_5c)(frame.f_20, entry);
    state = r4u_callee_002526a8(value, frame.f_20);
    word = state != 0;
    r4u_callee_00265d68(frame.f_20);
  }
  return (u8) (word);
}
