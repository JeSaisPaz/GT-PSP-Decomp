/* GT PSP EBOOT 0x000d88c0 - adapted operation */
#include "r2_leaf_ops.h"

u32 r2_leaf_000d88c0_get_int_0xc0(GenObj_mech_lo_arg0_f80f23 *arg, s32 arg_b)
{
  GenObj_mech_lo_000d88c0_tmp *item;
  u32 slot;
  item = (GenObj_mech_lo_000d88c0_tmp *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_c0_ptr)) + (arg_b * 0x2f8));
  slot = 1;
  if (item->f_1c != 0)
  {
    if (item->f_2e4 == 0)
    {
      slot = 0;
    }
    else
      if (arg->f_5bc == '\0')
    {
      slot = 0;
    }
  }
  return slot;
}
