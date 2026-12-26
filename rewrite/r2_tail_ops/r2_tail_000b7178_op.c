/* GT PSP EBOOT 0x000b7178 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wcast-align"

void r2_tail_000b7178_op(GenObj_tailfin_arg0_ffbdc4 *arg, GenObj_tailfin_arg1_683bba *arg_b, GenObj_tailfin_arg2_c13b66 *arg_c, GenObj_tailfin_arg3_75694b *arg_d, GenObj_tailfin_arg4_0b142c *arg_e, s32 arg_f)
{
  u8 index;
  u8 status;
  s32 index_b;
  u32 index_c;
  u32 index_d;
  s32 status_b;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  index_d = ((u8 *) arg_b)[arg_f + 4];
  index_c = ((u32)( (*(((u8 *)( ((((void *)( arg_b))) + arg_f)))))));
  if (index_d == 0)
  {
    index_d = 100;
  }
  if (index_c == 0)
  {
    index_c = 100;
  }
  index_b = arg_d->f_c;
  if (arg_e->f_f == '\0')
  {
    index_c = index_c + (GenSrem(index_b, 3) * (-7));
  }
  status_b = 0;
  if (arg_e->f_e == '\0')
  {
    index_d = index_d + (GenSrem(index_b, 2) * (-4));
    status_b = ((((index_b * 7) / 5) * 5) + (index_b * (-7))) * 2;
  }
  fvalue2 = 0.01f;
  arg->f_14 = GenMulF(GenMulF((float) ((((u32)( arg_c->f_3))) * 5), 0.01f), GenMulF((float) ((GenSrem(index_b + 1, 3) * 3) + 0x61), 0.01f));
  index = arg_b->f_9;
  arg->f_97 = index;
  if (index != '\0')
  {
    fvalue3 = GenDivF((float) (((u8)( (index - 1)))), 100.0f);
    fvalue = (float) r2_fn_001428c0(fvalue3, (((void *)( arg_e))) + 0x228);
    index_c = ((u32)( gt_fpu_trunc_w(GenMulF(gt_fpu_cvt_s_w(((s32)( index_c))), fvalue))));
    fvalue = (float) r2_fn_001428c0(fvalue3, (((void *)( arg_e))) + 0x234);
    index_d = ((u32)( gt_fpu_trunc_w(GenMulF(gt_fpu_cvt_s_w(((s32)( index_d))), fvalue))));
  }
  if (index_c != 100)
  {
    arg->f_4 = GenMulF(gt_fpu_cvt_s_w(((s32)( index_c))), fvalue2);
  }
  if (index_d != 100)
  {
    arg->f_c = GenMulF(gt_fpu_cvt_s_w(((s32)( index_d))), fvalue2);
  }
  fvalue4 = GenMulF(gt_fpu_cvt_s_w(((s32)( (arg_c->f_2 - 100)))), 0.2777778f);
  arg->f_10 = fvalue4;
  if (status_b != 0)
  {
    arg->f_10 = GenAddF(fvalue4, GenMulF(gt_fpu_cvt_s_w(status_b), 0.2777778f));
  }
  status = arg_b->f_8;
  if (5 < status)
  {
    status = 0;
  }
  arg->f_96 = status;
  arg->f_98 = arg_b->f_a;
  arg->f_99 = arg_b->f_b;
  return;
}
