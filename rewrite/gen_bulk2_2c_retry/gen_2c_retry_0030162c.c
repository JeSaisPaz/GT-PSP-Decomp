/* GT PSP EBOOT 0x0030162c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_0030162c(GenObj_2c_retry_arg0_c70445 *value, u32 value2, void *value3)
{
  GenFrame_0030162c frame;
  volatile u8 gt_stack_pad[40];
  (void) gt_stack_pad[0];
  GenObj_2c_retry_0030162c_ptr *entry;
  u64 result;
  if ((0.5f <= value->f_4) || (value->f_4 <= (-0.5f)))
  {
    frame.f_50 = 0x3f800000;
    frame.f_4c = 0;
    frame.f_48 = 0;
    frame.f_60 = gen_callee_b64d1a_003aa264(&frame.f_50, value);
    frame.f_30 = frame.f_60;
    entry = gen_callee_3f98e4_00446cc0(&frame.f_60);
    gen_callee_2e3e08_003aa2b0(&frame.f_44, GT_LOAD_P(void, entry->f_0), GT_LOAD_P(void, entry->f_4));
    gen_callee_e93341_003b7ef8(value2, &frame.f_44);
  }
  else
  {
    frame.f_40 = 0x3f800000;
    frame.f_44 = 0;
    frame.f_3c = 0;
    frame.f_58 = gen_callee_b64d1a_003aa264(&frame.f_44, value);
    frame.f_30 = frame.f_58;
    entry = gen_callee_3f98e4_00446cc0(&frame.f_58);
    gen_callee_2e3e08_003aa2b0(&frame.f_50, GT_LOAD_P(void, entry->f_0), GT_LOAD_P(void, entry->f_4));
    gen_callee_e93341_003b7ef8(value2, &frame.f_50);
  }
  result = gen_callee_b99c26_003aa264(value, value2);
  frame.f_30 = result;
  gen_callee_bf663c_003aa2b0(value3, (s32) result, (s32) (((u64) result) >> 0x20));
  return;
}
