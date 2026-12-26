/* GT PSP EBOOT 0x0043f7f8 - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r8u_rest19_0043f7f8(GenObj_rest19_arg0_173972 *value, u32 *object2, u32 value3, GenObj_rest19_arg3_f1e2b9 *value4, GenObj_rest19_arg4_682b06 *object5, s32 value6)
{
  GenFrame_0043f7f8 frame;
  u8 index;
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
  u8 word11;
  u8 word12;
  u8 word13;
  u8 word14;
  u8 word15;
  u16 state;
  s16 *handle;
  s32 *handle2;
  GenObj_rest19_0043f7f8_ptr3 *entry;
  s32 offset;
  u32 word16;
  GenObj_rest19_0043f7f8_ptr4 *entry2;
  u16 *handle3;
  GenObj_rest19_0043f7f8_ptr6 *entry3;
  u32 state2;
  float fvalue;
  entry2 = (GenObj_rest19_0043f7f8_ptr4 *) GT_LOAD_P(void, object5->f_0_ptr);
  offset = value4->f_c;
  index = entry2->f_0;
  handle3 = (void *) (&entry2->f_1);
  object5->f_0 = (s32) R8U_A(handle3);
  if (0x48 < index)
    goto label_1;
  switch (index)
  {
    case 0:
      word16 = 0;
      break;

    case 2:
      state = *handle3;
      object5->f_0 = (s32) R8U_A(&entry2->f_3);
      gen_callee_af9571_002f6208(value, *object2, 1, state, value4);
      word16 = 1;
      break;

    case 3:
      index = (u8) (*handle3);
      entry2 = (void *) (&entry2->f_2);
      goto label_2;

    case 4:
      word = (u8) (*handle3);
      index = entry2->f_2;
      entry2 = (void *) (&entry2->f_3);
      goto label_3;

    case 5:
      state = *handle3;
      object5->f_0 = (s32) R8U_A(&entry2->f_3);
      state2 = (u32) entry2->f_3;
      object5->f_0 = (s32) R8U_A(&entry2->f_4);
      if (((s16) state) < 10000)
    {
      offset = GT_LOAD_FN(GenVfn_0043f7f8_1, GT_LOAD_P(GenVt_0043f7f8_obj1, ((GenObj_rest19_0043f7f8_obj1 *) GT_LOAD_P(void, value4->f_4))->f_0)->f_10)(GT_LOAD_P(void, value4->f_4), (s32) ((s16) state), 0, value4, value, gt_ptr_from_u32(value6));
      label_4:
      word15 = offset < ((s32) state2);

    }
    else
    {
      if (state == 10000)
      {
        if (gen_data_005432b0 == 1)
        {
          label_5:
          offset = 1;

        }
        else
          if (value6 == 5)
        {
          offset = 2;
        }
        else
        {
          offset = 0;
        }
        goto label_4;
      }
      if (state == 0x2711)
      {
        if ((value6 == 1) || (value6 == 4))
          goto label_5;
        if (value6 == 2)
        {
          offset = 2;
        }
        else
        {
          offset = 0;
        }
        goto label_4;
      }
      offset = 0;
      if ((state != 0x2712) || ((offset = 1, gen_data_00543268 == 0)))
        goto label_4;
      if (gen_data_00543264 != 1)
      {
        offset = 0;
        goto label_4;
      }
      offset = 2;
      word15 = 2 < state2;
    }
      if (!word15)
    {
      object5->f_0 = object5->f_0 + (state2 * 2);
      return 1;
    }
      entry3 = (GenObj_rest19_0043f7f8_ptr6 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object5->f_0_ptr)) + (offset * 2)));
      goto label_6;

    case 6:
      state = *handle3;
      object5->f_0 = (s32) (R8U_A((void *) entry2) + 2);
      GT_LOAD_FN(GenVfn_0043f7f8_1, GT_LOAD_P(GenVt_0043f7f8_obj1, ((GenObj_rest19_0043f7f8_obj1 *) GT_LOAD_P(void, value4->f_4))->f_0)->f_10)(GT_LOAD_P(void, value4->f_4), (u8) state, 0, value4, value, gt_ptr_from_u32(value6));
      word16 = 1;
      break;

    case 7:
      state = *handle3;
      object5->f_0 = (s32) (R8U_A((void *) entry2) + 3);
      GT_LOAD_FN(GenVfn_0043f7f8_1, GT_LOAD_P(GenVt_0043f7f8_obj1, ((GenObj_rest19_0043f7f8_obj1 *) GT_LOAD_P(void, value4->f_4))->f_0)->f_10)(GT_LOAD_P(void, value4->f_4), (s32) ((s16) state), 0, value4, value, gt_ptr_from_u32(value6));
      word16 = 1;
      break;

    case 8:
      fvalue = 0.0f;
      if (gen_u8_004dca0d != '\0')
    {
      if (GT_LOAD_P(void, value4->f_4) == 0)
      {
        index = entry2->f_4;
        label_7:
        frame.f_40 = (((((u32) index) * 0x1000000) + (((u32) entry2->f_3) * 0x10000)) + (((u32) entry2->f_2) * 0x100)) + ((u32) ((u8) (*handle3)));

        frame.f_3c = (((((u32) entry2->f_8) * 0x1000000) + (((u32) entry2->f_7) * 0x10000)) + (((u32) entry2->f_6) * 0x100)) + ((u32) entry2->f_5);
        frame.f_38 = (((((u32) entry2->f_c) * 0x1000000) + (((u32) entry2->f_b) * 0x10000)) + (((u32) entry2->f_a) * 0x100)) + ((u32) entry2->f_9);
        handle2 = &frame.f_40;
      }
      else
      {
        handle2 = (void *) GT_LOAD_FN(GenVfn_0043f7f8_2, GT_LOAD_P(GenVt_0043f7f8_obj1, ((GenObj_rest19_0043f7f8_obj1 *) GT_LOAD_P(void, value4->f_4))->f_0)->f_14)(GT_LOAD_P(void, value4->f_4), gt_ptr_from_u32(value3), 0, value4, value, gt_ptr_from_u32(value6), 0.0f);
        if (handle2 == 0)
        {
          index = entry2->f_4;
          goto label_7;
        }
      }
      index = entry2->f_10;
      word = entry2->f_f;
      word2 = entry2->f_e;
      word3 = entry2->f_d;
      fvalue = (float) gen_callee_25a96d_0035020c(handle2, gen_data_004dca08);
      handle3 = (void *) GT_LOAD_P(void, object5->f_0_ptr);
      fvalue = GenMulF(GenMulF(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) word3)), fvalue), 1000.0f);
    }
      handle3 = R8U_P(R8U_A((void *) handle3) + 16);
      object5->f_0 = (s32) R8U_A(handle3);
      if (GT_LOAD_P(void, value4->f_4) == 0)
    {
      offset = gen_callee_c91b6c_002f426c(fvalue);
    }
    else
    {
      offset = GT_LOAD_FN(GenVfn_0043f7f8_3, GT_LOAD_P(GenVt_0043f7f8_obj1, ((GenObj_rest19_0043f7f8_obj1 *) GT_LOAD_P(void, value4->f_4))->f_0)->f_18)(((GenObj_rest19_0043f7f8_obj1 *) GT_LOAD_P(void, value4->f_4)));
      handle3 = (void *) GT_LOAD_P(void, object5->f_0_ptr);
    }
      if (((s32) ((u32) ((u8) (*handle3)))) <= offset)
    {
      offset = ((u8) (*handle3)) - 1;
    }
      entry3 = (GenObj_rest19_0043f7f8_ptr6 *) R8U_P(R8U_P((((s32) R8U_A(handle3)) + (offset * 2)) + 1));
      label_6:
    object5->f_0 = (s32) R8U_A(entry3);

      label_8:
    word16 = 1;

      object5->f_0 = (s32) (R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry3) + entry3->f_0))) + 2);
      break;

    case 9:
      word16 = 1;
      object5->f_0 = (s32) (R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry2) + ((u8) (*handle3))))) + 2);
      break;

    case 10:
      word16 = 1;
      object5->f_0 = (s32) (R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry2) + ((s16) (*handle3))))) + 3);
      break;

    case 0xb:
      object5->f_0 = (s32) (R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry2) + (((u32) ((u8) (*handle3))) * 0xc)))) + 2);
      if ((value4->f_28 & 1) == 0)
    {
      offset = gen_callee_176412_003503b4((u32) (u8) (*handle3), R8U_P(R8U_A((void *) entry2) + 2));
      handle = (void *) GT_LOAD_P(void, object5->f_0_ptr);
      if (offset == 0)
      {
        object5->f_0 = (((s32) R8U_A(handle)) + (*handle)) + 2;
        return 1;
      }
    }
    else
    {
      handle = (void *) GT_LOAD_P(void, object5->f_0_ptr);
    }
      word16 = 1;
      object5->f_0 = (s32) (R8U_A(handle) + 1);
      break;

    case 0xd:
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 2);
      gen_callee_e45ff9_00352a00((u8) state);
      word16 = 1;
      break;

    case 0xe:
      gen_callee_c0c459_003529a0(((u32 *) gen_arru8_004d35c8)[index], value3);
      word16 = 1;
      break;

    case 0xf:
      gen_callee_9755fd_00352940();
      word16 = 1;
      break;

    case 0x10:
      gen_callee_223203_003528dc(handle3);
      word16 = 1;
      object5->f_0 = object5->f_0 + 0x40;
      break;

    case 0x11:
      gen_callee_f1e932_003525f8(handle3);
      word16 = 1;
      object5->f_0 = object5->f_0 + 0x40;
      break;

    case 0x12:
      state = *handle3;
      index = entry2->f_4;
      word = entry2->f_3;
      word2 = entry2->f_2;
      object5->f_0 = (s32) (R8U_A(entry2) + 5);
      word3 = entry2->f_8;
      word4 = entry2->f_7;
      word5 = entry2->f_6;
      word6 = entry2->f_5;
      object5->f_0 = (s32) (R8U_A(entry2) + 9);
      word7 = entry2->f_b;
      word8 = entry2->f_c;
      word9 = entry2->f_a;
      word10 = entry2->f_9;
      object5->f_0 = (s32) (R8U_A(entry2) + 0xd);
      gen_callee_634123_00352364(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word3) * 0x1000000) + (((u32) word4) * 0x10000)) + (((u32) word5) * 0x100)) + ((u32) word6)), gt_fpu_from_bits((((((u32) word8) * 0x1000000) + (((u32) word7) * 0x10000)) + (((u32) word9) * 0x100)) + ((u32) word10)));
      word16 = 1;
      break;

    case 0x13:
      state = *handle3;
      index = entry2->f_4;
      word = entry2->f_3;
      word2 = entry2->f_2;
      object5->f_0 = (s32) (R8U_A(entry2) + 5);
      word3 = entry2->f_8;
      word4 = entry2->f_7;
      word5 = entry2->f_6;
      word6 = entry2->f_5;
      object5->f_0 = (s32) (R8U_A(entry2) + 9);
      word7 = entry2->f_b;
      word8 = entry2->f_c;
      word9 = entry2->f_a;
      word10 = entry2->f_9;
      object5->f_0 = (s32) (R8U_A(entry2) + 0xd);
      gen_callee_f924be_003522e0(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word3) * 0x1000000) + (((u32) word4) * 0x10000)) + (((u32) word5) * 0x100)) + ((u32) word6)), gt_fpu_from_bits((((((u32) word8) * 0x1000000) + (((u32) word7) * 0x10000)) + (((u32) word9) * 0x100)) + ((u32) word10)));
      word16 = 1;
      break;

    case 0x14:
      state = *handle3;
      index = entry2->f_4;
      word = entry2->f_3;
      word2 = entry2->f_2;
      object5->f_0 = (s32) (R8U_A(entry2) + 5);
      word3 = entry2->f_8;
      word4 = entry2->f_7;
      word5 = entry2->f_6;
      word6 = entry2->f_5;
      object5->f_0 = (s32) (R8U_A(entry2) + 9);
      word7 = entry2->f_c;
      word8 = entry2->f_b;
      word9 = entry2->f_a;
      word10 = entry2->f_9;
      object5->f_0 = (s32) (R8U_A(entry2) + 0xd);
      word11 = entry2->f_f;
      word12 = entry2->f_10;
      word13 = entry2->f_e;
      word14 = entry2->f_d;
      object5->f_0 = (s32) (R8U_A(entry2) + 0x11);
      gen_callee_0fb129_00352250(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word3) * 0x1000000) + (((u32) word4) * 0x10000)) + (((u32) word5) * 0x100)) + ((u32) word6)), gt_fpu_from_bits((((((u32) word7) * 0x1000000) + (((u32) word8) * 0x10000)) + (((u32) word9) * 0x100)) + ((u32) word10)), gt_fpu_from_bits((((((u32) word12) * 0x1000000) + (((u32) word11) * 0x10000)) + (((u32) word13) * 0x100)) + ((u32) word14)));
      word16 = 1;
      break;

    case 0x15:
      index = entry2->f_4;
      word = entry2->f_3;
      word2 = entry2->f_2;
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 5);
      gen_callee_9eb529_00352128(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) ((u8) state))));
      word16 = 1;
      break;

    case 0x16:
      index = entry2->f_4;
      word = entry2->f_3;
      word2 = entry2->f_2;
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 5);
      gen_callee_1ad4db_0035206c(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) ((u8) state))));
      word16 = 1;
      break;

    case 0x17:
      index = entry2->f_4;
      word = entry2->f_3;
      word2 = entry2->f_2;
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 5);
      gen_callee_afddbe_00351fb0(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) ((u8) state))));
      word16 = 1;
      break;

    case 0x1a:

    case 0x22:
      word16 = 1;
      object5->f_0 = (s32) (R8U_A(entry2) + 2);
      break;

    case 0x1d:

    case 0x35:

    case 0x41:
      word16 = 1;
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      break;

    case 0x25:

    case 0x39:

    case 0x3a:
      word16 = 1;
      object5->f_0 = (s32) (R8U_A(entry2) + 9);
      break;

    case 0x2b:

    case 0x42:

    case 0x43:
      word16 = 1;
      object5->f_0 = (s32) (R8U_A(entry2) + 5);
      break;

    case 0x2d:
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      gen_callee_397c80_003525f8(offset + (((u32) state) * 4));
      word16 = 1;
      break;

    case 0x2e:
      entry = (GenObj_rest19_0043f7f8_ptr3 *) R8U_P(R8U_P(offset + (((u32) (*handle3)) * 4)));
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      gen_callee_634123_00352364(gt_fpu_from_bits(entry->f_0), gt_fpu_from_bits(entry->f_4), gt_fpu_from_bits(entry->f_8));
      word16 = 1;
      break;

    case 0x2f:
      entry = (GenObj_rest19_0043f7f8_ptr3 *) R8U_P(R8U_P(offset + (((u32) (*handle3)) * 4)));
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      gen_callee_f924be_003522e0(gt_fpu_from_bits(entry->f_0), gt_fpu_from_bits(entry->f_4), gt_fpu_from_bits(entry->f_8));
      word16 = 1;
      break;

    case 0x31:
      entry = (GenObj_rest19_0043f7f8_ptr3 *) R8U_P(R8U_P(offset + (((u32) (*handle3)) * 4)));
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      gen_callee_0fb129_00352250(gt_fpu_from_bits(entry->f_0), gt_fpu_from_bits(entry->f_4), gt_fpu_from_bits(entry->f_8), gt_fpu_from_bits(entry->f_c));
      word16 = 1;
      break;

    case 0x32:
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      gen_callee_9eb529_00352128(gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) state) * 4) + offset)))));
      word16 = 1;
      break;

    case 0x33:
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      gen_callee_1ad4db_0035206c(gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) state) * 4) + offset)))));
      word16 = 1;
      break;

    case 0x34:
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      gen_callee_afddbe_00351fb0(gt_fpu_from_bits(*((u32 *) R8U_P(R8U_P((((u32) state) * 4) + offset)))));
      word16 = 1;
      break;

    case 0x36:
      state = *handle3;
      object5->f_0 = (s32) (R8U_A(entry2) + 3);
      entry3 = R8U_P(R8U_A(entry2) + 4);
      offset = *((s32 *) R8U_P(R8U_P((((u32) state) * 4) + offset)));
      index = entry2->f_3;
      object5->f_0 = (s32) R8U_A(entry3);
      if ((((s32) ((u32) index)) <= offset) || (offset < 0))
    {
      object5->f_0 = (s32) (R8U_A(entry3) + (((u32) index) * 2));
      return 1;
    }
      entry3 = R8U_P(R8U_A(entry3) + (offset * 2));
      object5->f_0 = (s32) R8U_A(entry3);
      goto label_8;

    case 0x37:

    case 0x38:
      word16 = 1;
      object5->f_0 = (s32) (R8U_A(entry2) + 0x11);
      break;

    case 0x3b:
      index = (u8) (*handle3);
      entry2 = R8U_P(R8U_A(entry2) + 3);
      label_2:
    object5->f_0 = (s32) R8U_A(entry2);

      gen_callee_89a135_fix1bd51a_002f4624(R8U_P(R8U_A(GT_LOAD_P(void, value->f_38)) + (((u32) index) * 0x30)), *object2);
      word16 = 1;
      break;

    case 0x3c:
      index = entry2->f_2;
      word = (u8) (*handle3);
      entry2 = R8U_P(R8U_A(entry2) + 5);
      label_3:
    object5->f_0 = (s32) R8U_A(entry2);

      gen_callee_89a135_fix1bd51a_002f4624(R8U_P(R8U_A(GT_LOAD_P(void, value->f_38)) + (((u32) ((((u32) (((u32) index) & 255)) << 8) | (((u32) word) & 255))) * 0x30)), *object2);
      word16 = 1;
      break;

    case 0x3e:
      gen_callee_c0c459_003529a0(((u32 *) gen_arru8_004d35c8)[index], value3);
      word16 = 1;
      object5->f_0 = object5->f_0 + 2;
      break;

    case 0x44:
      state = *handle3;
      index = entry2->f_4;
      word = entry2->f_3;
      word2 = entry2->f_2;
      object5->f_0 = (s32) (R8U_A(entry2) + 5);
      word3 = entry2->f_8;
      word4 = entry2->f_7;
      word5 = entry2->f_6;
      word6 = entry2->f_5;
      object5->f_0 = (s32) (R8U_A(entry2) + 9);
      word7 = entry2->f_b;
      word8 = entry2->f_c;
      word9 = entry2->f_a;
      word10 = entry2->f_9;
      object5->f_0 = (s32) (R8U_A(entry2) + 0xd);
      gen_callee_634123_00352364(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) ((u8) state))), gt_fpu_from_bits((((((u32) word3) * 0x1000000) + (((u32) word4) * 0x10000)) + (((u32) word5) * 0x100)) + ((u32) word6)), gt_fpu_from_bits((((((u32) word8) * 0x1000000) + (((u32) word7) * 0x10000)) + (((u32) word9) * 0x100)) + ((u32) word10)));
      entry2 = (GenObj_rest19_0043f7f8_ptr4 *) GT_LOAD_P(void, object5->f_0_ptr);
      index = entry2->f_3;
      word = entry2->f_2;
      word2 = entry2->f_1;
      word3 = entry2->f_0;
      object5->f_0 = (s32) (R8U_A(entry2) + 4);
      word4 = entry2->f_7;
      word5 = entry2->f_6;
      word6 = entry2->f_5;
      word7 = entry2->f_4;
      object5->f_0 = (s32) (R8U_A(entry2) + 8);
      word8 = entry2->f_a;
      word9 = entry2->f_b;
      word10 = entry2->f_9;
      word11 = entry2->f_8;
      object5->f_0 = (s32) (R8U_A(entry2) + 0xc);
      gen_callee_f924be_003522e0(gt_fpu_from_bits((((((u32) index) * 0x1000000) + (((u32) word) * 0x10000)) + (((u32) word2) * 0x100)) + ((u32) word3)), gt_fpu_from_bits((((((u32) word4) * 0x1000000) + (((u32) word5) * 0x10000)) + (((u32) word6) * 0x100)) + ((u32) word7)), gt_fpu_from_bits((((((u32) word9) * 0x1000000) + (((u32) word8) * 0x10000)) + (((u32) word10) * 0x100)) + ((u32) word11)));
      word16 = 1;
      break;

    case 0x45:
      object5->f_0 = (s32) (R8U_A(entry2) + 2);

    default:
      label_1:
    word16 = 1;

      break;

    case 0x48:
      word16 = 1;
      object5->f_0 = (s32) (R8U_A(entry2) + 4);

  }

  return word16;
}
