/* GT PSP EBOOT 0x000f9b9c - adapted operation */
#include "r2_call_ops.h"

float r2_call_000f9b9c_op(u32 *ctx, s32 arg_b)
{
  GenObj_mech_co_000f9b9c_tmp *item;
  u32 count;
  u32 slot;
  u32 slot_b;
  slot_b = 0xbf800000;
  slot = *ctx;
  if (((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18)) == 0x47636966)
  {
    count = r2_fn_a_000f9a60(ctx);
    slot_b = 0xbf800000;
    if (((s32) (((u32) arg_b))) < ((s32) count))
    {
      item = r2_fn_a_000f9a84(ctx, arg_b);
      slot = item->f_4;
      slot_b = (((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18);
    }
  }
  return gt_fpu_from_bits(slot_b);
}
