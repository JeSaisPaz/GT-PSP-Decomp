/* GT PSP EBOOT 0x002aacb0 - leaf helper */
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

GenObj_up60_arg0_8c0040 *fn_str_mdeclmodule_002aacb0(GenObj_up60_arg0_8c0040 *object, u32 value2)
{
  GenFrame_002aacb0 frame;
  s32 state;
  GT_STORE_P(object->f_0 , gen_arru8_00570fdc);
  gen_callee_52ca6c_002aa358(frame.f_30, value2);
  gen_callee_5725f3_002579ec(frame.f_30);
  if (frame.f_30[0] != 0)
  {
    gen_callee_52ca6c_002aa358(&frame.f_38, value2);
    if (frame.f_38 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004af9a4);
    }
    fn_str_mdeclmodule_002aacb0((GenObj_up60_arg0_8c0040 *) &frame.f_34, frame.f_38);
    gen_callee_d318a3_00385054(object, &frame.f_34);
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
    }
    gen_callee_5725f3_002579ec(&frame.f_38);
    gen_callee_f584e4_003ead1c(object, gen_arru8_004af9c8, 2);
  }
  gen_callee_3e939e_002aa224(&frame.f_3c, value2);
  gen_callee_d318a3_00385054(object, &frame.f_3c);
  if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
  }
  return object;
}
