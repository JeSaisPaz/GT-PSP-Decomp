/* GT PSP EBOOT 0x000bc738 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000bc738_op(GenObj_rem_arg0_de021d *object, GenObj_rem_arg1_7848cd *object2)
{
  GenFrame_000bc738 frame;
  u8 word;
  s8 state;
  GenObj_rem_000bc738_tmp *entry;
  u32 *handle;
  GenObj_rem_000bc738_ptr2 *entry2;
  float fvalue;
  s32 offset;
  u8 offset2;
  GenObj_rem_000bc738_ptr3 *entry3;
  s32 offset3;
  GenObj_rem_000bc738_tmp5 *entry4;
  u32 result;
  u8 word2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  u32 mode_val;
  entry4 = GT_LOAD_P(GenObj_rem_000bc738_tmp5, object->f_24);
  if ((GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)->f_3 == '\x02') || (((u8) GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)->f_e) != '\0'))
  {
    if ((entry4->f_10 != '\x03') && (entry4->f_10 != '\x04'))
    {
      offset3 = 4;
      frame.f_a8[0] = gt_fpu_bits(gen_callee_4ddb84_00346430(GenNegF(object2->f_0), object2->f_4));
      fvalue3 = (float) gen_callee_a24511_0013860c(frame.f_a8, object->f_2c + 0x10);
      offset = 4;
      fvalue5 = GenAbsF(fvalue3);
      state = GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)->f_15d;
      entry = GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8);
      while (1)
      {
        offset = offset + (-1);
        offset3 = offset3 - ((u32) (state != '\0'));
        if (offset == 0)
          break;
        state = entry->f_275;
        entry = ((void *) entry) + 0x118;
      }

      mode_val = gen_callee_1277c9_000ada0c(object->f_0);
      if ((mode_val - 2U) < 2U)
      {
        offset2 = 0;
        mode_val = 0xffffffffU;
        result = 0;
        entry4->f_6e_u8 = 0;
        entry4->f_6d_u8 = 0;
      }
      else
      {
        if (((u8) entry4->f_6d) == '\0')
        {
          entry4->f_6e_u8 = 0;
          offset2 = 0;
          if ((offset3 == 0) || (((14999 < entry4->f_8) && (0.34906584f < fvalue5)) && (400.0f < GenAddF(GenMulF(object2->f_0, object2->f_0), GenMulF(object2->f_4, object2->f_4)))))
          {
            word = fvalue3 < 0.0f;
            entry3 = GT_LOAD_P(GenObj_rem_000bc738_ptr3, object->f_1c);
            mode_val = GT_LOAD_FN(GenVfn_000bc738_2, GT_LOAD_P(GenVt_000bc738_ptr3, entry3->f_0)->f_18)(entry3, 9);
            if ((mode_val != 0) && ((mode_val = GT_LOAD_FN(GenVfn_000bc738_2, GT_LOAD_P(GenVt_000bc738_ptr3, entry3->f_0)->f_18)(entry3, 8), mode_val != 0)))
            {
              frame.f_98 = 9;
              frame.f_a0 = 1;
              frame.f_9c = 0;
              frame.f_94 = (u32) entry4->f_11;
              handle = gen_callee_6e8e86_000db13c(object->f_c, object->f_10);
              frame.f_90 = *handle;
              frame.f_8c = 0;
              frame.f_70 = 0;
              frame.f_74 = 0.0f;
              frame.f_78 = 0.0f;
              entry2 = (void *) GT_LOAD_FN(GenVfn_000bc738_3, GT_LOAD_P(GenVt_000bc738_ptr3, entry3->f_0)->f_1c)(entry3);
              GT_LOAD_FN(GenVfn_000bc738_4, GT_LOAD_P(GenVt_000bc738_ptr2, entry2->f_0)->f_8)(entry2, entry3, &frame.f_a0);
              frame.f_98 = 8;
              fvalue6 = GenSubF(frame.f_78, GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)->f_10);
              fvalue4 = GenSubF(frame.f_74, GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)->f_14);
              entry2 = (void *) GT_LOAD_FN(GenVfn_000bc738_3, GT_LOAD_P(GenVt_000bc738_ptr3, entry3->f_0)->f_1c)(entry3);
              GT_LOAD_FN(GenVfn_000bc738_4, GT_LOAD_P(GenVt_000bc738_ptr2, entry2->f_0)->f_8)(entry2, entry3, &frame.f_a0);
              fvalue3 = GenSubF(frame.f_74, GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)->f_14);
              fvalue2 = GenSubF(frame.f_78, GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)->f_10);
              word = GenAddF(GenMulF(fvalue6, fvalue6), GenMulF(fvalue4, fvalue4)) < GenAddF(GenMulF(fvalue2, fvalue2), GenMulF(fvalue3, fvalue3));
              if ((1.0f < GT_LOAD_P(GenObj_rem_GenObjNest_000bc738_2, object->f_18)->f_8) && (0.0f < GenAddF(GenMulF(fvalue6, fvalue2), GenMulF(fvalue4, fvalue3))))
              {
                object2->f_18 = 1.4013e-45f;
              }
            }
            if (0.7853982f < fvalue5)
            {
              state = '\x02';
              if (word)
              {
                state = '\x01';
              }
              entry4->f_6d = state;
              if (state == '\x01')
              {
                offset2 = entry4->f_6e_u8;
                mode_val = (u32) 9;
                result = 1;
              }
              else
              {
                offset2 = entry4->f_6e_u8;
                mode_val = (u32) 8;
                result = 1;
              }
              goto label_1;
            }
            offset2 = entry4->f_6e_u8;
          }
        }
        else
        {
          offset2 = entry4->f_6e_u8;
          state = offset2 + 1;
          if (offset2 != 0xff)
          {
            offset2 = offset2 + 1;
            entry4->f_6e = state;
            if (0x3b < offset2)
            {
              offset2 = 0xb4;
              entry4->f_6e_u8 = 0xb4;
            }
          }
          mode_val = (u32) (-1);
          if (offset3 == 4)
          {
            result = 0;
            if ((fvalue5 < 0.34906584f) && (entry4->f_f != '\x01'))
            {
              entry4->f_6d_u8 = 0;
              mode_val = (u32) 2;
              if ((entry4->f_10 != '\t') && ((mode_val = (u32) 1, entry4->f_10 != '\b')))
              {
                mode_val = (u32) 6;
              }
            }
            goto label_1;
          }
        }
        mode_val = (u32) (-1);
        result = 0;
      }
      label_1:
      if (((u8) entry4->f_6f) != '\0')
      {
        entry4->f_6f = ((u8) entry4->f_6f) + (-1);
      }

      if (((0x3b < offset2) && ((offset = gen_callee_1277c9_000ada0c(object->f_0), 1 < (offset - 2U)))) && (0.0f < entry4->f_44))
      {
        entry3 = GT_LOAD_P(GenObj_rem_000bc738_ptr3, object->f_1c);
        offset = GT_LOAD_FN(GenVfn_000bc738_2, GT_LOAD_P(GenVt_000bc738_ptr3, entry3->f_0)->f_18)(entry3, 6);
        if (offset != 0)
        {
          frame.f_a0 = 5;
          frame.f_98 = 6;
          frame.f_9c = 0;
          frame.f_94 = (u32) entry4->f_11;
          handle = gen_callee_6e8e86_000db13c(object->f_c, object->f_10);
          frame.f_90 = *handle;
          frame.f_8c = 0;
          frame.f_70 = 0;
          frame.f_74 = 0.0f;
          frame.f_78 = 0.0f;
          frame.f_6c = 1.0f;
          frame.f_64 = 0;
          frame.f_68 = 0;
          entry2 = (void *) GT_LOAD_FN(GenVfn_000bc738_3, GT_LOAD_P(GenVt_000bc738_ptr3, entry3->f_0)->f_1c)(entry3);
          GT_LOAD_FN(GenVfn_000bc738_4, GT_LOAD_P(GenVt_000bc738_ptr2, entry2->f_0)->f_8)(entry2, entry3, &frame.f_a0);
          fvalue3 = GenSubF(frame.f_74, *((float *) (((void *) GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)) + 0x14)));
          fvalue5 = GenSubF(frame.f_78, *((float *) (((void *) GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)) + 0x10)));
          fvalue5 = GenAddF(GenMulF(fvalue5, fvalue5), GenMulF(fvalue3, fvalue3));
          frame.f_ac = gen_callee_50d0e9_00346430(GenNegF(frame.f_6c), gt_fpu_from_bits(frame.f_68));
          frame.f_b0 = gen_callee_4ddb84_00346430(GenNegF(*((float *) (((void *) GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)) + 0x1c))), *((float *) (((u8 *) GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)) + 0x20)));
          fvalue = gen_callee_f0b7fc_0013860c(&frame.f_ac, &frame.f_b0);
          fvalue3 = *((float *) (((void *) GT_LOAD_P(void, object->f_4)) + 0x78));
          if (fvalue3 <= 0.0f)
          {
            fvalue3 = 0.7853982f;
          }
          fvalue6 = *((float *) (((void *) GT_LOAD_P(void, object->f_4)) + 0x18));
          fvalue3 = (float) gen_callee_e756db_00345cc8(fvalue3);
          fvalue2 = (float) gen_callee_b010c3_003459b8(fvalue);
          fvalue4 = GenMulF(*((float *) (((void *) GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)) + 0x6c4)), *((float *) (((void *) GT_LOAD_P(GenObj_rem_000bc738_tmp, object->f_8)) + 0x6c4)));
          fvalue3 = GenAddF(GenAddF(GenMulF(GenDivF(fvalue6, fvalue3), GenSubF(1.0f, fvalue2)), 4.0f), GenMulF(fvalue4, 0.08f));
          if (4.0f < fvalue5)
          {
            if (fvalue5 <= GenMulF(fvalue3, fvalue3))
            {
              fvalue3 = GenMulF(GenAddF(GenMulF(fvalue4, 0.005f), 1.0f), 60.0f);
              word2 = (u8) gt_fpu_trunc_w(fvalue3);
              if (2.1474836e+09f <= fvalue3)
              {
                word2 = (u8) gt_fpu_trunc_w(GenSubF(fvalue3, 2.1474836e+09f));
              }
              entry4->f_6f_u8 = word2;
            }
          }
          else
          {
            entry4->f_6f_u8 = 0;
          }
        }
      }
      if (mode_val == 0xffffffffU)
      {
        return;
      }
      fvalue = GenBitsF32((u32) GT_LOAD_FN(GenVfn_000bc738_1, GT_LOAD_P(GenVt_000bc738_obj1, ((GenObj_rem_000bc738_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000bc738_ptr3, object->f_1c)))->f_0)->f_24)((void *) GT_LOAD_P(GenObj_rem_000bc738_ptr3, object->f_1c), mode_val));
      gen_callee_284712_000bb978(gt_fpu_bits(fvalue), result, object);
      return;
    }
    entry4->f_6f_u8 = 0;
  }
  else
  {
    entry4->f_6f_u8 = 0;
  }
  entry4->f_6d_u8 = 0;
  entry4->f_6e_u8 = 0;
  return;
}
