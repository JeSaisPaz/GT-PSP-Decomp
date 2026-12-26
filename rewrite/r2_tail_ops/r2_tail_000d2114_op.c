/* GT PSP EBOOT 0x000d2114 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d2114_op(GenObj_t10_arg0_b8157c *ctx, GenObj_t10_arg1_b8157c *ctx_b)
{
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  u32 slot_e;
  GenObj_t10_000d2114_tmp7 *item;
  GenObj_t10_000d2114_tmp7 *item_b;
  item_b = GT_LOAD_P(GenObj_t10_000d2114_tmp7, ctx_b->f_0);
  item = GT_LOAD_P(GenObj_t10_000d2114_tmp7, ctx->f_0);
  slot_c = item_b->f_28;
  slot_d = item_b->f_2c;
  slot = item->f_28;
  slot_e = item->f_2c;
  if (((((((slot_d << 0x18) | (((slot_d >> 8) & 0xff) << 0x10)) | (((slot_d >> 0x10) & 0xff) << 8)) | (slot_d >> 0x18)) != ((((slot_e << 0x18) | (((slot_e >> 8) & 0xff) << 0x10)) | (((slot_e >> 0x10) & 0xff) << 8)) | (slot_e >> 0x18))) || (((((slot_c << 0x18) | (((slot_c >> 8) & 0xff) << 0x10)) | (((slot_c >> 0x10) & 0xff) << 8)) | (slot_c >> 0x18)) != ((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18)))) || ((slot_b = 1, item->f_4c != item_b->f_4c)))
  {
    slot_b = 0;
  }
  return slot_b;
}
