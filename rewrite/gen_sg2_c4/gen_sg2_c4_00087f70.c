/* GT PSP EBOOT 0x00087f70 - leaf helper */
#include "gen_sg2_c4.h"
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

u32 gen_sg2_c4_00087f70(GenObj_sg2_c4_arg0_eda14a *value, s32 value2, s32 value3, s32 value4, s32 value5)
{
  GenFrame_00087f70 frame;
  void *handle;
  GenObj_sg2_c4_00087f70_ptr *entry;
  frame.f_a4 = value3 != 0;
  frame.f_b0[0] = 3;
  frame.f_a8 = value2;
  frame.f_a0 = (u32) gen_callee_f8ed8e_000a1ee0(value4 + 8);
  if (value5 == 0)
  {
    frame.f_98[0] = 0;
  }
  else
  {
    handle = gen_callee_c76300_00092fb8(value5 + 0x20);
    gen_callee_aa5a2e_00378830(frame.f_98, handle, 0x80);
  }
  entry = (GenObj_sg2_c4_00087f70_ptr *) (((u8 *) ((void *) (((u8 *) GT_LOAD_P(void, value->f_34_ptr)) + 0x1560))) + (value2 * 0x1b0));
  if (value->f_34 != 0)
  {
    entry->f_2 = entry->f_4;
    entry->f_0 = entry->f_0 + 1;
  }
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
}
