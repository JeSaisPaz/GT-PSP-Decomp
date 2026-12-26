/* GT PSP EBOOT 0x0029f040 - invoke callback list with argument */
#include "r5u_b3.h"

void r5u_b3_0029f040(GT_PTR32(R5uB3Node_0029f040) *list, u32 value)
{
  R5uB3Node_0029f040 *node;
  node = GT_LOAD_P(R5uB3Node_0029f040, *list);
  if (node != 0)
  {
    for (;;)
    {
      GT_LOAD_FN(GtFn_R5uB3Node_0029f040_f_0, node->f_0)(value);
      node = GT_LOAD_P(R5uB3Node_0029f040, node->f_4);
      if (node == 0)
      {
        break;
      }
    }
  }
}
