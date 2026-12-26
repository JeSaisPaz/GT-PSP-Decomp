/* GT PSP EBOOT 0x000c7414 - adapted operation */
#include "r2_leaf_ptr.h"

void r2_leafp_000c7414_op(u32 arg, s32 arg_b, u32 arg_c)
{
  (void) arg;
  r2_arru32_004d920c[arg_b] = arg_c & 0xff;
  return;
}
