/* GT PSP EBOOT 0x0023d824 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mdomnode_0023d824(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0023d824 frame;
  void *handle;
  (void) value;
  if (0 < value3)
  {
    gen_callee_ec58b1_00268410(frame.f_1c, value4);
    gen_callee_3fccac_0023ce90(&frame.f_20, value2);
    if (frame.f_20 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
    }
    if (frame.f_1c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9c64);
    }
    handle = gen_callee_d74dee_00267f80(frame.f_1c[0]);
    gen_callee_e4e01c_003815e0(frame.f_20 + 0x44, handle);
    gen_callee_5725f3_002579ec(&frame.f_20);
    gen_callee_5725f3_002579ec(frame.f_1c);
  }
  return;
}
