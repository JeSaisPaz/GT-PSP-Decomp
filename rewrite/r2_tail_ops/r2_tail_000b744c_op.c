/* GT PSP EBOOT 0x000b744c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b744c_op(GenObj_t05_arg0_e0aa2e *arg, void *arg_b, u32 *ctx_c, u32 arg_d, u32 arg_e)
{
  s32 status;
  r2_fn_000b6e08(arg, arg_b, arg_d, arg_e);
  r2_fn_000b73f8(arg, ctx_c);
  status = r2_fn_00145a08(gt_ptr_from_u32(*ctx_c));
  if (status != 0)
  {
    arg->f_8 = GenMulF(arg->f_8, 0.95f);
  }
  return;
}
