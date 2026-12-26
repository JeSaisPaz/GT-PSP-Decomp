/* GT PSP EBOOT 0x000ae60c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000ae60c_op(GenObj_rem_arg0_579db9 *value)
{
  GenFrame_000ae60c frame;
  float result;
  if (value->f_328 != '\0')
  {
    GT_STORE_P(frame.f_30 , (GenCode) r2_code_000b06a8);
    frame.f_2c = 0;
    frame.f_28 = gen_callee_f2d2de_003acc98(GT_LOAD_P(s32, value->f_2e4), GT_LOAD_P(s32, value->f_2ec), &frame.f_30);
    frame.f_20 = frame.f_28;
    result = GT_LOAD_FN(GenVfn_000ae60c_1, GT_LOAD_P(GenVt_000ae60c_obj1, ((GenObj_rem_000ae60c_obj1 *) GT_LOAD_P(void, value->f_8))->f_0)->f_14)(GT_LOAD_P(void, value->f_8), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x8))));
    gen_callee_4fd282_000ae43c(result, value);
    GT_STORE_P(frame.f_40 , (GenCode) r2_code_000b0640);
    frame.f_3c = 0;
    gen_callee_f2d2de_003acc98(GT_LOAD_P(s32, value->f_2e4), GT_LOAD_P(s32, value->f_2ec), &frame.f_40);
  }
  return;
}
