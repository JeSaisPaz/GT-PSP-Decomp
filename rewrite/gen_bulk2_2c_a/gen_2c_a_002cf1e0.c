/* GT PSP EBOOT 0x002cf1e0 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cf1e0(GenObj_2c_a_arg0_d7d63d *value)
{
  void *handle;
  s32 state;
  gen_callee_002cd6c0(value);
  gen_callee_002cd098(((void *) value) + 0x1d0);
  value->f_260 = 0x42480000;
  value->f_268 = 0x3f800000;
  value->f_250 = 0x3f800000;
  value->f_254 = 0x3f800000;
  value->f_258 = 0x3f800000;
  value->f_25c = 0x3f800000;
  value->f_264 = 0x3f800000;
  value->f_27a = 1;
  value->f_26c = 0;
  value->f_270 = 0;
  value->f_272 = 0;
  value->f_274 = 0;
  value->f_276 = 0;
  value->f_278 = 0;
  value->f_279 = 0;
  gen_callee_002ccfac(((void *) value) + 0x27c);
  handle = gen_callee_0035e344(0xa0);
  gen_callee_002d2ab8(handle, 0x80, 0x18);
  GT_STORE_P(value->f_29c , handle);
  if ((gen_u8_00573260 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00573260), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573268 , gen_tbl_004d2cf0);
    gen_callee_00360494(gen_arru8_00573260);
  }
  GT_STORE_P(value->f_2a0 , gen_arru8_00573268);
  gen_callee_00439ecc(((void *) value) + 0x2a4);
  gen_callee_003304b0(((void *) value) + 0x40b0);
  value->f_240 = 0x3f800000;
  return;
}
