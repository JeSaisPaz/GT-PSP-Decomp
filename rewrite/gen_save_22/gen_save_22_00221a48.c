/* GT PSP EBOOT 0x00221a48 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_00221a48(u8 *object)
{
  GenFrame_00221a48 frame;
  s32 state;
  state = gen_callee_6c211c_00345688(gen_data_00565524);
  gen_callee_be5e01_00281b1c(frame.f_20, state == 1);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
