/* GT PSP EBOOT 0x000be2c8 - leaf helper */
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

void r2_rem_000be2c8_op(GenObj_rem_arg0_2c4146 *object)
{
  GenFrame_000be2c8 frame;
  s8 state;
  u8 offset;
  u32 state2;
  GenObj_rem_000be2c8_tmp2 *entry;
  float *handle;
  u32 result;
  GenObj_rem_000be2c8_tmp4 *entry2;
  GenObj_rem_000be2c8_ptr *entry3;
  GenObj_rem_000be2c8_tmp5 *entry4;
  void *handle2;
  u32 *handle3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  u32 mode_id;
  u32 e4_off;
  s32 loop_i;
  handle3 = ((void *) object) + 4;
  gen_callee_cfd88a_000b8a5c(object);
  entry2 = GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_24);
  state = ((u8) entry2->f_a5);
  if ((state == '\a') || (state == '\t'))
  {
    gen_callee_05f855_000b90c4(0.0f, object);
    return;
  }
  if (GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_8)->f_3 == '\0')
  {
    if (state == '\0')
    {
      if ((entry2->f_10 != '\a') && ((state2 = GT_LOAD_FN(GenVfn_000be2c8_1, GT_LOAD_P(GenVt_000be2c8_obj1, ((GenObj_rem_000be2c8_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000be2c8_ptr, object->f_1c)))->f_0)->f_24)((void *) GT_LOAD_P(GenObj_rem_000be2c8_ptr, object->f_1c), 7), state2 != entry2->f_10_u8)))
      {
        label_1:
        gen_callee_4c84b5_000bb94c(state2, object);

      }
    }
    else
      if ((((state == '\x01') || (state == '\x05')) || (state == '\x02')) || (state == '\x04'))
    {
      if (((u8) entry2->f_52) == '\0')
      {
        fvalue = GenBitsF32((u32) object->f_c);
      }
      else
      {
        entry2->f_52 = ((u8) entry2->f_52) + (-1);
        fvalue = GenBitsF32((u32) object->f_c);
      }
      entry4 = gen_callee_b8ce75_000db13c(gt_fpu_bits(fvalue), object->f_10);
      if (entry4->f_25 == '\0')
      {
        entry2 = GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_24);
      }
      else
      {
        if ((entry2->f_2 & 2) == 0)
        {
          entry2->f_2 = entry2->f_2 | 2;
          entry2->f_52_u8 = 0x78;
          entry3 = GT_LOAD_P(GenObj_rem_000be2c8_ptr, object->f_1c);
          fvalue = GenBitsF32((u32) gen_callee_fd1edf_000bb760(entry3, handle3));
          state2 = GT_LOAD_FN(GenVfn_000be2c8_2, GT_LOAD_P(GenVt_000be2c8_ptr, entry3->f_0)->f_24)(entry3, gt_fpu_bits(fvalue));
          goto label_1;
        }
        entry2 = GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_24);
      }
      offset = entry2->f_10_u8;
      entry3 = GT_LOAD_P(GenObj_rem_000be2c8_ptr, object->f_1c);
      if (offset == 7)
      {
        if ((state == '\x02') || (state == '\x04'))
        {
          entry2 = (void *) GT_LOAD_FN(GenVfn_000be2c8_3, GT_LOAD_P(GenVt_000be2c8_ptr, entry3->f_0)->f_18)(entry3, 3);
          fvalue = GenBitsF32((u32) 6);
          if (entry2 != 0)
          {
            fvalue = GenBitsF32((u32) 3);
          }
          mode_id = GT_LOAD_FN(GenVfn_000be2c8_2, GT_LOAD_P(GenVt_000be2c8_ptr, entry3->f_0)->f_24)(entry3, gt_fpu_bits(fvalue));
          if (mode_id == 0xffffffffU)
          {
            mode_id = 6U;
          }
        }
        else
        {
          fvalue = GenBitsF32((u32) gen_callee_fd1edf_000bb760(entry3, handle3));
          mode_id = GT_LOAD_FN(GenVfn_000be2c8_2, GT_LOAD_P(GenVt_000be2c8_ptr, entry3->f_0)->f_24)(entry3, gt_fpu_bits(fvalue));
        }
        gen_callee_4d63a1_000bb94c((u8) mode_id, object);
        if (mode_id != 3U)
        {
          gen_callee_284712_000bb978(6, 0, object);
        }
      }
      else
      {
        entry2 = (void *) GT_LOAD_FN(GenVfn_000be2c8_3, GT_LOAD_P(GenVt_000be2c8_ptr, entry3->f_0)->f_18)(entry3, 7);
        if (((entry2 == 0) && ((entry2 = (void *) GT_LOAD_FN(GenVfn_000be2c8_3, GT_LOAD_P(GenVt_000be2c8_ptr, entry3->f_0)->f_18)(entry3, 3), entry2 != 0))) && ((GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_8)->f_69e == '\x04') && (1 < (offset - 3))))
        {
          gen_callee_284712_000bb978(3, 1, object);
        }
      }
    }
  }
  else
    if (GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_8)->f_3 == '\x02')
  {
    gen_callee_3b0b95_000c0bb0(object);
  }
  fvalue = gen_callee_17cdd4_000bac3c(object);
  if (GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_24)->f_12 != '\0')
  {
    GT_LOAD_P(GenObj_rem_GenObjNest_000be2c8_3, object->f_2c)->f_0 = GT_LOAD_P(GenObj_rem_GenObjNest_000be2c8_3, object->f_2c)->f_0 & 0xfffffffe;
  }
  fvalue3 = 0.0f;
  gen_callee_252f2e_000b821c(object);
  e4_off = 0x70U;
  loop_i = 0;
  do
  {
    entry = (GenObj_rem_000be2c8_tmp2 *) (void *) (((u8 *) GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_8)) + e4_off);
    e4_off = e4_off + 0x118U;
    handle = gen_callee_s_0013e68c((s32) (*handle3), loop_i, entry->f_e9);
    fvalue3 = GenAddF(fvalue3, *handle);
    loop_i = loop_i + 1;
  }
  while (loop_i != 4);
  frame.f_48 = GenDivF(GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_8)->f_720, GenMulF(fvalue3, 0.25f));
  if (frame.f_48 < 0.0f)
  {
    frame.f_48 = GenNegF(frame.f_48);
  }
  frame.f_44 = 0;
  result = gen_callee_5c6982_000bbe70(object, frame.f_5c);
  gen_callee_228077_000bc738(object, frame.f_5c);
  if (GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_8)->f_3 == '\0')
  {
    if (state == '\0')
    {
      return;
    }
  }
  else
    if ((*((s8 *) (((void *) GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_8)) + 3))) == '\x04')
  {
    return;
  }
  mode_id = gen_callee_1277c9_000ada0c(object->f_0);
  if ((mode_id - 2U) < 2U)
  {
    entry2 = gen_callee_f5d8de_000ae9fc(object->f_0, object->f_10);
    frame.f_40 = 1;
    entry2 = ((void *) GT_LOAD_P(GenObj_rem_000be2c8_tmp4, object->f_8)) + (((u32) (entry2->f_3fc != '\x01')) * 0x230);
    if ((((1 << (entry2->f_159 & 0x1f)) & 0x2cU) != 0) && (((1 << (entry2->f_271 & 0x1f)) & 0x2cU) != 0))
      goto label_2;
  }
  frame.f_40 = 0;
  label_2:
  gen_callee_a46824_000bd0b0(object, frame.f_5c);

  frame.f_60 = 0;
  fvalue2 = gen_callee_857650_000ba248(object, frame.f_5c, &frame.f_60);
  gen_callee_254ca4_000b8000(fvalue2, object);
  gen_callee_b668dc_000bd2b0(fvalue, r2_bits_f32(frame.f_60), object, frame.f_5c, result);
  return;
}
