/* GT PSP EBOOT 0x002b17e4 - leaf helper */
#include "r5u_core.h"

void fn_str_hbinarywriter_002b17e4(u32 *object, u32 value2, s32 value3, R5uObj_002b17e4_object4 *object4)
{
  R5uFrame_002b17e4 frame;
  u32 result;
  s32 word;
  R5uObj_002b17e4_ptr *entry;
  (void) value2;
  if (value3 == 0)
  {
    r5u_callee_002b17a4(&frame.f_1c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(R5uObjNest_002b17e4_1, frame.f_1c) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afecc);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(R5uObjNest_002b17e4_1, frame.f_1c)->f_1c;
    }
    r5u_callee_00281b1c(frame.f_18, result);
    if (object != frame.f_18)
    {
      r5u_callee_00257ad8(object, frame.f_18[0]);
    }
    r5u_callee_002579ec(frame.f_18);
    r5u_callee_002579ec(&frame.f_1c);
  }
  else
    if (value3 == 1)
  {
    r5u_callee_002b17a4(&frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(R5uObjNest_002b17e4_1, frame.f_20) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afecc);
      entry = GT_LOAD_P(R5uObj_002b17e4_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(R5uObj_002b17e4_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afec4);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(R5uVfn_002b17e4_1, GT_LOAD_P(R5uVt_002b17e4_ptr, entry->f_0)->f_3c)(entry);
    GT_LOAD_P(R5uObjNest_002b17e4_1, frame.f_20)->f_1c = result;
    r5u_callee_002579ec(&frame.f_20);
  }
  return;
}
