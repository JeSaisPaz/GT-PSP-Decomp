/* GT PSP EBOOT 0x003300d0 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_003300d0(void)
{
  GenFrame_003300d0 frame;
  if (0 < ((s32) gen_data_00565274))
  {
    frame.f_20[0] = gen_data_00565274;
    gen_callee_00476820(gen_str_004b14fc, 0x2415822, frame.f_20, 4, 0, 0);
    gen_callee_004769c0(gen_data_00565274);
    gen_data_00565274 = 0;
  }
  return;
}
