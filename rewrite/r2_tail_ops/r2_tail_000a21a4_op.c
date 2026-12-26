/* GT PSP EBOOT 0x000a21a4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a21a4_op(GenObj_tail_arg0_c89c16 *ctx)
{
  void *ref;
  GenObj_tail_000a21a4_tmp2 *item;
  GenObj_tail_000a21a4_tmp3 *item_b;
  item_b = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  if (((u8) item_b->f_4cc) == '\0')
  {
    ref = r2_fn_0035e344(0x1cb0);
    r2_fn_00332018(ref, 0, 0x1cb0);
    GT_STORE_P(item_b->f_4c8_ptr1 , ref);
    item_b = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
    item = GT_LOAD_P(GenObj_tail_000a21a4_tmp2, item_b->f_4c8);
    r2_fn_0012a51c((((void *)( ((((void *)( item_b))) + (item_b->f_8 * 0x180))))) + 0x38, item);
    r2_fn_00140100((((void *)( item))) + 0x690, item, ctx->f_0 + 0xc, 0xffffffff);
    r2_fn_0014d304(item, (((void *)( item))) + 0x1c30, (((void *)( item))) + 0x1b30, (((void *)( GT_LOAD_P(void, ctx->f_0_ptr)))) + 0xc);
    ref = gt_ptr_from_u32(gt_fpu_bits(r2_fn_00144d04((((void *)( item))) + 0x690, (((void *)( item))) + 0x1b30)));
    GT_STORE_P(item->f_1cac_ptr1 , ref);
  }
  return;
}
