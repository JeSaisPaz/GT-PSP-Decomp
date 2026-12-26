/* GT PSP EBOOT 0x0024ed3c - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024ed3c(u32 value, u32 value2, s32 value3, u32 value4, void *value5)
{
  R4uFrame_0024ed3c frame;
  R4uObj_0024ed3c_ptr *entry;
  void *handle;
  void *handle2;
  frame.f_40 = value2;
  r4u_callee_00257ab8(frame.f_3c, &frame.f_40);
  if ((-1) < value3)
  {
    handle = r4u_callee_00257c20(0x44, 4);
    r4u_callee_0025770c(handle, frame.f_3c, value3);
    GT_STORE_P(frame.f_4c , handle);
    r4u_callee_00257ab8(&frame.f_44, &frame.f_4c);
    if (((void *) frame.f_3c) != (&frame.f_44))
    {
      r4u_callee3_00257ad8(frame.f_3c, GT_LOAD_P(s32, frame.f_44));
    }
    r4u_callee2_002579ec(&frame.f_44);
  }
  entry = GT_LOAD_P(R4uObj_0024ed3c_ptr, frame.f_3c[0]);
  if (GT_LOAD_P(R4uObj_0024ed3c_ptr, frame.f_3c[0]) == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab4a8);
  }
  GT_LOAD_FN(R4uVfn_0024ed3c_2, GT_LOAD_P(R4uVt_0024ed3c_ptr, entry->f_0)->f_15c)(entry, 0);
  if (GT_LOAD_P(R4uObj_0024ed3c_ptr, frame.f_3c[0]) == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab4a8);
  }
  handle = GT_LOAD_FN(R4uVfn_0024ed3c_1, GT_LOAD_P(R4uVt_0024ed3c_ptr, GT_LOAD_P(R4uObj_0024ed3c_ptr, frame.f_3c[0])->f_0)->f_120)(GT_LOAD_P(R4uObj_0024ed3c_ptr, frame.f_3c[0]));
  handle2 = r4u_callee_00257c20(0x18, 4);
  r4u_callee2_00252018(handle2, 0, handle, value4, value5);
  GT_STORE_P(frame.f_50 , handle2);
  r4u_callee_00257ab8(frame.f_48, &frame.f_50);
  r4u_callee_00253b54(value, frame.f_3c, frame.f_48, 0);
  r4u_callee2_002579ec(frame.f_48);
  r4u_callee2_002579ec(frame.f_3c);
  return value;
}
