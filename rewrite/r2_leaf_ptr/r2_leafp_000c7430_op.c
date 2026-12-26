/* GT PSP EBOOT 0x000c7430 - adapted operation */
#include "r2_leaf_ptr.h"

u32 r2_leafp_000c7430_op(u32 arg, s32 arg_b)
{
  (void) arg;
  return (u8) (r2_arrs32_004d920c[arg_b] != 0);
}
