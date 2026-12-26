/* GT PSP EBOOT 0x000b6424 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b6424_op(GenObj_t15_arg0_27f637 *ctx, GenObj_t15_arg1_a510b8 *ctx_b, u32 arg_c)
{
  u16 slot;
  u32 slot_b;
  u32 slot_c;
  void *ref;
  GenObj_t15_000b6424_ptr *item;
  if (arg_c == 2)
  {
    slot = ctx_b->f_0;
    item = GT_LOAD_P(GenObj_t15_000b6424_ptr, ctx->f_0);
    item->f_1 = ((s8)( ((((u16)( slot))) >> 8)));
    item->f_0 = ((s8)( slot));
    goto label_1;
  }
  if (arg_c < 3)
  {
    if (arg_c == 1)
    {
      GT_LOAD_P(GenObj_t15_000b6424_ptr, ctx->f_0)->f_0 = ctx_b->f_0;
      goto label_1;
    }
    ref = GT_LOAD_P(GenObj_t15_000b6424_ptr, ctx->f_0);
  }
  else
  {
    if (arg_c == 4)
    {
      slot_b = *(u32 *) (void *) ctx_b;
      item = GT_LOAD_P(GenObj_t15_000b6424_ptr, ctx->f_0);
      item->f_3 = ((s8)( ((((u32)( slot_b))) >> 0x18)));
      item->f_1 = ((s8)( ((((u32)( slot_b))) >> 8)));
      item->f_2 = ((s8)( ((((u32)( slot_b))) >> 0x10)));
      item->f_0 = ((s8)( slot_b));
      goto label_1;
    }
    if (arg_c == 8)
    {
      slot_b = *(u32 *) (void *) ctx_b;
      slot_c = ctx_b->f_4;
      item = GT_LOAD_P(GenObj_t15_000b6424_ptr, ctx->f_0);
      item->f_7 = ((s8)( ((((u32)( slot_c))) >> 0x18)));
      item->f_1 = ((s8)( ((((u32)( slot_b))) >> 8)));
      item->f_2 = ((s8)( ((((u32)( slot_b))) >> 0x10)));
      item->f_3 = ((s8)( ((((u32)( slot_b))) >> 0x18)));
      item->f_5 = ((s8)( ((((u32)( slot_c))) >> 8)));
      item->f_6 = ((s8)( ((((u32)( slot_c))) >> 0x10)));
      item->f_0 = ((s8)( slot_b));
      item->f_4 = ((s8)( slot_c));
      goto label_1;
    }
    ref = GT_LOAD_P(GenObj_t15_000b6424_ptr, ctx->f_0);
  }
  r2_fn_b_00375a88(ref, ctx_b, arg_c);
  label_1:
  GT_STORE_P(ctx->f_0_ptr1 , (((void *)( GT_LOAD_P(GenObj_t15_000b6424_ptr, ctx->f_0)))) + arg_c);

  return;
}
