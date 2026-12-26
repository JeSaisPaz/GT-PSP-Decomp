/* GT PSP EBOOT 0x0023f288 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mdomnode_0023f288(s32 value, void *value2, void *value3)
{
  GenFrame_0023f288 frame;
  s32 state;
  u64 result;
  gen_callee_1d9f6d_0023f1f8(&frame.f_4c);
  if (frame.f_4c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
  }
  gen_callee_e4e01c_003815e0(frame.f_4c + 0x44, value3);
  gen_callee_87e217_00384f44(&frame.f_40, value2);
  gen_callee_6b5053_0023cc24(frame.f_3c, &frame.f_4c);
  result = gen_callee_ab7ea2_004181a8(value + 0x2c, &frame.f_40);
  frame.f_48 = (u32) result;
  frame.f_2c = (((u32) frame.f_2c) & 4294967040u) | ((((u32) ((u8) (((u64) result) >> 0x20))) & 255) << 0);
  frame.f_44 = (u8) frame.f_2c;
  frame.f_30 = frame.f_48;
  frame.f_2c = (s32) (((u64) result) >> 0x20);
  gen_callee_3403e7_002579ec(frame.f_3c);
  if (((GT_LOAD_P(u8, frame.f_40) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_40) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_40) + (-0xc), frame.f_50);
  }
  gen_callee_5725f3_002579ec(&frame.f_4c);
  return;
}
