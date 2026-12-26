/* GT PSP EBOOT 0x0010238c - adapted operation */
#include "r2_leaf_holder.h"

void r2_leafh_0010238c_op(R2HolderFloat *holder, float arg)
{
  GT_LOAD_P(R2HolderTarget, holder->object)->value_154 = arg;
  return;
}
