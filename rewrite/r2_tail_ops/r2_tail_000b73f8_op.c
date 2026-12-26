/* GT PSP EBOOT 0x000b73f8 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b73f8_op(GenObj_t08_arg0_dc4913 *arg, GenObj_t08_arg1_c436b5 *ctx_b)
{
  GenObj_t08_000b73f8_tmp *item;
  float fvalue;
  item = GT_LOAD_P(GenObj_t08_000b73f8_tmp, ctx_b->f_0);
  arg->f_44 = GenDivF(GenAddF(item->f_1404, item->f_1408), item->f_13cc);
  item = GT_LOAD_P(GenObj_t08_000b73f8_tmp, ctx_b->f_0);
  fvalue = 0.0f;
  if (item->f_140f == '\a')
  {
    fvalue = GenDivF(GenMulF(item->f_141c, 0.8f), item->f_13cc);
  }
  arg->f_48 = fvalue;
  return;
}
