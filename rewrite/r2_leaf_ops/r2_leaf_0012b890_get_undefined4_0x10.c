/* GT PSP EBOOT 0x0012b890 - adapted operation */
#include "r2_leaf_ops.h"

u32 r2_leaf_0012b890_get_undefined4_0x10(GenObj_mech_lo_arg0_c77ae2 *arg, s32 arg_b)
{
  return *((u32 *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_10_ptr)) + (arg_b * 0x10) + 0x10));
}
