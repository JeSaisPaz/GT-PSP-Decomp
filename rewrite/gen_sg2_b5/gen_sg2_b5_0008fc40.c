/* GT PSP EBOOT 0x0008fc40 - leaf helper */
#include "gen_sg2_b5.h"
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

void *gen_sg2_b5_0008fc40(GenObj_sg2_b5_arg0_0d3a5c *object, GenObj_sg2_b5_arg1_91d2fa *object2)
{
  u32 state;
  u32 state2;
  GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0008fc40_1, object->f_0)->f_4 = GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0008fc40_2, object2->f_0)->f_4;
  state = GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0008fc40_1, object->f_0)->f_0;
  state2 = GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0008fc40_2, object2->f_0)->f_4;
  if (state < state2)
  {
    state2 = state;
  }
  return gen_callee_3ee9a5_fixf2c1ff_00375a88(((u32 *) GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0008fc40_1, object->f_0))[2], GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0008fc40_2, object2->f_0)->f_8, state2 << 5);
}
