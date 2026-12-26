/* GT PSP EBOOT 0x00122440 - adapted operation */
#include "r2_leaf_ops.h"

void r2_leaf_00122440_op(R2ClearBlock *block, float value12, float value13)
{
  block->value_4 = value12;
  block->value_10 = value13;
  block->value_c = 0.0f;
  block->value_8 = value13;
  return;
}
