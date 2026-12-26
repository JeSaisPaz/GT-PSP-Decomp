/* GT PSP EBOOT 0x0024fc58 - leaf helper */
#include "r4u_st.h"

void fn_str_ststructure_0024fc58(u32 value, u32 value2, s32 value3, R4uObj_0024fc58_object4 *object4)
{
  R4uFrame_0024fc58 frame;
  s32 state;
  R4uObj_0024fc58_ptr *entry;
  R4uFp_0024fc58_ptr2 word;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    r4u_callee2_0024f34c(frame.f_28, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(R4uObj_0024fc58_obj1, frame.f_28[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab5a0);
    }
    entry = GT_LOAD_P(R4uObj_0024fc58_ptr, object4->f_0);
    word = GT_LOAD_FN(R4uFp_0024fc58_ptr2, GT_LOAD_P(R4uVt_0024fc58_obj1, GT_LOAD_P(R4uObj_0024fc58_obj1, frame.f_28[0])->f_0)->f_108);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab520);
    }
    GT_LOAD_FN(R4uVfn_0024fc58_1, GT_LOAD_P(R4uVt_0024fc58_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    (*word)(GT_LOAD_P(R4uObj_0024fc58_obj1, frame.f_28[0]), &frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
    r4u_callee_002579ec(frame.f_28);
  }
  return;
}
