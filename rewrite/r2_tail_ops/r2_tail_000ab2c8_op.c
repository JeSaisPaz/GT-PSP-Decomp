/* GT PSP EBOOT 0x000ab2c8 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

void r2_tail_000ab2c8_op(GenObj_t03_arg0_a65bf8 *arg, s32 arg_b, float fvalue3, float fvalue4, float fvalue5, float fvalue6, float fvalue7, float fvalue8)
{
  r2_fn_000a99b8(arg->f_10 + (arg_b * 0x440), fvalue3, fvalue4, fvalue5, fvalue6, fvalue7, fvalue8);
  return;
}
