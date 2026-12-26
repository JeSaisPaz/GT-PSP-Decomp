/* GT PSP EBOOT 0x00077c90 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00077c90(GenObj_front_06_arg0_2913ea *value, u32 value2)
{
  gen_callee_0f771e_00077b3c(GT_LOAD_P(s32, value->f_4));
  return gen_callee_3f0208_00077768(GT_LOAD_P(s32, value->f_4), value2);
}
