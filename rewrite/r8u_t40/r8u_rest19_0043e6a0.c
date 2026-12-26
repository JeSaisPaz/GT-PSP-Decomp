/* GT PSP EBOOT 0x0043e6a0 - leaf helper */
#include "r8u_t40.h"
#include "../include/gt_fpu.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r8u_rest19_0043e6a0(u32 value, GenObj_rest19_arg1_37cbde *value2, u32 value3, GenObj_rest19_arg3_22ea72 *value4, GenObj_rest19_arg4_682b06 *object5, s32 value6)
{
  GenFrame_0043e6a0 frame;
  u8 result;
  u8 word;
  u8 word2;
  u8 word3;
  u8 word4;
  u8 word5;
  u8 word6;
  u8 word7;
  u8 word8;
  u8 word9;
  u8 word10;
  u8 result2;
  u8 word11;
  u8 word12;
  u8 word13;
  u8 offset;
  u8 word14;
  u8 word15;
  u16 word16;
  u16 word17;
  u16 word18;
  u16 state;
  s16 *handle;
  GenObj_rest19_0043e6a0_ptr2 *entry;
  GenObj_rest19_0043e6a0_ptr3 *entry2;
  GenObj_rest19_0043e6a0_ptr4 *entry3;
  u32 state2;
  u32 result3;
  s32 offset2;
  GenObj_rest19_0043e6a0_ptr5 *entry4;
  u16 *handle2;
  u8 *handle3;
  float fvalue;
  entry4 = (GenObj_rest19_0043e6a0_ptr5 *) GT_LOAD_P(void, object5->f_0_ptr);
  offset2 = value4->f_c;
  result = entry4->f_0;
  handle2 = (u16 *) R8U_P(R8U_P(R8U_A((void *) entry4) + 1));
  object5->f_0 = (s32) R8U_A(handle2);
  switch (result)
  {
    case 0:
      result3 = 0;
      break;

    default:
      result3 = 1;
      break;

    case 2:
      state = *handle2;
      object5->f_0 = (s32) R8U_A(&entry4->f_3);
      gen_callee_c5226c_002f6170(value, state, value4, 0);
      result3 = 1;
      break;

    case 3:
      state = *handle2;
      object5->f_0 = (s32) R8U_A(&entry4->f_2);
      gen_callee_35baed_002f4bb4(value, (u8) state);
      result3 = 1;
      break;

    case 4:
      offset = (u8) (*handle2);
      result = entry4->f_2;
      entry4 = (void *) (&entry4->f_3);
      goto label_1;

    case 5:
      state = *handle2;
      object5->f_0 = (s32) R8U_A(&entry4->f_3);
      state2 = (u32) ((u8) entry4->f_3_u8);
      object5->f_0 = (s32) R8U_A(&entry4->f_4);
      if (((s16) state) < 10000)
    {
      offset2 = GT_LOAD_FN(GenVfn_0043e6a0_1, GT_LOAD_P(GenVt_0043e6a0_obj1, ((GenObj_rest19_0043e6a0_obj1 *) GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4))->f_0)->f_10)(GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4), (s32) ((s16) state), gt_ptr_from_u32(value3), gt_ptr_from_u32(value), object5, gt_ptr_from_u32(value6));
      label_2:
      word15 = offset2 < ((s32) state2);

    }
    else
    {
      if (state == 10000)
      {
        if (gen_data_005432b0 == 1)
        {
          label_3:
          offset2 = 1;

        }
        else
          if (value6 == 5)
        {
          offset2 = 2;
        }
        else
        {
          offset2 = 0;
        }
        goto label_2;
      }
      if (state == 0x2711)
      {
        if ((value6 == 1) || (value6 == 4))
          goto label_3;
        if (value6 == 2)
        {
          offset2 = 2;
        }
        else
        {
          offset2 = 0;
        }
        goto label_2;
      }
      offset2 = 0;
      if ((state != 0x2712) || ((offset2 = 1, gen_data_00543268 == 0)))
        goto label_2;
      if (gen_data_00543264 != 1)
      {
        offset2 = 0;
        goto label_2;
      }
      offset2 = 2;
      word15 = 2 < state2;
    }
      if (!word15)
    {
      object5->f_0 = object5->f_0 + (state2 * 2);
      return 1;
    }
      entry = (GenObj_rest19_0043e6a0_ptr2 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object5->f_0_ptr)) + (offset2 * 2)));
      goto label_4;

    case 6:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A((void *) entry4) + 2);
      GT_LOAD_FN(GenVfn_0043e6a0_1, GT_LOAD_P(GenVt_0043e6a0_obj1, ((GenObj_rest19_0043e6a0_obj1 *) GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4))->f_0)->f_10)(GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4), (u8) state, gt_ptr_from_u32(value3), gt_ptr_from_u32(value), object5, gt_ptr_from_u32(value6));
      result3 = 1;
      break;

    case 7:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A((void *) entry4) + 3);
      GT_LOAD_FN(GenVfn_0043e6a0_1, GT_LOAD_P(GenVt_0043e6a0_obj1, ((GenObj_rest19_0043e6a0_obj1 *) GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4))->f_0)->f_10)(GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4), (s32) ((s16) state), gt_ptr_from_u32(value3), gt_ptr_from_u32(value), object5, gt_ptr_from_u32(value6));
      result3 = 1;
      break;

    case 8:
      fvalue = 0.0f;
      if (gen_u8_004dca0d != '\0')
    {
      entry3 = GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4);
      if (entry3 == 0)
      {
        offset = entry4->f_4;
        label_5:
        frame.f_40 = (((((u32) offset) * 0x1000000) + (((u32) ((u8) entry4->f_3_u8)) * 0x10000)) + (((u32) ((u8) entry4->f_2)) * 0x100)) + ((u32) ((u8) (*handle2)));

        frame.f_3c = (((((u32) ((u8) entry4->f_8)) * 0x1000000) + (((u32) ((u8) entry4->f_7_u8)) * 0x10000)) + (((u32) ((u8) entry4->f_6)) * 0x100)) + ((u32) ((u8) entry4->f_5_u8));
        frame.f_38 = (((((u32) ((u8) entry4->f_c)) * 0x1000000) + (((u32) ((u8) entry4->f_b)) * 0x10000)) + (((u32) ((u8) entry4->f_a)) * 0x100)) + ((u32) ((u8) entry4->f_9));
        entry3 = (void *) (&frame.f_40);
      }
      else
      {
        entry3 = (GenObj_rest19_0043e6a0_ptr4 *) GT_LOAD_FN(GenVfn_0043e6a0_3, GT_LOAD_P(GenVt_0043e6a0_ptr4, entry3->f_0)->f_14)(entry3, value3);
        if (entry3 == 0)
        {
          offset = entry4->f_4;
          goto label_5;
        }
      }
      offset = entry4->f_10;
      word14 = entry4->f_f;
      word = entry4->f_e;
      word2 = entry4->f_d;
      fvalue = (float) gen_callee_25a96d_0035020c(entry3, gen_data_004dca08);
      handle2 = (void *) GT_LOAD_P(void, object5->f_0_ptr);
      fvalue = GenMulF(GenMulF(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) word2)), fvalue), 1000.0f);
    }
      handle2 = R8U_P(R8U_A((void *) handle2) + 16);
      object5->f_0 = (s32) R8U_A(handle2);
      if (GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4) == 0)
    {
      offset2 = gen_callee_c91b6c_002f426c(fvalue);
    }
    else
    {
      offset2 = GT_LOAD_FN(GenVfn_0043e6a0_2, GT_LOAD_P(GenVt_0043e6a0_obj1, ((GenObj_rest19_0043e6a0_obj1 *) GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4))->f_0)->f_18)(((GenObj_rest19_0043e6a0_obj1 *) GT_LOAD_P(GenObj_rest19_0043e6a0_ptr4, value4->f_4)));
      handle2 = (void *) GT_LOAD_P(void, object5->f_0_ptr);
    }
      if (((s32) ((u32) ((u8) (*handle2)))) <= offset2)
    {
      offset2 = ((u8) (*handle2)) - 1;
    }
      entry = (GenObj_rest19_0043e6a0_ptr2 *) R8U_P(R8U_P((((s32) R8U_A(handle2)) + (offset2 * 2)) + 1));
      label_4:
    object5->f_0 = (s32) R8U_A(entry);

      label_6:
    result3 = 1;

      object5->f_0 = (s32) (R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry) + entry->f_0))) + 2);
      break;

    case 9:
      result3 = 1;
      object5->f_0 = (s32) (R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry4) + ((u8) (*handle2))))) + 2);
      break;

    case 10:
      result3 = 1;
      object5->f_0 = (s32) (R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry4) + ((s16) (*handle2))))) + 3);
      break;

    case 0xb:
      object5->f_0 = (s32) (R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry4) + (((u32) ((u8) (*handle2))) * 0xc)))) + 2);
      if ((value4->f_28 & 1) == 0)
    {
      offset2 = gen_callee_176412_003503b4((u32) (u8) (*handle2), R8U_P(R8U_A((void *) entry4) + 2));
      handle = (void *) GT_LOAD_P(void, object5->f_0_ptr);
      if (offset2 == 0)
      {
        object5->f_0 = (((s32) R8U_A(handle)) + (*handle)) + 2;
        return 1;
      }
    }
    else
    {
      handle = (void *) GT_LOAD_P(void, object5->f_0_ptr);
    }
      result3 = 1;
      object5->f_0 = (s32) (R8U_A(handle) + 1);
      break;

    case 0xd:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      gen_callee_e45ff9_00352a00((u8) state);
      result3 = 1;
      break;

    case 0xe:
      gen_callee_78ccff_003529a0();
      result3 = 1;
      break;

    case 0xf:
      gen_callee_9755fd_00352940();
      result3 = 1;
      break;

    case 0x10:
      gen_callee_223203_003528dc(handle2);
      result3 = 1;
      object5->f_0 = object5->f_0 + 0x40;
      break;

    case 0x11:
      gen_callee_f1e932_003525f8(handle2);
      result3 = 1;
      object5->f_0 = object5->f_0 + 0x40;
      break;

    case 0x12:
      state = *handle2;
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      word2 = entry4->f_8;
      word3 = entry4->f_7_u8;
      word4 = entry4->f_6;
      word5 = entry4->f_5_u8;
      object5->f_0 = (s32) (R8U_A(entry4) + 9);
      word6 = entry4->f_b;
      word7 = entry4->f_c;
      word8 = entry4->f_a;
      word9 = entry4->f_9;
      object5->f_0 = (s32) (R8U_A(entry4) + 0xd);
      gen_callee_634123_00352364(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word2) * 0x1000000) + (((u32) word3) * 0x10000)) + (((u32) word4) * 0x100)) + ((u32) word5)), gt_fpu_from_bits((((((u32) word7) * 0x1000000) + (((u32) word6) * 0x10000)) + (((u32) word8) * 0x100)) + ((u32) word9)));
      result3 = 1;
      break;

    case 0x13:
      state = *handle2;
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      word2 = entry4->f_8;
      word3 = entry4->f_7_u8;
      word4 = entry4->f_6;
      word5 = entry4->f_5_u8;
      object5->f_0 = (s32) (R8U_A(entry4) + 9);
      word6 = entry4->f_b;
      word7 = entry4->f_c;
      word8 = entry4->f_a;
      word9 = entry4->f_9;
      object5->f_0 = (s32) (R8U_A(entry4) + 0xd);
      gen_callee_f924be_003522e0(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word2) * 0x1000000) + (((u32) word3) * 0x10000)) + (((u32) word4) * 0x100)) + ((u32) word5)), gt_fpu_from_bits((((((u32) word7) * 0x1000000) + (((u32) word6) * 0x10000)) + (((u32) word8) * 0x100)) + ((u32) word9)));
      result3 = 1;
      break;

    case 0x14:
      state = *handle2;
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      word2 = entry4->f_8;
      word3 = entry4->f_7_u8;
      word4 = entry4->f_6;
      word5 = entry4->f_5_u8;
      object5->f_0 = (s32) (R8U_A(entry4) + 9);
      word6 = entry4->f_c;
      word7 = entry4->f_b;
      word8 = entry4->f_a;
      word9 = entry4->f_9;
      object5->f_0 = (s32) (R8U_A(entry4) + 0xd);
      word10 = entry4->f_f;
      word11 = entry4->f_10;
      word12 = entry4->f_e;
      word13 = entry4->f_d;
      object5->f_0 = (s32) (R8U_A(entry4) + 0x11);
      gen_callee_0fb129_00352250(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word2) * 0x1000000) + (((u32) word3) * 0x10000)) + (((u32) word4) * 0x100)) + ((u32) word5)), gt_fpu_from_bits((((((u32) word6) * 0x1000000) + (((u32) word7) * 0x10000)) + (((u32) word8) * 0x100)) + ((u32) word9)), gt_fpu_from_bits((((((u32) word11) * 0x1000000) + (((u32) word10) * 0x10000)) + (((u32) word12) * 0x100)) + ((u32) word13)));
      result3 = 1;
      break;

    case 0x15:
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      gen_callee_9eb529_00352128(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))));
      result3 = 1;
      break;

    case 0x16:
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      gen_callee_1ad4db_0035206c(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))));
      result3 = 1;
      break;

    case 0x17:
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      gen_callee_afddbe_00351fb0(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))));
      result3 = 1;
      break;

    case 0x18:
      gen_callee_3ea672_00354874(0x70);
      result3 = 1;
      break;

    case 0x19:
      gen_callee_b34635_00350fb8(0x70);
      result3 = 1;
      break;

    case 0x1a:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      gen_callee_dcdfe1_003547a8((u8) state);
      result3 = 1;
      break;

    case 0x1b:
      gen_callee_3ea672_00354874(0x6f);
      result3 = 1;
      break;

    case 0x1c:
      gen_callee_b34635_00350fb8(0x6f);
      result3 = 1;
      break;

    case 0x1d:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      offset = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      gen_callee_c954ae_0035477c(GenDivF((float) offset, 255.0f), (u8) state);
      result3 = 1;
      break;

    case 0x22:
      state2 = (u32) ((u8) (*handle2));
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      gen_callee_637e78_00354ad0(state2 & 1, (state2 & 3) >> 1, (state2 & 7) >> 2, (state2 & 0xf) >> 3);
      result3 = 1;
      break;

    case 0x23:
      gen_callee_609c95_00354a74(0);
      result3 = 1;
      break;

    case 0x24:
      gen_callee_609c95_00354a74(1);
      result3 = 1;
      break;

    case 0x25:

    case 0x3a:
      result3 = 1;
      object5->f_0 = (s32) (R8U_A(entry4) + 9);
      break;

    case 0x26:
      gen_callee_3ea672_00354874(0x6a);
      result3 = 1;
      break;

    case 0x27:
      gen_callee_b34635_00350fb8(0x6a);
      result3 = 1;
      break;

    case 0x28:
      gen_callee_8cd5d9_003547d0(2);
      result3 = 1;
      break;

    case 0x29:
      gen_callee_8cd5d9_003547d0(1);
      result3 = 1;
      break;

    case 0x2a:
      offset2 = gen_callee_64de08_003547ec();
      result3 = 2;
      if (offset2 != 1)
    {
      result3 = 1;
    }
      gen_callee_8cd5d9_003547d0(result3);
      result3 = 1;
      break;

    case 0x2b:
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      gen_callee_5f8696_0034f844(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))));
      result3 = 1;
      break;

    case 0x2c:
      if (value2->f_8 == '\0')
    {
      value2->f_8_u8 = 1;
      gen_callee_272e87_002f56c0(value, 2, value3, value4);
      result3 = 1;
    }
    else
    {
      result3 = 1;
    }
      break;

    case 0x2d:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      gen_callee_397c80_003525f8(offset2 + (((u32) state) * 4));
      result3 = 1;
      break;

    case 0x2e:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      entry2 = (GenObj_rest19_0043e6a0_ptr3 *) R8U_P(R8U_P(offset2 + (((u32) state) * 4)));
      gen_callee_634123_00352364(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8));
      result3 = 1;
      break;

    case 0x2f:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      entry2 = (GenObj_rest19_0043e6a0_ptr3 *) R8U_P(R8U_P(offset2 + (((u32) state) * 4)));
      gen_callee_f924be_003522e0(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8));
      result3 = 1;
      break;

    case 0x31:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      entry2 = (GenObj_rest19_0043e6a0_ptr3 *) R8U_P(R8U_P(offset2 + (((u32) state) * 4)));
      gen_callee_0fb129_00352250(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8), gt_fpu_from_bits(entry2->f_c));
      result3 = 1;
      break;

    case 0x32:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      gen_callee_9eb529_00352128(gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) state) * 4) + offset2)))));
      result3 = 1;
      break;

    case 0x33:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      gen_callee_1ad4db_0035206c(gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) state) * 4) + offset2)))));
      result3 = 1;
      break;

    case 0x34:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      gen_callee_afddbe_00351fb0(gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) state) * 4) + offset2)))));
      result3 = 1;
      break;

    case 0x35:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      gen_callee_5f8696_0034f844(*((float *) R8U_P(R8U_P((((u32) state) * 4) + offset2))));
      result3 = 1;
      break;

    case 0x36:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      handle3 = R8U_P(R8U_A(entry4) + 4);
      offset2 = *((s32 *) R8U_P(R8U_P((((u32) state) * 4) + offset2)));
      offset = entry4->f_3_u8;
      object5->f_0 = (s32) R8U_A(handle3);
      if ((((s32) ((u32) offset)) <= offset2) || (offset2 < 0))
    {
      object5->f_0 = (s32) (R8U_A(handle3) + (((u32) offset) * 2));
      return 1;
    }
      entry = R8U_P(R8U_A(handle3) + (offset2 * 2));
      object5->f_0 = (s32) R8U_A(entry);
      goto label_6;

    case 0x37:
      state = *handle2;
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      word2 = entry4->f_8;
      word3 = entry4->f_7_u8;
      word4 = entry4->f_6;
      word5 = entry4->f_5_u8;
      object5->f_0 = (s32) (R8U_A(entry4) + 9);
      word6 = entry4->f_c;
      word7 = entry4->f_b;
      word8 = entry4->f_a;
      word9 = entry4->f_9;
      object5->f_0 = (s32) (R8U_A(entry4) + 0xd);
      word10 = entry4->f_f;
      word11 = entry4->f_10;
      word12 = entry4->f_e;
      word13 = entry4->f_d;
      object5->f_0 = (s32) (R8U_A(entry4) + 0x11);
      gen_callee_f2b9bf_0034ee00(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word2) * 0x1000000) + (((u32) word3) * 0x10000)) + (((u32) word4) * 0x100)) + ((u32) word5)), gt_fpu_from_bits((((((u32) word6) * 0x1000000) + (((u32) word7) * 0x10000)) + (((u32) word8) * 0x100)) + ((u32) word9)), gt_fpu_from_bits((((((u32) word11) * 0x1000000) + (((u32) word10) * 0x10000)) + (((u32) word12) * 0x100)) + ((u32) word13)));
      result3 = 1;
      break;

    case 0x38:
      result3 = 1;
      object5->f_0 = (s32) (R8U_A(entry4) + 0x11);
      break;

    case 0x39:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      word16 = entry4->f_3;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      word18 = entry4->f_5;
      object5->f_0 = (s32) (R8U_A(entry4) + 7);
      word17 = entry4->f_7;
      object5->f_0 = (s32) (R8U_A(entry4) + 9);
      gen_callee_f2b9bf_0034ee00(gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) state) * 4) + offset2)))), gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) word16) * 4) + offset2)))), gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) word18) * 4) + offset2)))), gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) word17) * 4) + offset2)))));
      result3 = 1;
      break;

    case 0x3b:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      gen_callee_35baed_002f4bb4(value, (u8) state);
      result3 = 1;
      break;

    case 0x3c:
      result = entry4->f_2;
      offset = (u8) (*handle2);
      entry4 = R8U_P(R8U_A(entry4) + 5);
      label_1:
    object5->f_0 = (s32) R8U_A(entry4);

      gen_callee_35baed_002f4bb4(value, (((u32) (((u32) result) & 255)) << 8) | (((u32) offset) & 255));
      result3 = 1;
      break;

    case 0x3d:
      gen_callee_03de71_00353074(0);
      result3 = 1;
      break;

    case 0x3e:
      gen_callee_78ccff_003529a0();
      result3 = 1;
      object5->f_0 = object5->f_0 + 2;
      break;

    case 0x41:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      offset = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      gen_callee_c93d7e_003544d0(offset + 0x400, (((u8) state) & 0xf) + 0x200, ((u8) (((u8) state) >> 4)) + 0x200);
      result3 = 1;
      break;

    case 0x42:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      result = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      result2 = entry4->f_3_u8;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      gen_callee_1cc5a8_003544f4((u8) state, result, result2);
      result3 = 1;
      break;

    case 0x43:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      result = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      result2 = entry4->f_3_u8;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      gen_callee_c3e0a7_003543fc((u8) state, result, result2);
      result3 = 1;
      break;

    case 0x44:
      state = *handle2;
      offset = entry4->f_4;
      word14 = entry4->f_3_u8;
      word = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 5);
      word2 = entry4->f_8;
      word3 = entry4->f_7_u8;
      word4 = entry4->f_6;
      word5 = entry4->f_5_u8;
      object5->f_0 = (s32) (R8U_A(entry4) + 9);
      word6 = entry4->f_b;
      word7 = entry4->f_c;
      word8 = entry4->f_a;
      word9 = entry4->f_9;
      object5->f_0 = (s32) (R8U_A(entry4) + 0xd);
      gen_callee_634123_00352364(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word2) * 0x1000000) + (((u32) word3) * 0x10000)) + (((u32) word4) * 0x100)) + ((u32) word5)), gt_fpu_from_bits((((((u32) word7) * 0x1000000) + (((u32) word6) * 0x10000)) + (((u32) word8) * 0x100)) + ((u32) word9)));
      entry = (GenObj_rest19_0043e6a0_ptr2 *) GT_LOAD_P(void, object5->f_0_ptr);
      offset = entry->f_3;
      word14 = entry->f_2;
      word = entry->f_1;
      word2 = entry->f_0_u8;
      object5->f_0 = (s32) (R8U_A(entry) + 4);
      word3 = entry->f_7;
      word4 = entry->f_6;
      word5 = entry->f_5;
      word6 = entry->f_4;
      object5->f_0 = (s32) (R8U_A(entry) + 8);
      word7 = entry->f_a;
      word8 = entry->f_b;
      word9 = entry->f_9;
      word10 = entry->f_8;
      object5->f_0 = (s32) (R8U_A(entry) + 0xc);
      gen_callee_f924be_003522e0(gt_fpu_from_bits((((((u32) offset) * 0x1000000) + (((u32) word14) * 0x10000)) + (((u32) word) * 0x100)) + ((u32) word2)), gt_fpu_from_bits((((((u32) word3) * 0x1000000) + (((u32) word4) * 0x10000)) + (((u32) word5) * 0x100)) + ((u32) word6)), gt_fpu_from_bits((((((u32) word8) * 0x1000000) + (((u32) word7) * 0x10000)) + (((u32) word9) * 0x100)) + ((u32) word10)));
      result3 = 1;
      break;

    case 0x45:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      gen_callee_512731_002f3cc4((u8) state);
      result3 = 1;
      break;

    case 0x48:
      state = *handle2;
      object5->f_0 = (s32) (R8U_A(entry4) + 2);
      offset = entry4->f_2;
      object5->f_0 = (s32) (R8U_A(entry4) + 3);
      word14 = entry4->f_3_u8;
      object5->f_0 = (s32) (R8U_A(entry4) + 4);
      gen_callee_f47e06_002f3e0c(GenMulF((float) ((u8) state), 0.003921569f), GenMulF((float) offset, 0.003921569f), GenMulF((float) word14, 0.003921569f));
      result3 = 1;

  }

  return result3;
}
