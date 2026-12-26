/* GT PSP EBOOT 0x000e1454 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_tail_000e1454_op(GenObj_t18_arg0_624d60 *ctx, GenObj_t18_arg1_0b0324 *ctx_b, u32 arg_c_word)
{
  u8 arg_c = (u8) arg_c_word;
  u8 slot;
  u8 slot_b;
  u8 slot_c;
  u8 slot_d;
  u8 slot_e;
  u8 slot_f;
  u8 status;
  u16 slot_g;
  u16 slot_h;
  u16 slot_i;
  u32 word10;
  s32 state_v;
  s32 v34;
  GenObj_t18_000e1454_tmp2 *item;
  u32 word11;
  GenObj_t18_000e1454_tmp4 *item_b;
  u32 word12;
  u32 word13;
  u32 word14;
  GenObj_t18_000e1454_ptr2 *item_c;
  u32 word15;
  GenObj_t18_000e1454_ptr2 *item_d;
  u32 word16;
  GenObj_t18_000e1454_ptr3 *item_e;
  if (ctx_b == 0)
  {
    return;
  }
  item_b = GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0);
  state_v = item_b->f_548_s32;
  if ((state_v == (-1)) || (state_v != item_b->f_54c))
  {
    if (state_v == (-1))
    {
      word10 = ctx_b->f_14;
      goto label_1;
    }
    if (item_b->f_54c == (-1))
    {
      word10 = ctx_b->f_14;
      goto label_1;
    }
    r2_fn_003304e0(item_b->f_114 + 4);
    item = GT_LOAD_P(void, GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0)->f_114_ptr);
    item_e = (((void *)( item))) + 0x160;
    if (((u8) item->f_280) == '\0')
    {
      item_e = (((void *)( item))) + 0x40;
    }
    item = GT_LOAD_P(GenObj_t18_000e1454_tmp2, item_e->f_40);
    item_b = GT_LOAD_P(GenObj_t18_000e1454_tmp4, item_e->f_44);
    word10 = item_e->f_3c;
    ctx_b->f_38 = item_e->f_38;
    ctx_b->f_3c = word10;
    if ((item != 0) || (item_b != 0))
    {
      GT_STORE_P(ctx_b->f_40_ptr1 , item);
      GT_STORE_P(ctx_b->f_44_ptr1 , item_b);
    }
    word10 = item_e->f_48;
    word11 = item_e->f_4c;
    word12 = item_e->f_20;
    word13 = item_e->f_24;
    slot = item_e->f_1a;
    slot_g = item_e->f_c;
    slot_b = item_e->f_e;
    slot_h = item_e->f_a;
    slot_i = item_e->f_10;
    slot_c = item_e->f_0;
    word16 = item_e->f_14;
    slot_d = item_e->f_18;
    slot_e = item_e->f_19;
    slot_f = item_e->f_1b;
    word15 = item_e->f_2c;
    word14 = item_e->f_28;
    status = item_e->f_13;
    ctx_b->f_1 = item_e->f_1;
    ctx_b->f_1a = slot;
    ctx_b->f_c = slot_g;
    ctx_b->f_e = slot_b;
    ctx_b->f_a = slot_h;
    ctx_b->f_10 = slot_i;
    ctx_b->f_0 = slot_c;
    ctx_b->f_48 = word10;
    ctx_b->f_4c = word11;
    ctx_b->f_14 = word16;
    ctx_b->f_18 = slot_d;
    ctx_b->f_19 = slot_e;
    ctx_b->f_1b = slot_f;
    ctx_b->f_20 = word12;
    ctx_b->f_24 = word13;
    ctx_b->f_28 = word14;
    ctx_b->f_2c = word15;
    if (status != '\0')
    {
      ctx_b->f_13 = 1;
    }
    v34 = item_e->f_34_s32;
    if ((0 < v34) || ((v34 == 0) && (item_e->f_30 != 0)))
    {
      ctx_b->f_30 = item_e->f_30;
      GT_STORE_P(ctx_b->f_34_ptr1 , GT_LOAD_P(GenObj_t18_000e1454_tmp2, item_e->f_34));
    }
    item_d = (((void *)( item_e))) + 0x5c;
    item_c = (((void *)( ctx_b))) + 0x5c;
    if ((gt_ptr_misalign(item_d, 4) | gt_ptr_misalign(item_c, 4)) == 0)
    {
      do
      {
        word10 = item_d->f_4;
        word11 = item_d->f_8;
        word12 = item_d->f_c;
        item_c->f_0 = item_d->f_0;
        item_d = (((void *)( item_d))) + 0x10;
        item_c->f_4 = word10;
        item_c->f_8 = word11;
        item_c->f_c = word12;
        item_c = (((void *)( item_c))) + 16;
      }
      while (item_d != ((((void *)( item_e))) + 0x11c));
    }
    else
    {
      do
      {
        word10 = item_d->f_0;
        word11 = item_d->f_4;
        word12 = item_d->f_8;
        word13 = item_d->f_c;
        item_d = (((void *)( item_d))) + 16;
        item_c->f_0 = word10;
        item_c->f_4 = word11;
        item_c->f_8 = word12;
        item_c->f_c = word13;
        item_c = (((void *)( item_c))) + 16;
      }
      while (item_d != ((((void *)( item_e))) + 0x11c));
    }
    word10 = item_e->f_50;
    word11 = item_e->f_58;
    ctx_b->f_54 = item_e->f_54;
    ctx_b->f_50 = word10;
    ctx_b->f_58 = word11;
    r2_fn_a_0033057c(GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0)->f_114 + 4);
    item = ((void *)( GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0)));
    if (item->f_510 == 0xffffffff)
    {
      item->f_514 = 0;
      item_b = GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0);
    }
    else
    {
      item->f_514 = item->f_510 == (((u32)( (((u8)( ctx_b->f_1b))))));
      item_b = GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0);
    }
  }
  else
  {
    ctx_b->f_0 = (s8) state_v;
    ctx_b->f_10 = ctx_b->f_2;
    ctx_b->f_1 = arg_c;
    r2_fn_a_000eb2c4(gt_ptr_from_u32(GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0)->f_114), ctx_b);
    GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0)->f_514_u8 = 1;
    item_b = GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0);
  }
  word10 = ctx_b->f_14;
  label_1:
  item_b->f_51c = word10;

  GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0)->f_526_u8 = GT_LOAD_P(GenObj_t18_000e1454_tmp4, ctx->f_0)->f_11c != 0;
  return;
}
