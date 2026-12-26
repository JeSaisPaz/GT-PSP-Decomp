/* GT PSP EBOOT 0x0022e618 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022e618(GenObj_save_22_arg0_dd48c4 *value, u32 value2, u32 value3)
{
  GenFrame_0022e618 frame;
  gen_callee_6b5053_0023cc24(frame.f_20, ((void *) GT_LOAD_P(void, value->f_40c)) + (-4));
  gen_callee_285470_0022e2a8(value, value2, value3);
  return gen_callee_3403e7_002579ec(frame.f_20);
}
