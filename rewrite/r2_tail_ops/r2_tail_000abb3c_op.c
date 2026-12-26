/* GT PSP EBOOT 0x000abb3c - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000abb3c_op(GenObj_t10_arg0_78b684 *arg)
{
  GenObj_t10_000abb3c_tmp *item;
  void *ref;
  ref = (((void *)( arg))) + 0xc;
  item = ((void *)( GT_LOAD_P(void, arg->f_14_ptr)));
  if (item != ref)
  {
    do
    {
      if (GT_LOAD_P(GenObj_t10_GenObjNest_000abb3c_1, item->f_18) == 0)
      {
        ref = item;
        break;
      }
      if (GT_LOAD_P(GenObj_t10_GenObjNest_000abb3c_1, item->f_18)->f_4 == 0)
      {
        ref = item;
        break;
      }
      item = r2_fn_0035b100(item);
    }
    while (item != ref);
  }
  return ref;
}
