/* GT PSP EBOOT 0x002aa4e4 - leaf helper */
#include "r5_up60.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void fn_str_mdeclmodule_002aa4e4(u32 value, GenObj_up60_arg1_1a8390 *value2)
{
  GenFrame_002aa4e4 frame;
  void *handle;
  s32 offset;
  gen_callee_52ca6c_002aa358(&frame.f_24, value);
  gen_callee_5725f3_002579ec(&frame.f_24);
  if (frame.f_24 != 0)
  {
    gen_callee_52ca6c_002aa358(&frame.f_28, value);
    if (frame.f_28 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004af9a4);
    }
    fn_str_mdeclmodule_002aa4e4(frame.f_28, value2);
    gen_callee_5725f3_002579ec(&frame.f_28);
  }
  frame.f_30 = value;
  gen_callee_10fa6f_002aa20c(frame.f_2c, &frame.f_30);
  handle = (void *) GT_LOAD_P(void, value2->f_4_ptr);
  if (handle == GT_LOAD_P(void, value2->f_8))
  {
    gen_callee_cb79b7_0043148c(value2, handle, frame.f_2c);
  }
  else
  {
    offset = 0;
    if (handle != 0)
    {
      gen_callee_843bcc_002aa214(handle, frame.f_2c);
      offset = value2->f_4;
    }
    value2->f_4 = offset + 4;
  }
  gen_callee_3403e7_002579ec(frame.f_2c);
  return;
}
