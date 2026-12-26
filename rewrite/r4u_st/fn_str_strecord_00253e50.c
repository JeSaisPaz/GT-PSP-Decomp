/* GT PSP EBOOT 0x00253e50 - leaf helper */
#include "r4u_st.h"

u32 fn_str_strecord_00253e50(u32 *object, void *object2)
{
  R4uFrame_00253e50 frame;
  u32 result;
  r4u_callee_00253854(&frame.f_20, object2);
  if (GT_LOAD_P(R4uObj_00253e50_obj1, frame.f_20) == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab7ec);
  }
  result = GT_LOAD_FN(R4uVfn_00253e50_1, GT_LOAD_P(R4uVt_00253e50_obj1, GT_LOAD_P(R4uObj_00253e50_obj1, frame.f_20)->f_0)->f_7c)(GT_LOAD_P(R4uObj_00253e50_obj1, frame.f_20));
  r4u_callee_00281b1c(frame.f_1c, result);
  if (object != frame.f_1c)
  {
    r4u_callee_00257ad8(object, frame.f_1c[0]);
  }
  r4u_callee_002579ec(frame.f_1c);
  return r4u_callee_002579ec(&frame.f_20);
}
