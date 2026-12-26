/* GT PSP EBOOT 0x000a2abc - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000a2abc_op(GenObj_tail_arg0_17c556 *ctx, s32 *ctx_b, s32 arg_c)
{
  GenFrame_000a2abc frame;
  GenObj_tail_000a2abc_tmp *item;
  u32 slot;
  s32 slot_b;
  s32 slot_c;
  GenObj_tail_000a2abc_ptr *item_b;
  GenObj_tail_000a2abc_ptr *item_c;
  GenObj_tail_000a2abc_ptr *item_d;
  s64 status;
  s64 status_b;
  if (arg_c == 0x184)
  {
    r2_fn_0013200c(frame.f_1a0);
    item_b = (((void *)( ctx_b))) + 4;
    if ((*ctx_b) == 0x65)
    {
      item_d = ((void *)( frame.f_1a0));
      item_c = ((void *)( frame.f_1a0));
      if ((gt_ptr_misalign(item_b, 4)) == 0)
      {
        do
        {
          item = GT_LOAD_P(GenObj_tail_000a2abc_tmp, item_b->f_4);
          slot_b = item_b->f_8;
          slot_c = item_b->f_c;
          item_d->f_0 = item_b->f_0;
          item_b = (((void *)( item_b))) + 0x10;
          GT_STORE_P(item_d->f_4_ptr1 , item);
          item_d->f_8 = slot_b;
          item_d->f_c = slot_c;
          item_d = (((void *)( item_d))) + 0x10;
        }
        while (item_b != ((((void *)( ctx_b))) + 388));
        item = GT_LOAD_P(GenObj_tail_000a2abc_tmp, ctx->f_0);
      }
      else
      {
        do
        {
          item = GT_LOAD_P(GenObj_tail_000a2abc_tmp, item_b->f_4);
          slot_b = item_b->f_8;
          slot_c = item_b->f_c;
          item_c->f_0 = item_b->f_0;
          item_b = (((void *)( item_b))) + 0x10;
          GT_STORE_P(item_c->f_4_ptr1 , item);
          item_c->f_8 = slot_b;
          item_c->f_c = slot_c;
          item_c = (((void *)( item_c))) + 0x10;
        }
        while (item_b != ((((void *)( ctx_b))) + 388));
        item = GT_LOAD_P(GenObj_tail_000a2abc_tmp, ctx->f_0);
      }
      slot = item->f_4;
      if (((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18)) == 0x65)
      {
        status = r2_fn_a_0012e558(frame.f_1a0);
        status_b = r2_fn_0012e558((((void *)( ((((void *)( GT_LOAD_P(GenObj_tail_000a2abc_tmp, ctx->f_0)))) + (GT_LOAD_P(GenObj_tail_000a2abc_tmp, ctx->f_0)->f_8 * 0x180))))) + 0x38);
        if (status == status_b)
        {
          r2_fn_0012e448(frame.f_1a0);
          return 1;
        }
      }
    }
    r2_fn_0012e448(frame.f_1a0);
  }
  return 0;
}
