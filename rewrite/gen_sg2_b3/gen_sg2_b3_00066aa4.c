/* GT PSP EBOOT 0x00066aa4 - leaf helper */
#include "gen_sg2_b3.h"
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

void gen_sg2_b3_00066aa4(GenObj_sg2_b3_arg0_9d3597 *value, GenObj_sg2_b3_arg1_382102 *object2)
{
  u32 state;
  u32 result;
  s32 offset;
  s32 state2;
  if ((object2 != 0) && ((state = GT_LOAD_FN(GenVfn_00066aa4_1, GT_LOAD_P(GenVt_00066aa4_object2, object2->f_0)->f_10)(object2, object2), state < 8)))
  {
    result = GT_LOAD_FN(GenVfn_00066aa4_1, GT_LOAD_P(GenVt_00066aa4_object2, object2->f_0)->f_10)(object2, 0);
    gen_callee_d97943_00066a0c(value, result);
    offset = GT_LOAD_FN(GenVfn_00066aa4_1, GT_LOAD_P(GenVt_00066aa4_object2, object2->f_0)->f_10)(object2, 0);
    GT_STORE_P(*((GT_PTR32(s32) *) ((u8 *) (((u8 *) (((void *) value) + (offset * 4))) + 0x24))), (void *) object2);
    gen_callee_de4448_0007a1c8(object2, value);
    offset = 0;
    do
    {
      state2 = offset + 1;
      GT_LOAD_FN(GenVfn_00066aa4_2, GT_LOAD_P(GenVt_00066aa4_object2, object2->f_0)->f_14)(object2, offset, value->f_10);
      value = ((void *) value) + 4;
      offset = state2;
    }
    while (state2 != 3);
  }
  return;
}
