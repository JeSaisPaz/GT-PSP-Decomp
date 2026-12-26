/* GT PSP EBOOT 0x00105a38 - adapted operation */
#include "r2_leaf_ptr.h"

u16 *r2_leafp_00105a38_op(GenObj_mech_lp_arg0_c77ae2 *arg)
{
  u16 *item;
  u16 *ref;
  item = ((u16 *)( GT_LOAD_P(void, arg->f_10_ptr)));
  ref = 0;
  if (item != 0)
  {
    ref = item + (((u32)( item[0]))) + 1;
  }
  return ref;
}
