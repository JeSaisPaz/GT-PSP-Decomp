/* GT PSP EBOOT 0x0033e5d8 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void *gen_33_a_nt_0033e5d8(GenObj_33_a_nt_arg0_1d14ee *object, u32 value2, u16 value3)
{
  GenFrame_0033e5d8 frame;
  gen_callee_0033bf44(frame.f_30, value2, value3);
  return GT_LOAD_FN(GenVfn_0033e5d8_1, GT_LOAD_P(GenVt_0033e5d8_object, object->f_0)->f_34)(object, frame.f_30);
}
