/* GT PSP EBOOT 0x0021fabc - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021fabc(GenObj_save_21_arg0_4d654e *value)
{
  s8 state;
  void *handle;
  if (value->f_58 == 0)
  {
    return;
  }
  gen_callee_82330e_0021f838(value);
  gen_callee_a9918f_002bcb5c();
  if (value->f_1d == '\0')
  {
    state = value->f_41;
  }
  else
  {
    handle = gen_callee_76c730_002b7550(GT_LOAD_P(void, value->f_58_ptr));
    GT_STORE_P(value->f_5c_ptr1 , handle);
    gen_callee_df2c76_002b761c(handle, value->f_14);
    gen_callee_bd7f9b_002b77b8(GT_LOAD_P(s32, value->f_5c), 0, 3);
    gen_callee_8b2bc6_002b764c(GT_LOAD_P(s32, value->f_5c));
    state = value->f_41;
  }
  if (state != '\0')
  {
    handle = gen_callee_76c730_002b7550(GT_LOAD_P(void, value->f_58_ptr));
    GT_STORE_P(value->f_60_ptr1 , handle);
    gen_callee_df2c76_002b761c(handle, value->f_38);
    gen_callee_bd7f9b_002b77b8(GT_LOAD_P(s32, value->f_60), 0, 3);
    gen_callee_8b2bc6_002b764c(GT_LOAD_P(s32, value->f_60));
  }
  gen_callee_2965fb_0021f8a8(value);
  return;
}
