/* GT PSP EBOOT 0x000c0d5c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c0d5c_op(GenObj_t07_arg0_3cfadc *arg, GenObj_t07_arg1_12d848 *ctx_b)
{
  float fvalue;
  if (ctx_b != 0)
  {
    fvalue = GenBitsF32(((u32)( 0)));
    if (arg->f_10 != 0)
    {
      fvalue = r2_fn_a_000f7028(GT_LOAD_P(void, arg->f_10_ptr));
    }
    GT_STORE_P(ctx_b->f_10_ptr2 , (((void *)( arg))) + 4);
    ctx_b->f_0 = fvalue;
    GT_STORE_P(ctx_b->f_c_ptr2 , (((void *)( arg))) + 8);
    GT_STORE_P(ctx_b->f_8_ptr1 , arg);
  }
  return;
}
