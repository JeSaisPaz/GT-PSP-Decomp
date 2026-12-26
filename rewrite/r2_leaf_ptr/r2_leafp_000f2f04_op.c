/* GT PSP EBOOT 0x000f2f04 - adapted operation */
#include "r2_leaf_ptr.h"

void r2_leafp_000f2f04_op(float fvalue, GenObj_mech_lp_arg1_37dc66 *arg_b, GenObj_mech_lp_arg2_b293d0 *ctx_c, u32 arg_d_word)
{
  u8 arg_d = (u8) arg_d_word;
  s32 index;
  GenObj_mech_lp_000f2f04_ptr *item;
  u16 slot;
  fvalue = GenMulF(fvalue, 4096.0f);
  if (arg_b->f_fd_u8 < 6)
  {
    index = (((u32)( arg_b->f_fd_u8))) + (((u32)( arg_b->f_fc)));
    slot = ((u16)( gt_fpu_trunc_w(fvalue)));
    item = (void *)(((u8 *) arg_b) + 0x74 + ((index + (((s32)(((u64)((s64) index)) / 6)) * (-6))) * 0x14));
    item->f_0 = ctx_c->f_0;
    item->f_4 = ctx_c->f_4;
    item->f_8 = ctx_c->f_8;
    item->f_c = ctx_c->f_c;
    if (2.1474836e+09f <= fvalue)
    {
      slot = ((u16)( gt_fpu_trunc_w(GenSubF(fvalue, 2.1474836e+09f))));
    }
    item->f_12 = arg_d & 0xff;
    item->f_10 = slot;
    arg_b->f_fd = arg_b->f_fd + '\x01';
  }
  return;
}
