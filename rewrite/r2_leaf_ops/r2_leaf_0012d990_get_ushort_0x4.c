/* GT PSP EBOOT 0x0012d990 - adapted operation */
#include "r2_leaf_ops.h"

s32 r2_leaf_0012d990_get_ushort_0x4(GenObj_mech_lo_arg0_fc5cb8 *arg, s32 arg_b)
{
  s32 slot;
  slot = 0;
  if (arg_b < 0x10)
  {
    slot = ((u32) (*((u16 *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_4_ptr)) + (arg_b * 2) + 0x16)))) * 100;
  }
  return slot;
}
