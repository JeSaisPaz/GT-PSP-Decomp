/* GT PSP EBOOT 0x0023f0a8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023f0a8(s32 value, u32 value2, s32 *object3)
{
  GenFrame_0023f0a8 frame;
  s32 state;
  u64 result;
  (void) value2;
  if ((*object3) == 0)
  {
    gen_callee_217448_004185e0(value + 0x2c, gt_ptr_from_u32(value2));
  }
  else
  {
    gen_callee_d3702f_00384f44(&frame.f_44, gt_ptr_from_u32(value2));
    gen_callee_6b5053_0023cc24(frame.f_40, object3);
    result = gen_callee_ab7ea2_004181a8(value + 0x2c, &frame.f_44);
    frame.f_4c = (u32) result;
    frame.f_2c = (((u32) frame.f_2c) & 4294967040u) | ((((u32) ((u8) (((u64) result) >> 0x20))) & 255) << 0);
    frame.f_48 = (u8) frame.f_2c;
    frame.f_30 = frame.f_4c;
    frame.f_2c = (s32) (((u64) result) >> 0x20);
    gen_callee_3403e7_002579ec(frame.f_40);
    if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), frame.f_50);
    }
  }
  return;
}
