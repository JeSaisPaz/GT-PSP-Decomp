/* GT PSP EBOOT 0x003618fc - leaf helper */
#include "gen_bulk2_33_h.h"

void gen_33_h_003618fc(GenObj_33_h_arg0_472d84 *value)
{
  GenFrame_003618fc frame;
  value->f_4 = 6;
  GT_STORE_P(value->f_c , gt_ptr_from_u32(0x1002));
  value->f_8 = 0;
  gen_callee_0035a0ec(frame.f_20);
  gen_callee_003591e0(((void *) value) + 0x6c, frame.f_20);
  gen_callee_0035934c(frame.f_20);
  return;
}
