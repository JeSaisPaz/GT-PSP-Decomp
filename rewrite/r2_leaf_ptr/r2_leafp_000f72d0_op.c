/* GT PSP EBOOT 0x000f72d0 - adapted operation */
#include "r2_leaf_ptr.h"

u32 r2_leafp_000f72d0_op(GenObj_mech_lp_arg0_849a85 *arg, GenObj_mech_lp_arg1_0e669a *arg_b, s32 arg_c)
{
  u32 slot;
  GenObj_mech_lp_000f72d0_fval *item;
  float *ref;
  slot = 0;
  if (arg_c < 3)
  {
    item = ((void *)( ((((void *)( arg))) + (arg_c * 4))));
    ref = ((void *)( ((((void *)( arg_b))) + (arg_c * 4))));
    do
    {
      slot = slot << 2;
      if ((*ref) < item->f_0)
      {
        slot = slot | 1;
      }
      else
        if (item->f_c < (*ref))
      {
        slot = slot | 2;
      }
      arg_c = arg_c + 1;
      ref = ref + 1;
      item = (((void *)( item))) + 4;
    }
    while (arg_c != 3);
  }
  return slot;
}
