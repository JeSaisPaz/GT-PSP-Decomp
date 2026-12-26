/* GT PSP EBOOT 0x000c147c - adapted operation */
#include "r2_leaf_ops.h"

u32 r2_leaf_000c147c_get_int_0x10(GenObj_mech_lo_arg0_c77ae2 *arg, s32 arg_b)
{
  return *(GT_LOAD_P(u32, ((GT_PTR32(u32) *) GT_LOAD_P(void, arg->f_10_ptr))[arg_b]));
}
