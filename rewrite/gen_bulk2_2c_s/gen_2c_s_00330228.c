/* GT PSP EBOOT 0x00330228 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_00330228(void)
{
  GenFrame_00330228 frame;
  gen_callee3_00330da8(frame.f_20);
  gen_callee2_00330d40(frame.f_20);
  gen_data_004dcda0 = -gen_data_00565270;
  gen_callee_00330d80(frame.f_20);
  gen_callee_00330da0(frame.f_20);
  return;
}
