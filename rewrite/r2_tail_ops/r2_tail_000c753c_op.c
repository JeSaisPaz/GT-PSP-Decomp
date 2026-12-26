/* GT PSP EBOOT 0x000c753c - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000c753c_op(GenObj_t14_arg0_dcc0bc *ctx)
{
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  float fvalue;
  u32 status;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue = GenMulF(ctx->f_0, 255.0f);
  status = ((u32)( gt_fpu_trunc_w(fvalue)));
  if (2.1474836e+09f <= fvalue)
  {
    status = gt_fpu_trunc_w(GenSubF(fvalue, 2.1474836e+09f)) | 0x80000000;
  }
  fvalue2 = GenMulF(ctx->f_4, 255.0f);
  slot_b = 0xff;
  if (status < 0x100)
  {
    slot_b = status;
  }
  status = ((u32)( gt_fpu_trunc_w(fvalue2)));
  if (2.1474836e+09f <= fvalue2)
  {
    status = gt_fpu_trunc_w(GenSubF(fvalue2, 2.1474836e+09f)) | 0x80000000;
  }
  fvalue3 = GenMulF(ctx->f_8, 255.0f);
  slot = 0xff00;
  if (status < 0x100)
  {
    slot = status << 8;
  }
  status = ((u32)( gt_fpu_trunc_w(fvalue3)));
  if (2.1474836e+09f <= fvalue3)
  {
    status = gt_fpu_trunc_w(GenSubF(fvalue3, 2.1474836e+09f)) | 0x80000000;
  }
  fvalue4 = GenMulF(ctx->f_c, 255.0f);
  slot_c = 0xff0000;
  if (status < 0x100)
  {
    slot_c = status << 0x10;
  }
  status = ((u32)( gt_fpu_trunc_w(fvalue4)));
  if (2.1474836e+09f <= fvalue4)
  {
    status = gt_fpu_trunc_w(GenSubF(fvalue4, 2.1474836e+09f)) | 0x80000000;
  }
  slot_d = 0xff000000;
  if (status < 0x100)
  {
    slot_d = status << 0x18;
  }
  return ((slot_d | slot_c) | slot) | slot_b;
}
