/* GT PSP EBOOT 0x00097ab0 - leaf helper */
#include "gen_sg2_c5.h"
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

void gen_sg2_c5_00097ab0(GenObj_sg2_c5_arg0_03240c *object, void *value2)
{
  GenFrame_00097ab0 frame;
  u8 word;
  GenObj_sg2_c5_00097ab0_tmp *entry;
  GenObj_sg2_c5_00097ab0_ptr *entry2;
  GenObj_sg2_c5_00097ab0_tmp2 *entry3;
  GenObj_sg2_c5_00097ab0_tmp3 *entry4;
  float fvalue;
  void *handle;
  GenObj_sg2_c5_00097ab0_fval2 *entry5;
  GenObj_sg2_c5_00097ab0_fval2 *entry6;
  u32 *handle2;
  u16 *handle3;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  GenObj_sg2_c5_00097ab0_tmp *state;
  s32 state2;
  state = (GenObj_sg2_c5_00097ab0_tmp *)(__INTPTR_TYPE__) gen_callee_452b9c_fix921cdc_00095b38(gt_ptr_from_u32(GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04));
  if (state == 0)
  {
    return;
  }
  state = (GenObj_sg2_c5_00097ab0_tmp *)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_20;
  if (state == 0)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp, state->f_8);
  if (entry == 0)
  {
    return;
  }
  handle2 = GT_LOAD_P(void, entry->f_68);
  if (handle2 == 0)
  {
    return;
  }
  fvalue4 = 0.0f;
  fvalue2 = (float) GT_LOAD_FN(GenVfn_00097ab0_1, GT_LOAD_P(GenVt_00097ab0_obj1, ((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr))->f_0)->f_48)(((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr)));
  if (fvalue2 <= fvalue4)
  {
    return;
  }
  fvalue2 = (float) GT_LOAD_FN(GenVfn_00097ab0_1, GT_LOAD_P(GenVt_00097ab0_obj1, ((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr))->f_0)->f_48)(((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr)));
  if (fvalue2 < 0.9f)
  {
    gen_callee_50dcbc_00095be4();
    entry = (void *) GT_LOAD_P(GenVt_00097ab0_object, object->f_0);
  }
  else
  {
    entry = (void *) GT_LOAD_P(GenVt_00097ab0_object, object->f_0);
  }
  GT_LOAD_FN(GenVfn_00097ab0_3, GT_LOAD_P(GenVt_00097ab0_object, object->f_0)->f_10)(object, frame.f_158);
  state = (GenObj_sg2_c5_00097ab0_tmp *) gen_callee_d902cd_002ee7c0(value2);
  entry2 = gen_callee_89491f_002ee7c0(value2);
  frame.f_50 = 0;
  frame.f_160 = GT_LOAD_FN(GenVfn_00097ab0_2, GT_LOAD_P(GenVt_00097ab0_obj1, ((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr))->f_0)->f_4c)(((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr)));
  frame.f_170 = 0x3f800000;
  frame.f_16c = fvalue4;
  frame.f_168 = fvalue4;
  frame.f_164 = fvalue4;
  frame.f_60 = frame.f_160;
  gen_callee_92b102_003a80d0(&frame.f_110, &frame.f_164, &frame.f_168, &frame.f_16c, &frame.f_170);
  frame.f_174 = 0x3f800000;
  frame.f_178 = 0x3f800000;
  frame.f_17c = 0x3f800000;
  frame.f_180 = 0x3f800000;
  gen_callee_f3833c_003a80d0(&frame.f_f8, &frame.f_174, &frame.f_178, &frame.f_17c, &frame.f_180);
  frame.f_fc = 1.0f;
  GT_STORE_P(frame.f_140 , gen_tbl_004be3d0);
  frame.f_100 = 0x3f800000;
  fvalue2 = gt_fpu_from_bits(frame.f_160);
  GT_STORE_P(frame.f_134 , &frame.f_110);
  frame.f_13c = frame.f_160;
  if (entry2 != 0)
  {
    frame.f_50 = 1;
    GT_LOAD_FN(GenVfn_00097ab0_4, GT_LOAD_P(GenVt_00097ab0_ptr, entry2->f_0)->f_8)(entry2, value2, &frame.f_140);
  }
  GT_STORE_P(frame.f_140 , gen_tbl_004be3e0);
  gen_callee_2eaea9_00352790(1, frame.f_e8, 0, 0);
  GT_LOAD_FN(GenVfn_00097ab0_3, GT_LOAD_P(GenVt_00097ab0_obj1, ((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr))->f_0)->f_20)(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr), &frame.f_130);
  frame.f_144 = frame.f_150;
  frame.f_14c = frame.f_158[0];
  frame.f_148 = GenDivF(GenNegF(GenAddF(GenAddF(GenMulF(frame.f_130, frame.f_158[0]), GenMulF(frame.f_128, frame.f_150)), frame.f_124)), frame.f_12c);
  fvalue4 = (float) gen_callee_f114b4_002f12e4(&frame.f_130, &frame.f_14c, frame.f_e8);
  if ((0.0f < fvalue4) && (frame.f_12c != 0.0f))
  {
    gen_callee_2be40f_0035494c(GenNegF(fvalue4) * gen_data_004defe4);
    if (fvalue2 != 0.0f)
    {
      gen_callee_219165_003529a0();
      gen_callee_e98b3e_00352364(0.0f, 0.009999999776482582f, 0.0f);
      gen_callee_bc1fc3_00351140(0x65, 0xd, frame.f_120);
      gen_callee_183ec3_002f1394(frame.f_a8, frame.f_120, &frame.f_130);
      gen_callee_5999a8_003526bc(frame.f_a8);
      gen_callee_5999a8_003526bc((GenObj_sg2_c5_GenObjNest_00097ab0_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)) + 1120));
      gen_callee_4e42cb_0034ee00(gt_fpu_from_bits(frame.f_110), gt_fpu_from_bits(frame.f_10c), gt_fpu_from_bits(frame.f_108), gt_fpu_from_bits(frame.f_104));
      gen_callee_4447e1_002f6170(*handle2, 1, handle2, 0);
      gen_callee_68b778_00352940();
    }
    gen_callee_219165_003529a0();
    gen_callee_e98b3e_00352364(0.0f, 0.009999999776482582f, 0.0f);
    entry5 = (void *) gen_arrfloat_004d90c0;
    entry6 = (void *) frame.f_a8;
    do
    {
      fvalue2 = entry5->f_4;
      fvalue4 = entry5->f_8;
      fvalue = entry5->f_c;
      entry6->f_0 = entry5->f_0;
      entry5 = ((void *) entry5) + 0x10;
      entry6->f_4 = fvalue2;
      entry6->f_8 = fvalue4;
      entry6->f_c = fvalue;
      entry6 = ((void *) entry6) + 0x10;
    }
    while (((void *) entry5) != ((void *) gen_arrfloat_004d9100));
    frame.f_74 = GenDivF(GenNegF(frame.f_124), frame.f_12c);
    frame.f_a8[1] = GenDivF(GenNegF(frame.f_130), frame.f_12c);
    frame.f_84 = GenDivF(GenNegF(frame.f_128), frame.f_12c);
    gen_callee_5999a8_003526bc(frame.f_a8);
    gen_callee_5999a8_003526bc((GenObj_sg2_c5_GenObjNest_00097ab0_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)) + 1120));
    fvalue2 = (float) GT_LOAD_FN(GenVfn_00097ab0_1, GT_LOAD_P(GenVt_00097ab0_obj1, ((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr))->f_0)->f_ec)(((GenObj_sg2_c5_00097ab0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_b04_ptr)));
    gen_callee_86efcd_0034ee00(gt_fpu_from_bits(frame.f_110), gt_fpu_from_bits(frame.f_10c), gt_fpu_from_bits(frame.f_108), GenMulF(fvalue2, frame.f_fc));
    gen_callee_4447e1_002f6170(*handle2, 2, handle2, 0);
    gen_callee_4e42cb_0034ee00(gt_fpu_from_bits(frame.f_f8), gt_fpu_from_bits(frame.f_f4), gt_fpu_from_bits(frame.f_f0), gt_fpu_from_bits(frame.f_ec));
    gen_callee_bad017_00097810(GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4), 1);
    gen_callee_4e42cb_0034ee00(1.0f, 1.0f, 1.0f, 1.0f);
    gen_callee_68b778_00352940();
    gen_callee_2be40f_0035494c(0.0f);
  }
  gen_callee_219165_003529a0();
  gen_callee_5999a8_003526bc((GenObj_sg2_c5_GenObjNest_00097ab0_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)) + 1120));
  state2 = gen_callee_e36c88_002ee924(value2);
  if (state2 == 0)
  {
    entry3 = (void *) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4);
    fvalue3 = gen_callee_ae7e68_002eeb64(value2);
    word = 0;
    state2 = gen_callee_cb14c5_0009619c(fvalue3, entry3, 1);
    if (state2 == 0)
    {
      entry3 = (void *) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4);
      goto label_1;
    }
  }
  word = 1;
  entry3 = (void *) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4);
  label_1:
  gen_callee_a2c222_00097394(entry3, entry3->f_b04);

  if (state != 0)
  {
    gen_callee_6facd4_0034eddc(gt_fpu_from_bits(frame.f_100), gt_fpu_from_bits(frame.f_100), gt_fpu_from_bits(frame.f_100), 1.0f);
    entry3 = (void *) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4);
  }
  else
  {
    entry3 = (void *) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4);
  }
  handle3 = 0;
  if (GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00097ab0_2, entry3->f_58) != 0)
  {
    handle3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00097ab0_2, entry3->f_58)->f_10);
  }
  entry3->f_149 = 1;
  GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_21d_u8 = 1;
  GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_2f1_u8 = 1;
  GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)->f_3c5_u8 = 1;
  if ((((s8) object->f_8) == '\0') || ((*((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)) + 104))) == 0))
  {
    if (word)
    {
      gen_callee_4447e1_002f6170(*handle2, 5, handle2, 0);
    }
    else
    {
      gen_callee_4447e1_002f6170(*handle2, 0, handle2, 0);
    }
    gen_callee_61d9f9_000963c0(GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4));
    gen_callee_4e42cb_0034ee00(gt_fpu_from_bits(frame.f_f8), gt_fpu_from_bits(frame.f_f4), gt_fpu_from_bits(frame.f_f0), gt_fpu_from_bits(frame.f_ec));
    gen_callee_bad017_00097810(GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4), 0);
    label_2:
    gen_callee_9755fd_00352940();

    if (state != 0)
    {
      gen_callee_6facd4_0034eddc(1.0f, 1.0f, 1.0f, 1.0f);
    }
    gen_callee_3fe9a7_002f3de8(0);
    gen_callee_b34635_00350fb8(0x71);
    if (frame.f_50 != 0)
    {
      GT_LOAD_FN(GenVfn_00097ab0_3, GT_LOAD_P(GenVt_00097ab0_ptr, entry2->f_0)->f_c)(entry2, value2);
    }
    return;
  }
  gen_callee_4f5ec6_00352a00(1);
  entry3 = 0;
  gen_callee_219165_003529a0();
  gen_callee_060229_002f0b4c(GenBitsF32((u32) 0x3dcccccd), GenBitsF32((u32) 0x42c80000), frame.f_e8);
  gen_callee_f5dc99_003528dc(frame.f_e8);
  gen_callee_4f5ec6_00352a00(0);
  gen_callee_1d9429_00354960(0.0f, 0.009999999776482582f);
  gen_callee_4447e1_002f6170(*((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4)) + 104)), 0, handle2, 0);
  gen_callee_a48e54_00356838(1.0f, 1.0f, 1.0f, 1.0f);
  gen_callee_c0ddb3_00351aac(3, 1);
  gen_callee_c0ddb3_00351aac(4, 1);
  gen_callee_c0ddb3_00351aac(5, 1);
  gen_callee_c0ddb3_00351aac(6, 1);
  gen_callee_c0ddb3_00351aac(0, 0);
  gen_callee_c0ddb3_00351aac(8, 0);
  gen_callee_c0ddb3_00351aac(9, 0);
  gen_callee_9518d3_00351af8(0, gen_callee_066aec_00354e1c(), 1, 0x200);
  gen_callee_67055d_00351924(0, 0x200, 0x200);
  gen_callee_213146_00351820(0.059322912245988846f, -0.055937498807907104f);
  do
  {
    gen_callee_61e4ec_003517e0(0.30859375f, 0.027968749403953552f);
    entry4 = GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4);
    while (1)
    {
      handle = ((void *) entry3) + 3;
      entry3 = ((void *) entry3) + 1;
      gen_callee_1c0d3d_002f6170(entry4->f_68, handle, handle2, 0);
      if (1 < ((s32) (__INTPTR_TYPE__) entry3))
      {
        if ((handle3 != 0) && (((*handle3) & 0x40) != 0))
        {
          gen_callee_61d9f9_000963c0(GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4));
        }
        gen_callee_1d9429_00354960(0.0f, 1.0f);
        gen_callee_4f5ec6_00352a00(1);
        gen_callee_68b778_00352940();
        gen_callee_4f5ec6_00352a00(0);
        goto label_2;
      }
      if (entry3 == 0)
        break;
      gen_callee_61e4ec_003517e0(0.62890625f, 0.027968749403953552f);
      entry4 = GT_LOAD_P(GenObj_sg2_c5_00097ab0_tmp3, object->f_4);
    }

  }
  while (1);
}
