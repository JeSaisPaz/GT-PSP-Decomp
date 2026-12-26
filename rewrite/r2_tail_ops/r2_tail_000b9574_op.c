/* GT PSP EBOOT 0x000b9574 - adapted operation */
#include "r2_tail_ops.h"

float r2_tail_000b9574_op(GenObj_t12_arg0_24376b *ctx)
{
  GenFrame_000b9574 frame;
  u32 outcome;
  GenObj_t12_000b9574_tmp2 *item;
  u32 outcome_b;
  u32 outcome_c;
  float fvalue;
  float fvalue2;
  u32 kind;
  float fvalue3;
  fvalue = GenBitsF32(((u32)( 0)));
  item = GT_LOAD_P(GenObj_t12_000b9574_tmp2, ctx->f_24);
  fvalue3 = item->f_1c;
  if (item->f_13 != '\0')
  {
    if (GT_LOAD_P(GenObj_t12_GenObjNest_000b9574_1, ctx->f_8)->f_6c4 <= fvalue3)
    {
      return 0;
    }
    outcome_c = ctx->f_18;
    r2_fn_000c10b8(frame.f_40, ctx->f_1c, item->f_10);
    outcome = r2_fn_000b7db8(ctx);
    outcome_b = ctx->f_14;
    fvalue2 = GT_LOAD_P(GenObj_t12_GenObjNest_000b9574_1, ctx->f_8)->f_6c4;
    item = r2_fn_000ada0c(ctx->f_0);
    kind = (item == ((void *) 2)) ? 1 : (item == ((void *) 3)) ? 2 : 0;
    fvalue = r2_fn_000b9288(fvalue2, fvalue3, outcome, (((void *)( ctx))) + 4, outcome_c, outcome_b, kind);
    fvalue = r2_fn_000b923c(fvalue, outcome);
  }
  return fvalue;
}
