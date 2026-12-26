/* GT PSP EBOOT 0x002b9144 - invoke callback node list with stored argument */
#include "r5u_b4.h"

void r5u_b4_002b9144(R5uB4Node_002b9144 *node)
{
  while (node != 0)
  {
    GT_LOAD_FN(GtFn_R5uB4Node_002b9144_f_0, node->f_0)(node->f_4);
    node = GT_LOAD_P(R5uB4Node_002b9144, node->f_8);
  }
}
