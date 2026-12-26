/* GT PSP EBOOT 0x00114c84 - adapted operation */
#include "r2_leaf_ptr.h"

void *r2_leafp_00114c84_op(float fvalue, u32 arg_b, GenObj_mech_lp_arg2_fc0134 *arg_c)
{
  s32 index;
  GenObj_mech_lp_00114c84_tmp2 *item;
  float fvalue2;
  (void) arg_b;
  if (0 < arg_c->f_20)
  {
    index = 0;
    fvalue2 = GenBitsF32(((u32)( (s32) gt_fpu_bits(GT_LOAD_P(GenObj_mech_lp_00114c84_tmp2, arg_c->f_24)->f_4))));
    item = GT_LOAD_P(GenObj_mech_lp_00114c84_tmp2, arg_c->f_24);
    while (1)
    {
      index = index + 1;
      if ((fvalue2 <= fvalue) && (fvalue < item->f_8))
      {
        return item;
      }
      if (arg_c->f_20 <= index)
        break;
      fvalue2 = item->f_80;
      item = (((void *)( item))) + 0x7c;
    }

  }
  return 0;
}
