/* GT PSP EBOOT 0x001023a8 - adapted operation */
#include "r2_leaf_ops.h"

u32 r2_leaf_001023a8_get_int_0x30(GenObj_mech_lo_arg0_5ea8dd *arg, s32 arg_b, s32 arg_c)
{
  GenObj_mech_lo_001023a8_tmp *item;
  item = (GenObj_mech_lo_001023a8_tmp *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_30_ptr)) + (arg_c * 0x30));
  if (arg_b == 2)
  {
    if ((item->f_2e & 4) != 0)
    {
      return 0;
    }
  }
  else
    if ((arg_b == 1) && ((item->f_2e & 8) != 0))
  {
    return 0;
  }
  return 1;
}
