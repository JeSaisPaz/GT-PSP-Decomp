/* GT PSP EBOOT 0x000edac4 - adapted operation */
#include "r2_leaf_ops.h"

void r2_leaf_000edac4_op(R2FloatState *status, float arg)
{
  float previous_9bc;
  float previous_9c0;
  previous_9bc = status->value_9bc;
  previous_9c0 = status->value_9c0;
  status->value_9bc = arg;
  status->value_9c0 = 0.0f;
  status->value_9b8 = GenAddF(status->value_9b8, GenSubF(previous_9bc, previous_9c0));
  return;
}
