/* GT PSP EBOOT 0x002df110 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002df110(GenObj_2c_d_arg0_f60a38 *value)
{
  GenFrame_002df110 frame;
  frame.f_20[0] = 0;
  gen_callee_002d6cc8((s32) value->f_1c, frame.f_20, 1);
  return (u8) (frame.f_20[0]);
}
