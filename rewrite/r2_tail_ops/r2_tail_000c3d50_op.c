/* GT PSP EBOOT 0x000c3d50 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c3d50_op(float fvalue, GenObj_t17_arg1_4af5a0 *arg_b, u32 arg_c)
{
  GenFrame_000c3d50 frame;
  u8 index;
  s32 index_b;
  GenObj_t17_000c3d50_ptr *item;
  void *ref;
  s32 index_c;
  s32 index_d;
  s32 status;
  u8 index_e;
  u32 status_b;
  r2_fn_002ee6f0(arg_c);
  fvalue = GenMulF(fvalue, 255.0f);
  status_b = ((u32)( gt_fpu_trunc_w(fvalue)));
  if (2.1474836e+09f <= fvalue)
  {
    status_b = gt_fpu_trunc_w(GenSubF(fvalue, 2.1474836e+09f)) | 0x80000000;
  }
  if (status_b < 0x100)
  {
    frame.f_4c = (status_b << 0x18) | 0xffffff;
    frame.f_50 = (status_b << 0x18) | 0xff5e20;
  }
  else
  {
    frame.f_50 = 0xffff5e20;
    frame.f_4c = 0xffffffff;
  }
  status = arg_b->f_acc;
  GT_STORE_P(frame.f_48 , r2_fn_a_003510e0(status << 4));
  r2_fn_00352a00(0);
  if (0 < status)
  {
    index_d = 0;
    index_e = 0;
    index_c = 0;
    index_b = arg_b->f_ac4;
    item = GT_LOAD_P(GenObj_t17_000c3d50_ptr, frame.f_48);
    ref = (((void *)( arg_b))) + 0x254;
    while (1)
    {
      status_b = frame.f_50;
      if (!(((u8)( (index_e & 1)))))
      {
        status_b = frame.f_4c;
      }
      index = GenSrem(index_d, index_b + 2) != (index_b + 1);
      if (!index)
      {
        status_b = 0xffffff;
      }
      r2_fn_000c3920(ref, &frame.f_60);
      r2_fn_003567f0(&frame.f_60, &frame.f_60);
      item->f_0 = status_b;
      item->f_4 = frame.f_60;
      index_b = GenSrem(index_c, 4);
      index_c = index_c + 1;
      item->f_8 = frame.f_5c;
      item->f_c = frame.f_58;
      item = (((void *)( item))) + 0x10;
      if (index_b == 3)
      {
        index_e = index_e + index;
        index_d = index_d + 1;
      }
      if (status == index_c)
        break;
      index_b = arg_b->f_ac4;
      ref = (((void *)( ref))) + 0xc;
    }

  }
  r2_fn_003529a0();
  r2_fn_00352510();
  r2_fn_b_003515f8(GT_LOAD_P(GenObj_t17_000c3d50_ptr, frame.f_48));
  r2_fn_003516a0(0, 0, 0x103, 0, 3, 0);
  r2_fn_00351588(4, status);
  r2_fn_00352940();
  return;
}
