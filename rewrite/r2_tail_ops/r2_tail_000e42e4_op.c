/* GT PSP EBOOT 0x000e42e4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000e42e4_op(GenObj_t09_arg0_2ac0bb *arg, s32 arg_b)
{
  s32 *ref;
  s32 index;
  s32 index_b;
  if (arg_b != (-1))
  {
    return *(((s32 *)( ((((void *)( ((((void *)( arg))) + (arg_b * 4))))) + 0x2a4))));
  }
  index_b = 0;
  index = 0;
  do
  {
    ref = ((void *)( (&arg->f_2a4)));
    index = index + 1;
    arg = (((void *)( arg))) + 4;
    index_b = index_b + (*ref);
  }
  while (index != 3);
  return index_b;
}
