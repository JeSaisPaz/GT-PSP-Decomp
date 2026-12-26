/* GT PSP EBOOT 0x0012dafc - adapted operation */
#include "r2_leaf_ops.h"

s32 r2_leaf_0012dafc_get_short_0x4(GenObj_mech_lo_arg0_fc5cb8 *arg, s32 arg_b)
{
  s32 slot;
  slot = 0;
  if (arg_b < 0x10)
  {
    slot = (s32) (*((s16 *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_4_ptr)) + (arg_b * 2) + 0x38)));
  }
  return slot;
}
