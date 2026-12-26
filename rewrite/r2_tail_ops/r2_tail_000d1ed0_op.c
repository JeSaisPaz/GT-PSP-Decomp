/* GT PSP EBOOT 0x000d1ed0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d1ed0_op(GenObj_t14_arg0_5c6b12 *ctx, u32 arg_b, u32 arg_c, u32 arg_d, u32 arg_e_word)
{
  u8 arg_e = (u8) arg_e_word;
  s16 outcome;
  GenObj_t14_000d1ed0_tmp *item;
  u32 slot;
  u32 slot_b;
  u64 outcome_b;
  (void) arg_b;
  if (arg_e == '\0')
  {
    item = GT_LOAD_P(GenObj_t14_000d1ed0_tmp, ctx->f_0);
    slot = item->f_28;
    slot_b = item->f_2c;
    if ((((((slot_b << 0x18) | (((slot_b >> 8) & 0xff) << 0x10)) | (((slot_b >> 0x10) & 0xff) << 8)) | (slot_b >> 0x18)) != arg_c) || (((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18)) != arg_d))
    {
      item->f_28 = (((arg_d << 0x18) | (((arg_d >> 8) & 0xff) << 0x10)) | (((arg_d >> 0x10) & 0xff) << 8)) | (arg_d >> 0x18);
      item->f_2c = (((arg_c << 0x18) | (((arg_c >> 8) & 0xff) << 0x10)) | (((arg_c >> 0x10) & 0xff) << 8)) | (arg_c >> 0x18);
      if ((arg_c == 0xffffffff) && (arg_d == 0xffffffff))
      {
        GT_LOAD_P(GenObj_t14_000d1ed0_tmp, ctx->f_0)->f_1a_u16 = 0x800;
      }
      else
      {
        outcome_b = r2_fn_a_000d1e80(ctx);
        item = GT_LOAD_P(GenObj_t14_000d1ed0_tmp, ctx->f_0);
        outcome = r2_fn_0012c67c(((s32)( outcome_b)), ((s32)( ((((u64)( outcome_b))) >> 0x20))));
        item->f_1a = outcome << 8;
      }
    }
  }
  else
  {
    item = GT_LOAD_P(GenObj_t14_000d1ed0_tmp, ctx->f_0);
    item->f_2c = (((arg_c << 0x18) | (((arg_c >> 8) & 0xff) << 0x10)) | (((arg_c >> 0x10) & 0xff) << 8)) | (arg_c >> 0x18);
    item->f_28 = (((arg_d << 0x18) | (((arg_d >> 8) & 0xff) << 0x10)) | (((arg_d >> 0x10) & 0xff) << 8)) | (arg_d >> 0x18);
  }
  return;
}
