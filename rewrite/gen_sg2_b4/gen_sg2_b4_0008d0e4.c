/* GT PSP EBOOT 0x0008d0e4 - leaf helper */
#include "gen_sg2_b4.h"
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

void gen_sg2_b4_0008d0e4(GenObj_sg2_b4_arg0_9e903a *value)
{
  gen_callee_1368d2_000d6d00(value->f_8c, 0);
  GT_LOAD_FN(GenVfn_0008d0e4_1, GT_LOAD_P(GenVt_0008d0e4_obj1, ((GenObj_sg2_b4_0008d0e4_obj1 *) GT_LOAD_P(void, value->f_94))->f_0)->f_20)(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x94))));
  return;
}
