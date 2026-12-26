/* GT PSP EBOOT 0x000c5c08 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c5c08_op(GenObj_tailfin_arg0_8d8667 *arg, u32 arg_b)
{
  GenFrame_000c5c08 frame;
  u8 slot;
  GenObj_tailfin_000c5c08_ptr *item;
  s32 index;
  u32 slot_b;
  void *ref;
  u32 *ref_b;
  void *ref_c;
  u32 slot_c;
  s32 index_b;
  u32 status;
  u32 slot_d;
  float fvalue;
  u32 seg_idx;
  u32 next_idx;
  u32 loop_i;
  r2_fn_002ee6f0(arg_b);
  r2_fn_00352a00(0);
  if (0 < arg->f_28)
  {
    frame.f_4c = 0;
    slot_d = 0x3f800000;
    frame.f_48 = 0;
    do
    {
      frame.f_50 = 0;
      index_b = 0;
      do
      {
        seg_idx = 0;
        do
        {
          next_idx = seg_idx + 1;
          ref_c = (void *) (((u8 *) arg) + (next_idx * 0x18) + index_b + frame.f_48 + 0xab0);
          ref = (void *) (((u8 *) arg) + (seg_idx * 0x18) + index_b + frame.f_48 + 0xab0);
          fvalue = 0.0f;
          if (next_idx != 1)
          {
            fvalue = 204.0f;
          }
          item = r2_fn_a_003510e0(0x60);
          status = ((u32)( gt_fpu_trunc_w(fvalue)));
          if (2.1474836e+09f <= fvalue)
          {
            status = gt_fpu_trunc_w(GenSubF(fvalue, 2.1474836e+09f)) | 0x80000000;
          }
          slot_c = 0xffffffff;
          if (status < 0x100)
          {
            slot_c = (status << 0x18) | 0xffffff;
          }
          index = 2;
          do
          {
            slot = index != (-1);
            index = index - 1;
          }
          while (slot);
          r2_fn_000c58f0((((void *)(((u8 *)(ref)) + (0xc)))), &frame.f_90);
          r2_fn_000c58f0(ref, &frame.f_80);
          r2_fn_000c58f0(ref_c, &frame.f_70);
          r2_fn_000c58f0((((void *)(((u8 *)(ref_c)) + (0xc)))), &frame.f_60);
          loop_i = 0;
          ref_b = &frame.f_90;
          do
          {
            loop_i = loop_i + 1;
            r2_fn_003567f0(ref_b, ref_b);
            ref_b = (u32 *) (void *) (((u8 *) ref_b) + 0x10);
          }
          while (loop_i != 4);
          fvalue = 0.0f;
          item->f_0 = 0;
          item->f_4 = 0;
          item->f_8 = slot_c;
          item->f_c = frame.f_90;
          item->f_10 = frame.f_8c;
          item->f_18 = slot_d;
          item->f_14 = frame.f_88;
          item->f_1c = 0;
          item->f_20 = slot_c;
          item->f_24 = frame.f_80;
          item->f_28 = frame.f_7c;
          item->f_2c = frame.f_78;
          if (next_idx != 0x14)
          {
            fvalue = 204.0f;
          }
          status = ((u32)( gt_fpu_trunc_w(fvalue)));
          if (2.1474836e+09f <= fvalue)
          {
            status = gt_fpu_trunc_w(GenSubF(fvalue, 2.1474836e+09f)) | 0x80000000;
          }
          slot_b = 0xff000000;
          if (status < 0x100)
          {
            slot_b = status << 0x18;
          }
          item->f_38 = slot_b | slot_c;
          item->f_30 = 0;
          item->f_34 = slot_d;
          item->f_3c = frame.f_60;
          item->f_40 = frame.f_5c;
          item->f_50 = slot_b | slot_c;
          item->f_44 = frame.f_58;
          item->f_48 = slot_d;
          item->f_4c = slot_d;
          item->f_54 = frame.f_70;
          item->f_58 = frame.f_6c;
          item->f_5c = frame.f_68;
          r2_fn_003529a0();
          r2_fn_00352510();
          r2_fn_b_003515f8(item);
          r2_fn_003516a0(0, 0, 0x103, 0, 3, 0x103);
          r2_fn_00351588(4, 4);
          r2_fn_00352940();
          seg_idx = next_idx;
        }
        while (next_idx != 0x14);
        index_b = index_b + 0x1f8;
        frame.f_50 = frame.f_50 + 1;
      }
      while (frame.f_50 != 2);
      frame.f_4c = frame.f_4c + 1;
      frame.f_48 = frame.f_48 + 0x3f0;
    }
    while (frame.f_4c < arg->f_28);
  }
  return;
}
