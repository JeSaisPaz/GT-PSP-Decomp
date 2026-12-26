/* GT PSP EBOOT 0x000aafd4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000aafd4_op(GenObj_t14_arg0_fc5cb8 *arg, GenObj_t14_arg1_621fe1 *ctx_b)
{
  GenFrame_000aafd4 frame;
  s32 status;
  frame.f_60 = ctx_b->f_0;
  frame.f_58 = ctx_b->f_8;
  frame.f_5c = GenAddF((float) ctx_b->f_4, 2.0f);
  frame.f_20 = 0xffffffff;
  frame.f_24 = 0;
  status = r2_fn_a_000f6b84(GT_LOAD_P(void, arg->f_4_ptr), frame.f_54, &frame.f_60);
  if (status == 0)
  {
    ctx_b->f_2c = 1;
  }
  else
  {
    ctx_b->f_30 = frame.f_24;
    ctx_b->f_34 = frame.f_20;
    ctx_b->f_c = GenBitsF32(((u32)( frame.f_50)));
    ctx_b->f_10 = GenBitsF32(((u32)( frame.f_40)));
    ctx_b->f_14 = GenBitsF32(((u32)( frame.f_3c)));
    ctx_b->f_18 = GenBitsF32(((u32)( frame.f_38)));
    ctx_b->f_1c = GenBitsF32(((u32)( frame.f_34)));
    ctx_b->f_20 = GenBitsF32(((u32)( frame.f_30)));
    ctx_b->f_24 = GenBitsF32(((u32)( frame.f_2c)));
    ctx_b->f_2d = frame.f_48;
    ctx_b->f_2f = frame.f_44;
    ctx_b->f_2c = 0;
  }
  return status;
}
