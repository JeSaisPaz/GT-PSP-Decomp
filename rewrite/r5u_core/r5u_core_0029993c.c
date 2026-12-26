/* GT PSP EBOOT 0x0029993c - leaf helper */
#include "r5u_core.h"

u32 r5u_core_0029993c(u32 value, u32 value2, R5uObj_0029993c_object3 *object3)
{
  R5uFrame_0029993c frame;
  u32 *cursor;
  s32 state;
  void *handle;
  u32 result;
  R5uObj_0029993c_ptr2 *entry;
  r5u_callee_00265654(frame.f_58, gt_ptr_from_u32(value2));
  r5u_callee_002998ac(&frame.f_54, value, frame.f_58);
  if (frame.f_54 == 0)
  {
    handle = r5u_callee_00257c20(0x38, 4);
    r5u_callee_0027a914(handle, frame.f_58);
    GT_STORE_P(frame.f_60 , handle);
    r5u_callee_00257ab8(&frame.f_5c, &frame.f_60);
    result = 0;
    r5u_callee2_00257ad8(&frame.f_54, frame.f_5c);
    r5u_callee_002579ec(&frame.f_5c);
    state = r5u_callee_00299890(value, value2, &frame.f_54);
    if (state != 0)
    {
      r5u_callee_00297f4c(value, &frame.f_54);
      frame.f_3c = 0;
      frame.f_4c = 0;
      frame.f_48 = 0;
      GT_STORE_P(frame.f_44 , &frame.f_4c);
      GT_STORE_P(frame.f_40 , &frame.f_4c);
      if (frame.f_54 == 0)
      {
        r5u_callee_00257b7c(r5u_str_004ae570);
      }
      r5u_callee_002791f8(frame.f_54, frame.f_50);
      for (cursor = GT_LOAD_P(void, frame.f_44); cursor != (&frame.f_4c); cursor = r5u_callee_0035b100(cursor))
      {
        entry = GT_LOAD_P(void, object3->f_0_ptr);
        if (entry == 0)
        {
          r5u_callee_00257b7c(r5u_str_004ae570);
        }
        GT_LOAD_FN(R5uVfn_0029993c_1, GT_LOAD_P(R5uVt_0029993c_ptr2, entry->f_0)->f_110)(entry, cursor + 4, cursor + 5);
      }

      result = 1;
      r5u_callee_003fc860(frame.f_50, frame.f_48);
    }
  }
  else
  {
    state = object3->f_0;
    if (state == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae570);
    }
    r5u_callee_0027a99c(state, &frame.f_54, r5u_arrs32_004f2fa0, r5u_arrs32_004f2fdc);
    result = 1;
  }
  r5u_callee2_002579ec(&frame.f_54);
  r5u_callee_00265d68(frame.f_58);
  return result;
}
