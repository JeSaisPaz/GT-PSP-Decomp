/* GT PSP EBOOT 0x000d3f54 - adapted operation */
#include "r2_leaf_ops.h"

u32 r2_leaf_000d3f54_get_int_0xc0(GenObj_mech_lo_arg0_602a0e *arg, s32 arg_b)
{
  u32 slot;
  GenObj_mech_lo_000d3f54_tmp2 *item;
  item = (GenObj_mech_lo_000d3f54_tmp2 *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_c0_ptr)) + (arg_b * 0x2f8));
  slot = 1;
  if ((item->f_c == 0) || (item->f_10 == '\0'))
  {
    slot = 0;
  }
  return slot;
}
