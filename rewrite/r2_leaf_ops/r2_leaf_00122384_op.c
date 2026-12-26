/* GT PSP EBOOT 0x00122384 - adapted operation */
#include "r2_leaf_ops.h"

void r2_leaf_00122384_op(R2ClearBlock *block, float arg)
{
  block->value_c = 0.0f;
  block->value_10 = arg;
  block->value_4 = arg;
  block->value_8 = arg;
  return;
}
