/* GT PSP EBOOT 0x00330060 - leaf helper */
#include "gen_bulk2_2c_s.h"

void fn_str_memorystick_00330060(void)
{
  GenFrame_00330060 frame;
  if (((s32) gen_data_00565274) < 1)
  {
    gen_data_00565274 = gen_callee_0032acac(gen_str_004b14f0, gt_u32_from_ptr((const void *)gen_func_00330270), 0);
    frame.f_20[0] = gen_data_00565274;
    gen_callee_00476820(gen_str_004b14fc, 0x2415821, frame.f_20, 4, 0, 0);
  }
  return;
}
