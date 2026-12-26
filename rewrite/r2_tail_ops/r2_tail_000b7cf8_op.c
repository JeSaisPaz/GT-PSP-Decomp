/* GT PSP EBOOT 0x000b7cf8 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wunused-variable"

float r2_tail_000b7cf8_op(u32 arg, GenObj_tailfin_arg1_855b81 *arg_b, u32 *ctx_c)
{
  GenObj_tailfin_000b7cf8_tmp *ref;
  float fvalue;
  s32 status;
  GenObj_tailfin_000b7cf8_tmp *item;
  (void) arg;
  status = r2_fn_000b7c40(arg_b);
  fvalue = GenBitsF32(((u32)( 0)));
  if (status != 0)
  {
    if (ctx_c != 0)
    {
      item = r2_fn_000b7c70(arg_b, 1);
      *ctx_c = item->f_14;
    }
    fvalue = GT_LOAD_P(GenObj_tailfin_GenObjNest_000b7cf8_1, arg_b->f_24)->f_1c_u32;
  }
  return fvalue;
}
