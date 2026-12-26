/* GT PSP EBOOT 0x000f9a84 - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_000f9a84_op(u32 *ctx, s32 arg_b)
{
  GenObj_mech_co_000f9a84_tmp *item;
  u32 count;
  u32 slot;
  slot = *ctx;
  if ((((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18)) == 0x47636966) && ((count = r2_fn_a_000f9a60(ctx), ((s32) (((u32) arg_b))) < ((s32) count))))
  {
    /* shortcut: Gcif stores a big-endian 32-bit pointer; upgrade to native table when Gcif loader is ported to 64-bit */
    union { GT_PTR32(u32) p; u32 u; } tbl;
    item = r2_fn_000f99ac(ctx);
    slot = item->f_4;
    GT_STORE_P(tbl.p , (u32 *) 0);
    tbl.u = ((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18));
    slot = GT_LOAD_P(u32, tbl.p)[arg_b];
    slot = (((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18);
  }
  else
  {
    slot = 0;
  }
  return slot;
}
