/* GT PSP EBOOT 0x002b2414 - leaf helper */
#include "r5u_core.h"

void fn_str_hbinaryreader_002b2414(u32 *object, u32 value2, s32 value3, R5uObj_002b2414_object4 *object4)
{
  R5uFrame_002b2414 frame;
  u32 result;
  s32 word;
  R5uObj_002b2414_ptr *entry;
  (void) value2;
  if (value3 == 0)
  {
    r5u_callee_002b21dc(&frame.f_1c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(R5uObjNest_002b2414_1, frame.f_1c) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004b0034);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(R5uObjNest_002b2414_1, frame.f_1c)->f_24;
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
    r5u_callee_002b21dc(&frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(R5uObjNest_002b2414_1, frame.f_20) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004b0034);
      entry = GT_LOAD_P(R5uObj_002b2414_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(R5uObj_002b2414_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afff8);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(R5uVfn_002b2414_1, GT_LOAD_P(R5uVt_002b2414_ptr, entry->f_0)->f_3c)(entry);
    GT_LOAD_P(R5uObjNest_002b2414_1, frame.f_20)->f_24 = result;
    r5u_callee_002579ec(&frame.f_20);
  }
  return;
}
