/* GT PSP EBOOT 0x00383774 - leaf helper */
#include "gen_bulk2_33_m.h"

u32 gen_33_m_00383774(GenVt_00383774_value *value, u32 value2, u32 value3)
{
  GenFrame_00383774 frame;
  gen_callee_00272aa0(frame.f_20);
  GT_LOAD_FN(GenVfn_00383774_1, value->f_18)(frame.f_20, value2, 1, value3);
  return gen_callee_002579ec(frame.f_20);
}
