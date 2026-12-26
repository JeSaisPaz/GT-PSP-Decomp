/* GT PSP EBOOT 0x00078af0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00078af0(GenObj_front_06_arg0_2111a3 *value, u32 value2)
{
  GenFrame_00078af0 frame;
  frame.f_20[0] = value2;
  gen_callee_c43618_00397770(((void *) GT_LOAD_P(void, value->f_4)) + 0x4c, frame.f_20);
  return;
}
