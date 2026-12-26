/* GT PSP EBOOT 0x00256828 - leaf helper */
#include "r4u_st.h"

void r4u_st_00256828(u32 value, u32 value2, s32 value3, R4uObj_00256828_value4 *value4)
{
  R4uFrame_00256828 frame;
  u32 result;
  s32 word;
  R4uObj_00256828_ptr *entry;
  (void) value;
  if (value3 == 2)
  {
    r4u_callee_002566e4(frame.f_28, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(u8, frame.f_28[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004abb60);
    }
    r4u_callee_0024ea18(&frame.f_2c, value4);
    if (((void *) (GT_LOAD_P(u8, frame.f_28[0]) + 0x38)) != (&frame.f_2c))
    {
      r4u_callee_00257ad8(GT_LOAD_P(u8, frame.f_28[0]) + 0x38, frame.f_2c);
    }
    r4u_callee_002579ec(&frame.f_2c);
    r4u_callee_002579ec(frame.f_28);
    r4u_callee2_002566e4(&frame.f_30, value2);
    if (GT_LOAD_P(R4uObjNest_00256828_1, frame.f_30) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004abb60);
      entry = GT_LOAD_P(R4uObj_00256828_ptr, value4->f_4);
    }
    else
    {
      entry = GT_LOAD_P(R4uObj_00256828_ptr, value4->f_4);
    }
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004abb14);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(R4uVfn_00256828_1, GT_LOAD_P(R4uVt_00256828_ptr, entry->f_0)->f_3c)(entry);
    GT_LOAD_P(R4uObjNest_00256828_1, frame.f_30)->f_3c = result;
    r4u_callee_002579ec(&frame.f_30);
  }
  return;
}
