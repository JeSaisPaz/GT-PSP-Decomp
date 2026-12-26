/* GT PSP EBOOT 0x002bebd8 - global audio hook shutdown sequence */
#include "r5u_b3.h"

void r5u_b3_002bebd8(void)
{
  if ((GT_LOAD_P(R5uB3Cb_004fbca8, r5u_ptr_004fbca8) != 0) && (GT_LOAD_FN(GtFn_R5uB3Cb_004fbca8_f_0, GT_LOAD_P(R5uB3Cb_004fbca8, r5u_ptr_004fbca8)->f_0) != 0))
  {
    GT_LOAD_FN(GtFn_R5uB3Cb_004fbca8_f_0, GT_LOAD_P(R5uB3Cb_004fbca8, r5u_ptr_004fbca8)->f_0)(GT_LOAD_P(R5uB3Cb_004fbca8, r5u_ptr_004fbca8)->f_4);
  }
  if (r5u_data_004fbca4 != 0)
  {
    r5u_callee_002bebac(r5u_data_004fbca4);
    return;
  }
  if (GT_LOAD_P(R5uB3Obj_004fbca0, r5u_ptr_004fbca0) != 0)
  {
    GT_LOAD_FN(GtFn_R5uB3Vt_004fbca0_f_58, GT_LOAD_P(R5uB3Vt_004fbca0, GT_LOAD_P(R5uB3Obj_004fbca0, r5u_ptr_004fbca0)->f_0)->f_58)(GT_LOAD_P(R5uB3Obj_004fbca0, r5u_ptr_004fbca0));
  }
}
