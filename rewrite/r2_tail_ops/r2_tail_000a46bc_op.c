/* GT PSP EBOOT 0x000a46bc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a46bc_op(GenObj_t02_arg0_1743a1 *arg, GenObj_t02_arg1_dcc0bc *ctx_b)
{
  GenFrame_000a46bc frame;
  r2_fn_0034bc34(arg->f_10, &frame.f_20, GT_LOAD_P(void, arg->f_4_ptr), GT_LOAD_P(void, arg->f_8_ptr));
  ctx_b->f_4 = GenBitsF32(((u32)( frame.f_1c)));
  ctx_b->f_0 = GenBitsF32(((u32)( frame.f_20)));
  ctx_b->f_c = GenBitsF32(((u32)( frame.f_14)));
  ctx_b->f_8 = GenBitsF32(((u32)( frame.f_18)));
  return;
}
