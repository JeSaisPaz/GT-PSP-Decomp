/* GT PSP EBOOT 0x0024eec4 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024eec4(u32 *object, u32 value2, s32 value3, R4uObj_0024eec4_object4 *object4)
{
  R4uFrame_0024eec4 frame;
  R4uObj_0024eec4_ptr *entry;
  u32 result;
  result = 0xffffffff;
  if (0 < value3)
  {
    entry = GT_LOAD_P(R4uObj_0024eec4_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab4b8);
    }
    result = GT_LOAD_FN(R4uVfn_0024eec4_1, GT_LOAD_P(R4uVt_0024eec4_ptr, entry->f_0)->f_3c)(entry);
  }
  r4u_callee_0024ea18(&frame.f_30, value2);
  if (frame.f_30 == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab4a8);
  }
  r4u_callee_0024ed3c(frame.f_2c, frame.f_30, result, 0, 0);
  if (object != frame.f_2c)
  {
    r4u_callee4_00257ad8(object, frame.f_2c[0]);
  }
  r4u_callee2_002579ec(frame.f_2c);
  return r4u_callee_002579ec(&frame.f_30);
}
