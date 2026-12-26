/* GT PSP EBOOT 0x000a5524 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a5524_op(GenObj_t02_arg0_75694b *arg, float *ctx_b)
{
  float fvalue;
  if (arg->f_c != 0)
  {
    fvalue = r2_fn_00136d80(arg->f_c, (((void *)( ctx_b))) + 4, (((void *)( ctx_b))) + 8, (((void *)( ctx_b))) + 12, (((void *)( ctx_b))) + 16, (((void *)( ctx_b))) + 20);
    *ctx_b = fvalue;
  }
  return;
}
