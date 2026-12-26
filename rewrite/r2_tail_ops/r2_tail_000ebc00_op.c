/* GT PSP EBOOT 0x000ebc00 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ebc00_op(GenObj_t09_arg0_cea156 *arg, s32 arg_b)
{
  u32 mask;
  if (0x1e < arg_b)
  {
    if (*(((s8 *) GT_LOAD_P(void, arg->f_d4_ptr)) + arg_b) != '\0')
    {
      arg->f_e8 = arg->f_e8 | 0x80000000u;
    }
    return;
  }
  mask = 1u << (((u32) arg_b) & 0x1fu);
  if (*(((s8 *) GT_LOAD_P(void, arg->f_d4_ptr)) + arg_b) == '\0')
  {
    arg->f_e8 = arg->f_e8 & (~mask);
    return;
  }
  arg->f_e8 = arg->f_e8 | mask;
  return;
}
