/* GT PSP EBOOT 0x000ceaec - adapted operation */
#include "r2_leaf_ptr.h"

u32 r2_leafp_000ceaec_op(u32 arg, s32 arg_b)
{
  (void) arg;
  return (u8) (*((s32 *)(void *)(((u8 *) r2_arrs32_004d9258) + (arg_b * 0x18))) == 0);
}
