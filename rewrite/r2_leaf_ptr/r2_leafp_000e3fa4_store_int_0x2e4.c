/* GT PSP EBOOT 0x000e3fa4 - adapted operation */
#include "r2_leaf_ptr.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wunused-variable"

void r2_leafp_000e3fa4_store_int_0x2e4(GenObj_mech_lp_arg0_3f5669 *arg, u32 *ctx_b, GenObj_mech_lp_arg2_c70445 *arg_c)
{
  s32 slot;
  s32 index;
  GenObj_mech_lp_GenObjNest_000e3fa4_1 *cursor;
  cursor = GT_LOAD_P(GenObj_mech_lp_GenObjNest_000e3fa4_1, arg->f_2e4);
  index = 0;
  if (cursor == 0)
  {
    return;
  }
  while (1)
  {
    *(((u32 *)( ((u8 *) cursor + (index * 4) + 0x20)))) = *ctx_b;
    index = index + 1;
    ctx_b = ctx_b + 1;
    if (index == 3)
      break;
    cursor = GT_LOAD_P(GenObj_mech_lp_GenObjNest_000e3fa4_1, arg->f_2e4);
  }

  GT_LOAD_P(GenObj_mech_lp_GenObjNest_000e3fa4_1, arg->f_2e4)->f_2c_u32 = gt_fpu_bits(arg_c->f_4);
  return;
}
