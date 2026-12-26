/* GT PSP EBOOT 0x0024f814 - leaf helper */
#include "r4u_st.h"

void fn_str_ststructure_0024f814(u32 value, u32 value2, s32 value3, R4uObj_0024f814_object4 *object4)
{
  R4uFrame_0024f814 frame;
  u32 result;
  s32 word;
  u8 *handle;
  R4uObj_0024f814_ptr2 *entry;
  s32 *handle2;
  (void) value;
  handle = frame.f_40;
  if (value3 == 2)
  {
    handle2 = &frame.f_34;
    r4u_callee_0024ea18(frame.f_30, ((void *) object4) + 4);
    r4u_callee_0024f34c(handle2, value2);
    if (frame.f_34 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab5a0);
      entry = GT_LOAD_P(R4uObj_0024f814_ptr2, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(R4uObj_0024f814_ptr2, object4->f_0);
    }
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab520);
      word = 0;
    }
    else
    {
      (void) word;
    }
    handle = frame.f_38;
    GT_LOAD_FN(R4uVfn_0024f814_1, GT_LOAD_P(R4uVt_0024f814_ptr2, entry->f_0)->f_5c)(handle, entry);
    r4u_callee_004197a4(frame.f_34, handle, frame.f_30);
  }
  else
  {
    if (value3 != 3)
    {
      return;
    }
    handle2 = &frame.f_3c;
    r4u_callee_0024ea18(frame.f_30, ((void *) object4) + 4);
    r4u_callee_0024f34c(handle2, value2);
    if (frame.f_3c == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab5a0);
      entry = GT_LOAD_P(R4uObj_0024f814_ptr2, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(R4uObj_0024f814_ptr2, object4->f_0);
    }
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab520);
      word = 0;
    }
    else
    {
      (void) word;
    }
    GT_LOAD_FN(R4uVfn_0024f814_1, GT_LOAD_P(R4uVt_0024f814_ptr2, entry->f_0)->f_5c)(frame.f_40, entry);
    entry = GT_LOAD_P(R4uObj_0024f814_ptr2, object4->f_8);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab520);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(R4uVfn_0024f814_2, GT_LOAD_P(R4uVt_0024f814_ptr2, entry->f_0)->f_3c)(entry);
    r4u_callee_0024f5a4(frame.f_3c, frame.f_40, frame.f_30, result, 0);
  }
  r4u_callee_00265d68(handle);
  r4u_callee2_002579ec(handle2);
  r4u_callee_002579ec(frame.f_30);
  return;
}
