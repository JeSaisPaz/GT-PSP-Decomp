/* GT PSP EBOOT 0x000a257c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a257c_op(GenObj_tail_arg0_4e5683 *ctx)
{
  void *ref;
  GenObj_tail_000a257c_tmp2 *item;
  item = GT_LOAD_P(GenObj_tail_000a257c_tmp2, ctx->f_0);
  ref = r2_fn_0035e344(0x318);
  r2_fn_0012afb4(ref);
  GT_STORE_P(item->f_4c4_ptr1 , ref);
  item = GT_LOAD_P(GenObj_tail_000a257c_tmp2, ctx->f_0);
  r2_fn_0012b0a8(GT_LOAD_P(u32, item->f_4c4), (((void *)( ((((void *)( item))) + (item->f_8 * 0x180))))) + 0x38);
  return;
}
