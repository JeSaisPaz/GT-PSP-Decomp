/* GT PSP EBOOT 0x0023d258 - leaf helper */
#include "gen_sg2_b6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void *gen_sg2_b6_0023d258(void *value, GenObj_sg2_b6_arg1_e6c0eb *value2, s32 value3)
{
  if ((value3 < 0) || (((value2->f_18 - value2->f_14) >> 2) <= value3))
  {
    gen_callee_b8a9c6_0023cc14(value, gen_arrs32_004f2ed8);
  }
  else
  {
    gen_callee_ee3147_0023cc24(value, (void *) (((u8 *) GT_LOAD_P(void, value2->f_14_ptr)) + (value3 * 4)));
  }
  return value;
}
