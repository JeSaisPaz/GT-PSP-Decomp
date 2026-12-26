/* GT PSP EBOOT 0x001059fc - adapted operation */
#include "r2_leaf_ptr.h"

u32 r2_leafp_001059fc_op(GenObj_mech_lp_arg0_c77ae2 *arg, u32 arg_b)
{
  u16 *cursor;
  u16 slot;
  cursor = ((void *)( GT_LOAD_P(void, arg->f_10_ptr)));
  slot = 0;
  if ((cursor != 0) && (arg_b < (*cursor)))
  {
    slot = cursor[arg_b + 1];
  }
  return (u16) (slot);
}
