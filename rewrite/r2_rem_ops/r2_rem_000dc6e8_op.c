/* GT PSP EBOOT 0x000dc6e8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r2_rem_000dc6e8_op(GenObj_rem_arg0_9fba6a *value)
{
  GenFrame_000dc6e8 frame;
  void *handle;
  GenObj_rem_000dc6e8_tmp2 *entry;
  GenObj_rem_000dc6e8_ptr *entry2;
  s32 offset;
  s32 i;
  s32 count;
  s32 result;
  s32 eidx;
  s32 r3;
  GenObj_rem_000dc6e8_tmp4 *entry3;
  GenObj_rem_000dc6e8_tmp5 *entry4;
  GenObj_rem_000dc6e8_tmp6 *entry5;
  handle = gen_callee_ca6c5c_000d6a84(value);
  if (((handle != 0) && ((GT_LOAD_P(GenObj_rem_000dc6e8_tmp5, value->f_130)->f_40 == 0) && (GT_LOAD_P(GenObj_rem_000dc6e8_tmp5, value->f_130)->f_44 == 0))) &&
      ((s32) gen_callee_2b338b_000d6a8c(value) <=
       ((s32) ((char *) GT_LOAD_P(GenObj_rem_000dc6e8_tmp5, value->f_660) - (char *) GT_LOAD_P(void, value->f_65c)) >> 4)))
  {
    if ((value->f_640 == 0) || ((handle = gt_ptr_from_u32((u32) gen_callee_10a27c_000e1218(*((u32 *) (((u8 *) value) + 0x640)))), handle != 0)))
    {
      offset = 0;
      i = 0;
      while (1)
      {
        count = gen_callee_7e51ce_d9b6c_000d5f80(value);
        if (count <= i)
          break;
        entry5 = (GenObj_rem_000dc6e8_tmp6 *) (void *) gen_callee_28c455_000e46d0(
            value->f_c0 + offset, &frame.f_40, frame.f_3c);
        offset = offset + 0x2f8;
        if (entry5 != 0)
        {
          gen_callee_c89bc1_000d8180(GT_LOAD_P(GenObj_rem_000dc6e8_tmp5, value->f_130), i, frame.f_40, (s32) frame.f_3c[0]);
        }
        i = i + 1;
      }
    }
    offset = 0;
    for (i = 0; i < gen_callee_7e51ce_d9b6c_000d5f80(value); i = i + 1)
    {
      entry5 = (GenObj_rem_000dc6e8_tmp6 *) (void *) ((char *) GT_LOAD_P(void, value->f_c0_ptr) + offset);
      entry4 = (GenObj_rem_000dc6e8_tmp5 *) (void *) ((char *) GT_LOAD_P(GenObj_rem_000dc6e8_tmp5, value->f_130) + i);
      result = (s32) entry4->f_58;
      eidx = (s32) entry4->f_54;
      if (((entry5->f_4 == 1) && ((entry = gen_callee_b97a3f_000e45e8(entry5), entry != 0))) &&
          ((entry = gen_callee_ef0bc2_000e4778(entry5, result, eidx), entry != 0)))
      {
        entry = (GenObj_rem_000dc6e8_tmp2 *) (void *) gen_callee_bf658d_000f4d58(value->f_14c, i);
        gen_callee_6da3d8_000f4a84(value->f_14c, i, (u8) result);
        entry2 = (GenObj_rem_000dc6e8_ptr *) (void *) gen_callee_bf658d_000f4d58(value->f_14c, i);
        entry3 = (GenObj_rem_000dc6e8_tmp4 *) (void *) ((char *) GT_LOAD_P(void, value->f_c0_ptr) + eidx * 0x2f8);
        GT_LOAD_FN(GenVfn_000dc6e8_1, GT_LOAD_P(GenVt_000dc6e8_obj1, ((GenObj_rem_000dc6e8_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_60)(GT_LOAD_P(void, value->f_148), i,
            entry3->f_1c == 1, entry2, eidx, entry3->f_2c);
        if (entry2 == 0)
        {
          entry2 = GT_LOAD_P(GenObj_rem_000dc6e8_ptr, value->f_134);
        }
        else
        {
          r3 = (s32) gen_callee_5669ab_000e45c4(entry5);
          if (((u32) (r3 - 4)) < 2)
          {
            GT_LOAD_FN(GenVfn_000dc6e8_2, GT_LOAD_P(GenVt_000dc6e8_ptr, entry2->f_0)->f_10)(entry2, 1);
            GT_LOAD_FN(GenVfn_000dc6e8_2, GT_LOAD_P(GenVt_000dc6e8_ptr, entry2->f_0)->f_1c)(entry2, 1);
            entry2->f_c = 1;
          }
          else
          {
            GT_LOAD_FN(GenVfn_000dc6e8_2, GT_LOAD_P(GenVt_000dc6e8_ptr, entry2->f_0)->f_10)(entry2, entry->f_9);
            GT_LOAD_FN(GenVfn_000dc6e8_2, GT_LOAD_P(GenVt_000dc6e8_ptr, entry2->f_0)->f_1c)(entry2, 0);
            entry2->f_c = 1;
          }
          entry2->f_b = 0;
          entry2 = GT_LOAD_P(GenObj_rem_000dc6e8_ptr, value->f_134);
        }
        if (entry2 != 0)
        {
          GT_LOAD_FN(GenVfn_000dc6e8_3, GT_LOAD_P(GenVt_000dc6e8_ptr, entry2->f_0)->f_18)(entry2, i, result, eidx);
        }
      }
      offset = offset + 0x2f8;
    }
  }
  return;
}
