/* GT PSP EBOOT 0x00113c2c - adapted operation */
#include "r2_leaf_ptr.h"

s32 r2_leafp_00113c2c_op(u32 arg, GenObj_mech_lp_arg1_98d1b0 *ctx_b, s32 arg_c, s32 arg_d)
{
  GenObj_mech_lp_00113c2c_ptr *item;
  s32 index;
  (void) arg;
  if ((((s32)( ctx_b->f_4))) < 1)
  {
    index = ctx_b->f_8;
  }
  else
  {
    item = GT_LOAD_P(GenObj_mech_lp_00113c2c_ptr, ctx_b->f_0);
    index = 0;
    do
    {
      if ((item->f_0 == arg_c) && (item->f_4 == arg_d))
      {
        return index;
      }
      index = index + 1;
      item = (((void *)( item))) + 8;
    }
    while ((((u32)( index))) != ctx_b->f_4);
    index = ctx_b->f_8;
  }
  return index;
}
