/* GT PSP EBOOT 0x00078c50 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00078c50(GenObj_front_06_arg0_5f5451 *value)
{
  GenFrame_00078c50 frame;
  gen_callee_a03b97_00398c58(frame.f_30, value->f_4);
  gen_callee_78e5dc_00314a58(frame.f_24, frame.f_30);
  gen_callee_c4ceee_00314a98(frame.f_30);
  gen_callee_c15057_00314a98(frame.f_24);
  return frame.f_24[0];
}
