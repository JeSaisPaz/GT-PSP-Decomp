/* GT PSP EBOOT 0x0024eab8 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024eab8(u32 value, u32 value2, u32 value3, s32 value4, u32 value5, void *value6)
{
  R4uFrame_0024eab8 frame;
  void *handle;
  frame.f_40 = value2;
  r4u_callee_00257ab8(frame.f_3c, &frame.f_40);
  if ((-1) < value4)
  {
    handle = r4u_callee_00257c20(0x44, 4);
    r4u_callee_0025770c(handle, frame.f_3c, value4);
    GT_STORE_P(frame.f_4c , handle);
    r4u_callee_00257ab8(&frame.f_44, &frame.f_4c);
    if (((void *) frame.f_3c) != (&frame.f_44))
    {
      r4u_callee3_00257ad8(frame.f_3c, GT_LOAD_P(s32, frame.f_44));
    }
    r4u_callee2_002579ec(&frame.f_44);
  }
  if (GT_LOAD_P(R4uObj_0024eab8_obj1, frame.f_3c[0]) == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab4a8);
  }
  GT_LOAD_FN(R4uVfn_0024eab8_1, GT_LOAD_P(R4uVt_0024eab8_obj1, GT_LOAD_P(R4uObj_0024eab8_obj1, frame.f_3c[0])->f_0)->f_124)(GT_LOAD_P(R4uObj_0024eab8_obj1, frame.f_3c[0]));
  handle = r4u_callee_00257c20(0x18, 4);
  r4u_callee_00252018(handle, value3, 0, value5, value6);
  GT_STORE_P(frame.f_50 , handle);
  r4u_callee_00257ab8(frame.f_48, &frame.f_50);
  r4u_callee_00253b54(value, frame.f_3c, frame.f_48, 0);
  r4u_callee2_002579ec(frame.f_48);
  r4u_callee2_002579ec(frame.f_3c);
  return value;
}
