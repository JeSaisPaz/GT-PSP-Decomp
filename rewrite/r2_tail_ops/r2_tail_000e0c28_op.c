/* GT PSP EBOOT 0x000e0c28 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e0c28_op(GenObj_t17_arg0_09a557 *ctx, u32 arg_b_word, u32 arg_c, u32 arg_d, s32 arg_e, u32 *ctx_f)
{
  u16 arg_b = (u16) arg_b_word;
  u32 slot;
  GenObj_t17_000e0c28_tmp2 *item;
  GenObj_t17_000e0c28_ptr *item_b;
  s8 status;
  GenObj_t17_000e0c28_tmp3 *item_c;
  u32 slot_b;
  u32 slot_c;
  u32 status_b;
  GenObj_t17_000e0c28_ptr2 *item_d;
  GenObj_t17_000e0c28_ptr3 *item_e;
  if (arg_e == (-1))
  {
    return;
  }
  item = ((void *)( GT_LOAD_P(GenObj_t17_000e0c28_tmp3, ctx->f_0)));
  item_e = ((void *)( (&item->f_128)));
  if (item->f_128 != (-1))
  {
    status_b = item->f_134;
    if ((item->f_130 == arg_c) && (status_b == arg_d))
    {
      return;
    }
    status = '\0';
    if ((status_b < arg_d) || ((status_b == arg_d) && (item->f_130 < arg_c)))
    {
      status = '\x01';
    }
    if (item->f_52a != status)
    {
      return;
    }
  }
  item_e->f_0 = arg_b;
  item_c = 0;
  item->f_12a = ((s16)( arg_e));
  item->f_12c = 0;
  item->f_130 = arg_c;
  item->f_134 = arg_d;
  item_b = ((void *)( item_e));
  do
  {
    slot = *ctx_f;
    item_c = (((void *)( item_c))) + 1;
    ctx_f = (((void *)( ctx_f))) + 4;
    item_b->f_10 = slot;
    item_b = (((void *)( item_b))) + 4;
  }
  while (item_c != (((void *)( 0x10))));
  r2_fn_a_003304e0((((void *)( GT_LOAD_P(GenObj_t17_000e0c28_tmp3, ctx->f_0)))) + 0x1c8);
  if (item->f_178 != (-1))
  {
    status_b = item->f_184;
    if ((item->f_180 == arg_c) && (status_b == arg_d))
    {
      item_c = GT_LOAD_P(GenObj_t17_000e0c28_tmp3, ctx->f_0);
      goto label_1;
    }
    item_c = GT_LOAD_P(GenObj_t17_000e0c28_tmp3, ctx->f_0);
    status = '\0';
    if ((arg_d < status_b) || ((arg_d == status_b) && (arg_c < item->f_180)))
    {
      status = '\x01';
    }
    if (item_c->f_52a == status)
      goto label_1;
  }
  item_d = ((void *)( (&item->f_178)));
  do
  {
    slot = item_e->f_4;
    slot_b = item_e->f_8;
    slot_c = item_e->f_c;
    item_d->f_0 = item_e->f_0_u32;
    item_e = (((void *)( item_e))) + 0x10;
    item_d->f_4 = slot;
    item_d->f_8 = slot_b;
    item_d->f_c = slot_c;
    item_d = (((void *)( item_d))) + 16;
  }
  while ((((void *)( item_e))) != (((void *)( (&item->f_178)))));
  GT_LOAD_P(GenObj_t17_000e0c28_tmp3, ctx->f_0)->f_528_u8 = 1;
  GT_LOAD_P(GenObj_t17_000e0c28_tmp3, ctx->f_0)->f_529_u8 = 1;
  item_c = GT_LOAD_P(GenObj_t17_000e0c28_tmp3, ctx->f_0);
  label_1:
  r2_fn_0033057c((((void *)( item_c))) + 0x1c8);

  return;
}
