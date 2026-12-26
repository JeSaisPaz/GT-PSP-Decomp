/* GT PSP EBOOT 0x000ceb10 - adapted operation */
#include "r2_leaf_ptr.h"

u32 r2_leafp_000ceb10_op(u32 arg, s32 arg_b)
{
  (void) arg;
  return (u8) (*((s32 *)(void *)(((u8 *) r2_arrs32_004d9248) + (arg_b * 0x18))) == 0);
}
