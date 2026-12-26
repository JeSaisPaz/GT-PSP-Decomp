/* GT PSP EBOOT 0x000a1f60 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000a1f60_op(GenObj_tail_arg0_28b7ff *ctx, GenObj_tail_arg1_28b7ff *ctx_b)
{
  s32 status;
  GenObj_tail_000a1f60_tmp2 *item;
  GenObj_tail_000a1f60_tmp2 *item_b;
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  u32 slot_e;
  u32 slot_f;
  u32 slot_g;
  status = r2_fn_000a1f00(ctx, ctx_b);
  if (status != 0)
  {
    item = GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx_b->f_0);
    item_b = GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx->f_0);
    slot = item->f_c;
    slot_b = item->f_10;
    slot_c = item->f_14;
    slot_d = item->f_18;
    slot_e = item->f_1c;
    slot_f = item->f_20;
    slot_g = item->f_24;
    item_b->f_28 = item->f_28;
    item_b->f_c = slot;
    item_b->f_10 = slot_b;
    item_b->f_14 = slot_c;
    item_b->f_18 = slot_d;
    item_b->f_1c = slot_e;
    item_b->f_20 = slot_f;
    item_b->f_24 = slot_g;
    GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx->f_0)->f_2c_u8 = GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx_b->f_0)->f_2c_u8;
    GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx->f_0)->f_2d_u8 = GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx_b->f_0)->f_2d_u8;
    GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx->f_0)->f_2e_u8 = GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx_b->f_0)->f_2e_u8;
    GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx->f_0)->f_30 = GT_LOAD_P(GenObj_tail_000a1f60_tmp2, ctx_b->f_0)->f_30;
  }
  return (u8) (status != 0);
}
