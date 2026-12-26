/* GT PSP EBOOT 0x00255014 - leaf helper */
#include "r4u_st.h"

u32 fn_str_stobject_00255014(u32 *object)
{
  R4uFrame_00255014 frame;
  R4uObj_00255014_ptr *entry;
  entry = r4u_callee_00257c20(0x3c, 4);
  r4u_callee_00265b3c(frame.f_20, r4u_str_004ab8d8);
  r4u_callee2_0024e660(entry, frame.f_20);
  r4u_callee_00265d68(frame.f_20);
  GT_STORE_P(entry->f_0 , r4u_tbl_004badf8);
  entry->f_38 = 0;
  GT_STORE_P(frame.f_1c , entry);
  r4u_callee_00257ab8(frame.f_18, &frame.f_1c);
  if (object != frame.f_18)
  {
    r4u_callee_00257ad8(object, frame.f_18[0]);
  }
  return r4u_callee_002579ec(frame.f_18);
}
