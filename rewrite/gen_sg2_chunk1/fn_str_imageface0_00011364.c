/* GT PSP EBOOT 0x00011364 - leaf helper */
#include "gen_sg2_chunk1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void fn_str_imageface0_00011364(GenObj_sg2_chunk1_arg0_335d0a *object, u32 value2, GenObj_sg2_chunk1_arg2_54bec3 *value3)
{
  GenFrame_00011364 frame;
  float fvalue;
  u16 offset;
  u32 offset2;
  s32 span_h;
  void *handle;
  void *handle2;
  u32 result;
  GenObj_sg2_chunk1_00011364_tmp5 *entry;
  u8 offset3;
  u32 *handle3;
  GenObj_sg2_chunk1_00011364_ptr2 *entry2;
  GenObj_sg2_chunk1_00011364_tmp6 *entry3;
  s32 offset4;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  u64 result2;
  entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_ac);
  if (entry == 0)
  {
    return;
  }
  if (value3->f_22b0 == '\0')
  {
    offset2 = entry->f_e0;
    label_1:
    entry->f_e0 = offset2 & 0xffffbfff;

    return;
  }
  if (value3->f_f == '\0')
  {
    offset2 = entry->f_e0;
    goto label_1;
  }
  if (value3->f_e != '\0')
  {
    offset2 = entry->f_e0;
    goto label_1;
  }
  GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, object->f_b0)->f_e0 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, object->f_b0)->f_e0 & 0xffffbfff;
  GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, object->f_b4)->f_e0 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, object->f_b4)->f_e0 & 0xffffbfff;
  GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, object->f_b8)->f_e0 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, object->f_b8)->f_e0 & 0xffffbfff;
  GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, object->f_bc)->f_e0 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, object->f_bc)->f_e0 & 0xffffbfff;
  frame.f_60 = (s32) value3->f_4;
  if (frame.f_60 < 1)
  {
    label_2:
    object->f_e = 0;

    return;
  }
  offset4 = 0;
  frame.f_58 = GenBitsF32((u32) (-1));
  frame.f_5c = 0;
  fvalue5 = 0.25f;
  entry = (void *) value3;
  frame.f_54 = value2;
  do
  {
    offset2 = (u32) entry->f_558;
    if (offset2 < 4)
    {
      entry3 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, (&object->f_b0)[(s32) offset2]);
      if ((((u32 *) object)[(s32) ((offset2 * 2) + 0xaa)] == 0) && (((u32 *) object)[(s32) ((offset2 * 2) + 0xab)] == 0))
      {
        handle = gen_callee_37fe13_0005ac28(GT_LOAD_P(s32, object->f_0), offset2);
        if (handle != 0)
        {
          gen_callee_dbfa2e_00265b3c(frame.f_22c, gen_arrs8_00494c2c);
          gen_callee_75f6cf_00165160(&frame.f_210);
          gen_callee_1fe7e3_00277fd0(entry3, &frame.f_210, frame.f_22c);
          entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, frame.f_210);
          gen_callee_3403e7_002579ec(&frame.f_210);
          gen_callee_00f46b_00265d68(frame.f_22c);
          result2 = gen_callee_5b8d2a_000a1ee0(handle);
          *((u64 *) (((u8 *) object) + ((s32) (offset2 * 8)) + 680)) = result2;
          gen_callee_ffa615_0013200c(frame.f_1e0);
          gen_callee_dc2cc3_00131b10(frame.f_1e0, 0, (u32) result2, (u32) (((u64) result2) >> 32));
          handle2 = gen_callee_5e0072_000a2164(handle);
          gen_callee_eb210f_0012e748(frame.f_1e0, handle2);
          result = gen_callee_7bce1a_00131f64(frame.f_1e0);
          frame.f_1f0 = 0xffffffff;
          frame.f_1f4 = 0x3f800000;
          frame.f_1f8 = 0x3f800000;
          frame.f_1fc = 0x3f800000;
          frame.f_200 = 0x3f800000;
          gen_callee_0c1a01_001601dc(&frame.f_200, result | 0xff000000);
          GT_LOAD_FN(GenVfn_00011364_2, GT_LOAD_P(GenVt_00011364_ptr2, entry2->f_0)->f_1bc)(entry2, &frame.f_200);
          gen_callee_6047a4_0012e448(frame.f_1e0);
        }
        gen_callee_dbfa2e_00265b3c(frame.f_230, gen_arrs8_00494c00);
        gen_callee_75f6cf_00165160(&frame.f_210);
        gen_callee_1fe7e3_00277fd0(entry3, &frame.f_210, frame.f_230);
        entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, frame.f_210);
        gen_callee_3403e7_002579ec(&frame.f_210);
        gen_callee_00f46b_00265d68(frame.f_230);
        gen_callee_eeec1b_001860cc(entry2, (((u8 *) value3) + ((s32) (offset2 * 0x80)) + 0x588));
      }
      gen_callee_84f00f_0016635c(entry3, 0, frame.f_20c, 0, 0);
      fvalue = frame.f_20c[0];
      fvalue3 = (float) gen_callee_3defe8_0016462c(entry3);
      fvalue4 = 0.0f;
      fvalue2 = GenSubF((float) (frame.f_5c << 4), fvalue);
      if (fvalue2 < 0.0f)
      {
        frame.f_20c[0] = GenSubF(fvalue, 2.0f);
        gen_callee_cb902d_001669c4(entry3, 0, frame.f_20c, 0, 0);
        fvalue4 = 1.0f;
      }
      else
        if (0.0f < fvalue2)
      {
        if (0.0f < fvalue3)
        {
          fvalue4 = GenSubF(fvalue3, fvalue5);
        }
        else
        {
          frame.f_20c[0] = GenAddF(fvalue, 2.0f);
          gen_callee_cb902d_001669c4(entry3, 0, frame.f_20c, 0, 0);
        }
      }
      else
      {
        fvalue4 = 1.0f;
        if (fvalue3 < 1.0f)
        {
          fvalue4 = GenAddF(fvalue3, fvalue5);
        }
      }
      gen_callee_6fcfc4_001645bc(fvalue4, entry3);
      if (offset2 == ((u32) ((s32) value3->f_12)))
      {
        gen_callee_84f00f_0016635c(entry3, 0, frame.f_20c, 0, 0);
        frame.f_58 = GenBitsF32((u32) gt_fpu_trunc_w(frame.f_20c[0]));
        offset2 = entry3->f_e0;
      }
      else
      {
        offset2 = entry3->f_e0;
      }
      frame.f_5c = frame.f_5c + 1;
      entry3->f_e0 = offset2 | 0x4000;
    }
    offset4 = offset4 + 1;
    entry = (GenObj_sg2_chunk1_00011364_tmp5 *) (((u8 *) entry) + 2);
  }
  while (frame.f_60 != offset4);
  if (frame.f_5c == 0)
    goto label_2;
  if (object->f_e == '\x01')
  {
    entry2 = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(void, object->f_c0_ptr)) + 0x90))));
    result2 = gen_callee_71bb79_00476ff8();
    offset2 = ((u32) result2) - object->f_18;
    offset2 = gen_callee_747a25_0036c2b4(offset2, (((s32) (((u64) result2) >> 0x20)) - object->f_1c) - ((u32) (((u32) result2) < offset2)), 1000, 0);
    fvalue5 = GenDivF((float) offset2, 1000.0f);
    if (fvalue5 < 0.1f)
    {
      span_h = frame.f_5c << 4;
      *((u32 *) (((u8 *) GT_LOAD_P(void, object->f_c0_ptr)) + 0xe0)) = (*((u32 *) (((u8 *) GT_LOAD_P(void, object->f_c0_ptr)) + 0xe0))) & 0xffffbfff;
      gen_callee_50cf03_00163538(GenBitsF32((u32) 0x3f800000), object->f_c0);
      *((u32 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_cc)) + 0xe0)) = (*((u32 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_cc)) + 0xe0))) | 0x4000;
      gen_callee_e8b41b_0020b114(entry2, 0, 0.0f);
      offset = object->f_2c8;
    }
    else
      if (fvalue5 < 2.0f)
    {
      object->f_2d0 = GenBitsF32((u32) 0x3d4ccccd);
      span_h = frame.f_5c << 4;
      offset = 0;
      object->f_2cc = GenBitsF32((u32) 0);
      object->f_2c8 = 0;
    }
    else
      if (fvalue5 < 5.0f)
    {
      if (2.3f <= fvalue5)
      {
        *((u32 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c4)) + 0xe0)) = (*((u32 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c4)) + 0xe0))) & 0xffffbfff;
        *((u32 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c8)) + 0xe0)) = (*((u32 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c8)) + 0xe0))) | 0x4000;
        entry = (void *) GT_LOAD_P(void, object->f_c0_ptr);
      }
      else
      {
        entry = (void *) GT_LOAD_P(void, object->f_c0_ptr);
      }
      entry->f_e0 = entry->f_e0 | 0x4000;
      if (fvalue5 <= ((float) object->f_2cc))
      {
        offset = object->f_2c8;
        span_h = frame.f_5c << 4;
      }
      else
      {
        gen_callee_584903_002b84c4(0.0f, 1.0f, object->f_2d4, gen_arru8_00494c30, 0x7fffffff);
        offset = object->f_2c8 + 0x10;
        object->f_2c8 = offset;
        span_h = frame.f_5c << 4;
        object->f_2cc = GenAddF(fvalue5, (float) object->f_2d0);
        object->f_2d0 = GenAddF((float) object->f_2d0, 0.0078125f);
      }
    }
    else
    {
      span_h = frame.f_5c << 4;
      object->f_2c8 = (s16) GenSrem((s32) object->f_2c8, span_h);
      GT_LOAD_FN(GenVfn_00011364_3, GT_LOAD_P(GenVt_00011364_ptr2, entry2->f_0)->f_1b0)(entry2);
      offset = object->f_2c8;
      object->f_2ca = 4;
      object->f_e = 2;
    }
    frame.f_20c[0] = (float) GenSrem((s32) offset, span_h);
    gen_callee_e2a19a_001669c4(object->f_c0, 0, frame.f_20c, 0, 0);
    entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_ac);
    goto label_3;
  }
  offset3 = '\0';
  if (object->f_e != '\0')
  {
    handle2 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c8);
    gen_callee_7fecae_00265b3c(frame.f_214, gen_str_00494c38);
    gen_callee_75f6cf_00165160(&frame.f_210);
    gen_callee_79bfe2_00277fd0(handle2, &frame.f_210, frame.f_214);
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, frame.f_210);
    gen_callee_3403e7_002579ec(&frame.f_210);
    gen_callee_00f46b_00265d68(frame.f_214);
    if (entry2 == 0)
    {
      offset3 = object->f_e;
    }
    else
    {
      GT_LOAD_FN(GenVfn_00011364_1, GT_LOAD_P(GenVt_00011364_obj1, ((GenObj_sg2_chunk1_00011364_obj1 *) ((void *) GT_LOAD_P(void, entry2->f_90)))->f_0)->f_1b8)(((GenObj_sg2_chunk1_00011364_obj1 *) ((void *) GT_LOAD_P(void, entry2->f_90))));
      gen_callee_e26c40_00163538(GenBitsF32((u32) 0x3f800000), entry2);
      offset3 = object->f_e;
    }
  }
  if (frame.f_58 < 0)
  {
    if (offset3 == '\0')
    {
      offset = object->f_2c8;
    }
    else
    {
      gen_callee_584903_002b84c4(0.0f, 1.0f, object->f_2d4, gen_str_00494778, 0x7fffffff);
      entry2 = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c8)) + 0x90))));
      if (entry2 == 0)
      {
        entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_cc);
      }
      else
      {
        do
        {
          GT_LOAD_FN(GenVfn_00011364_3, GT_LOAD_P(GenVt_00011364_ptr2, entry2->f_0)->f_1b0)(entry2);
          entry2 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_ptr2, entry2->f_54);
        }
        while (entry2 != 0);
        entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_cc);
      }
      entry2 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_ptr2, entry->f_90);
      if (entry2 == 0)
      {
        offset = object->f_2c8;
      }
      else
      {
        do
        {
          GT_LOAD_FN(GenVfn_00011364_3, GT_LOAD_P(GenVt_00011364_ptr2, entry2->f_0)->f_1b0)(entry2);
          entry2 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_ptr2, entry2->f_54);
        }
        while (entry2 != 0);
        offset = object->f_2c8;
      }
    }
    if (offset < 0x1e0)
    {
      offset = offset + object->f_2ca;
      object->f_2c8 = offset;
      frame.f_20c[0] = gt_fpu_cvt_s_w((s32) offset);
      gen_callee_e2a19a_001669c4(object->f_c0, 0, frame.f_20c, 0, 0);
      handle2 = (void *) GT_LOAD_P(void, object->f_c0_ptr);
      fvalue5 = (float) gen_callee_51cca9_00163530(handle2);
      gen_callee_e26c40_00163538(GenSubF(fvalue5, 0.07f), handle2);
      object->f_2ca = object->f_2ca + 1;
      goto label_4;
    }
    *((u32 *) (((u8 *) GT_LOAD_P(void, object->f_c0_ptr)) + 0xe0)) = (*((u32 *) (((u8 *) GT_LOAD_P(void, object->f_c0_ptr)) + 0xe0))) & 0xffffbfff;
    entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c8);
    if (entry == 0)
    {
      entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_cc);
    }
    else
    {
      entry->f_e0 = entry->f_e0 & 0xffffbfff;
      entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_cc);
    }
    if (entry != 0)
    {
      entry->f_e0 = entry->f_e0 & 0xffffbfff;
      goto label_4;
    }
    offset = object->f_2c8;
  }
  else
  {
    if (offset3 != '\0')
    {
      if (gen_callee_u8_0008f684(GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_4), 0) == value3->f_12)
      {
        gen_callee_584903_002b84c4(0.0f, 1.0f, object->f_2d4, gen_str_00494c40, 0x7fffffff);
      }
      handle2 = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c8);
      gen_callee_7fecae_00265b3c(frame.f_218, gen_str_00494bf4);
      gen_callee_75f6cf_00165160(&frame.f_210);
      gen_callee_79bfe2_00277fd0(handle2, &frame.f_210, frame.f_218);
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, frame.f_210);
      gen_callee_3403e7_002579ec(&frame.f_210);
      gen_callee_00f46b_00265d68(frame.f_218);
      if (entry2 == 0)
      {
        offset3 = value3->f_12;
      }
      else
      {
        entry2->f_e0 = entry2->f_e0 | 0x4000;
        offset3 = value3->f_12;
      }
      handle2 = (void *)GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp6, (&object->f_b0)[offset3]);
      gen_callee_dbfa2e_00265b3c(frame.f_21c, gen_arrs8_00494c00);
      gen_callee_75f6cf_00165160(&frame.f_210);
      gen_callee_79bfe2_00277fd0(handle2, &frame.f_210, frame.f_21c);
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, frame.f_210);
      gen_callee_3403e7_002579ec(&frame.f_210);
      gen_callee_00f46b_00265d68(frame.f_21c);
      GT_LOAD_FN(GenVfn_00011364_1, GT_LOAD_P(GenVt_00011364_obj1, ((GenObj_sg2_chunk1_00011364_obj1 *) ((void *) GT_LOAD_P(void, entry2->f_90)))->f_0)->f_1b0)(((GenObj_sg2_chunk1_00011364_obj1 *) ((void *) GT_LOAD_P(void, entry2->f_90))));
      if (object->f_2d8 != 0)
      {
        gen_callee_0f94bd_00294c1c(&frame.f_210, 2);
        handle3 = (u32 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, frame.f_210))[5]);
        gen_callee_be5e01_00281b1c(&frame.f_220, 0);
        if (handle3 != (&frame.f_220))
        {
          gen_callee_a4acde_00257ad8(handle3, frame.f_220);
        }
        gen_callee_3403e7_002579ec(&frame.f_220);
        entry = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, frame.f_210))[5]);
        gen_callee_be5e01_00281b1c(&frame.f_224, (s32) value3->f_12);
        if (((void *) (((u8 *) entry) + 4)) != (void *) (&frame.f_224))
        {
          gen_callee_a4acde_00257ad8(((u8 *) entry) + 4, frame.f_224);
        }
        gen_callee_3403e7_002579ec(&frame.f_224);
        gen_callee_e812dd_0019897c(frame.f_228, frame.f_54, object->f_17c, &object->f_2d8, &frame.f_210);
        gen_callee_1cc553_001a5324(frame.f_54, frame.f_228);
        gen_callee_3403e7_002579ec(frame.f_228);
        gen_callee_3403e7_002579ec(&frame.f_210);
      }
    }
    frame.f_20c[0] = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_58));
    gen_callee_e2a19a_001669c4(object->f_c0, 0, frame.f_20c, 0, 0);
    label_4:
    offset = object->f_2c8;

  }
  object->f_e = 0;
  if (0x1df < offset)
  {
    entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c4);
    if (entry == 0)
    {
      entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c8);
    }
    else
    {
      entry->f_e0 = entry->f_e0 & 0xffffbfff;
      entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_c8);
    }
    if (entry == 0)
    {
      entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_cc);
    }
    else
    {
      entry->f_e0 = entry->f_e0 & 0xffffbfff;
      entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_cc);
    }
    if (entry == 0)
    {
      entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_ac);
      goto label_3;
    }
    entry->f_e0 = entry->f_e0 & 0xffffbfff;
  }
  entry = GT_LOAD_P(GenObj_sg2_chunk1_00011364_tmp5, object->f_ac);
  label_3:
  entry->f_e0 = entry->f_e0 | 0x4000;

  return;
}
