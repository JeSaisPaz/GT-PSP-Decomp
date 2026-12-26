/* GT PSP EBOOT 0x00230dbc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00230dbc(float value_float, float value2_float, float value3_float, GenObj_save_23_arg3_02dccc *value4, s32 value5)
{
  GenFrame_00230dbc frame;
  void *handle;
  void *handle2;
  if (GT_LOAD_P(void, value4->f_20_ptr1) != 0)
  {
    gen_callee_76e41c_002b7ef8(GT_LOAD_P(void, value4->f_20_ptr1), 0);
    value4->f_20 = 0;
  }
  if (((value5 != 0) && ((handle = gen_callee_73295f_002b8430(value5, &frame.f_30, frame.f_2c), handle != 0))) && ((handle2 = gen_callee_3c6876_fixeed914_002b7e00(frame.f_30, frame.f_2c[0]), handle2 != 0)))
  {
    gen_callee_892a16_002b7fac(handle2, value_float);
    gen_callee_6440a9_002b7f54(handle2, value2_float, 1.0f);
    gen_callee_030d8e_002b7f80(handle2, value3_float);
    gen_callee_2bf82c_002b81a8(handle2);
    GT_STORE_P(value4->f_20_ptr2 , (void *) handle2);
  }
  return;
}
