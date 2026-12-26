/* GT PSP EBOOT 0x00078aa0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00078aa0(GenObj_front_06_arg0_2111a3 *value, u32 value2)
{
  GenFrame_00078aa0 frame;
  frame.f_20[0] = value2;
  gen_callee_8f194d_00397708(((void *) GT_LOAD_P(void, value->f_4)) + 0x5c, frame.f_20);
  return;
}
