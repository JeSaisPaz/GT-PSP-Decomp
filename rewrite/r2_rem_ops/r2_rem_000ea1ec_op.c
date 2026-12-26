/* GT PSP EBOOT 0x000ea1ec - leaf helper */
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
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000ea1ec_op(GenObj_rem_arg0_351d41 *value)
{
  GenFrame_000ea1ec frame;
  u8 offset;
  s16 word;
  u8 word2;
  s8 *handle;
  void *handle2;
  GenObj_rem_000ea1ec_tmp2 *entry;
  s16 *handle3;
  u32 word3;
  GenObj_rem_000ea1ec_tmp4 *entry2;
  u32 word4;
  GenObj_rem_000ea1ec_ptr3 *entry3;
  GenObj_rem_000ea1ec_ptr4 *entry4;
  GenObj_rem_000ea1ec_ptr5 *entry5;
  GenObj_rem_000ea1ec_ptr3 *entry6;
  GenObj_rem_000ea1ec_tmp6 *entry7;
  GenObj_rem_000ea1ec_ptr7 *entry8;
  s32 offset2;
  s32 *handle4;
  GenObj_rem_000ea1ec_ptr4 *entry9;
  s32 state;
  s32 state2;
  s32 b0_idx;
  void *handle5;
  entry = (void *) GT_LOAD_P(GenObj_rem_000ea1ec_tmp4, value->f_11c);
  if (entry == 0)
  {
    return;
  }
  if (((value->f_548 != (-1)) && (value->f_548 == value->f_54c)) && (entry->f_19 != entry->f_18))
  {
    b0_idx = GT_LOAD_FN(GenFp_000ea1ec_b0, value->f_b0)(value->f_bc);
    gen_callee_a875ed_003304e0(((void *) value) + 0xc4);
    entry2 = GT_LOAD_P(GenObj_rem_000ea1ec_tmp4, value->f_11c);
    offset = entry2->f_18;
    *((u16 *) (void *) (((u8 *) entry2) + (b0_idx * 2))) = *((u16 *) (void *) ((((u8 *) entry2) + (((u32) offset) * 2)) + 0x10));
    entry2->f_18 = (offset + 1) & 3;
    gen_callee_bdf83c_0033057c(((void *) value) + 0xc4);
  }
  handle4 = ((void *) value) + 0x4e8;
  if (((value->f_4ec == value->f_4f0) || ((*handle4) != 0)) || ((*handle4 = 1, (*((s32 *) ((((u8 *)(((void *) value) + (value->f_4ec * 0x28))) + (0x28))))) == 0)))
    goto label_1;
  state2 = gen_callee_e33902_0033053c(gen_arru8_005433e8);
  entry2 = 0;
  if (state2 == 0)
    goto label_1;
  GT_STORE_P(frame.f_40 , 0);
  entry = ((GenObj_rem_000ea1ec_tmp2 *)(void *)(((u8 *)(value)) + ((value->f_4ec * 0x28))));
  entry8 = GT_LOAD_P(GenObj_rem_000ea1ec_ptr7, entry->f_4);
  entry9 = (void *) (((GenObj_rem_000ea1ec_tmp2 *)(void *)(((u8 *)(entry)) + (4))));
  if (entry8 != 0)
  {
    GT_STORE_P(frame.f_40 , GT_LOAD_FN(GenVfn_000ea1ec_1, GT_LOAD_P(GenVt_000ea1ec_obj1, ((GenObj_rem_000ea1ec_obj1 *) GT_LOAD_P(GenObj_rem_000ea1ec_tmp4, value->f_538))->f_0)->f_70)(GT_LOAD_P(GenObj_rem_000ea1ec_tmp4, value->f_538), entry8->f_8));
    entry2 = GT_LOAD_FN(GenVfn_000ea1ec_1, GT_LOAD_P(GenVt_000ea1ec_obj1, ((GenObj_rem_000ea1ec_obj1 *) GT_LOAD_P(GenObj_rem_000ea1ec_tmp4, value->f_538))->f_0)->f_70)(GT_LOAD_P(GenObj_rem_000ea1ec_tmp4, value->f_538), entry8->f_c);
  }
  gen_callee_bdf83c_0033057c(gen_arru8_005433e8);
  offset2 = entry->f_8;
  state = GenSrem(value->f_4ec + 1, 4);
  if (offset2 == 0)
  {
    handle3 = (void *) GT_LOAD_P(GenObj_rem_000ea1ec_tmp4, value->f_11c);
    offset2 = 0;
    word = *handle3;
    while (1)
    {
      handle3 = ((s16 *)(void *)(((u8 *)(handle3)) + (2)));
      if ((value->f_54c == ((s32) word)) && (*((s8 *) ((u8 *) value + 0x4b8 + offset2)) == '\0'))
      {
        word2 = 0;
        if (offset2 != (-1))
        {
          if (entry8 != 0)
          {
            entry8->f_0 = (s8) offset2;
          }
          word2 = 1;
          *((u8 *) ((u8 *) value + 0x4b8 + offset2)) = 1;
        }
        goto label_2;
      }
      offset2 = offset2 + 1;
      if (offset2 == 4)
        break;
      word = *handle3;
    }

    word2 = 0;
    label_2:
    if (entry8 != 0)
    {
      if (!word2)
      {
        label_3:
        if (state != value->f_4f0)
        {
          if (entry->f_24 == 0)
          {
            entry2 = ((GenObj_rem_000ea1ec_tmp4 *)(void *)(((u8 *)(value)) + ((state * 0x28))));
            entry4 = (void *) (((GenObj_rem_000ea1ec_tmp4 *)(void *)(((u8 *)(entry2)) + (4))));
            entry5 = (void *) frame.f_70;
            do
            {
              entry6 = (void *) entry5;
              entry3 = (void *) entry4;
              handle2 = GT_LOAD_P(void, entry3->f_4);
              word3 = entry3->f_8;
              word4 = entry3->f_c;
              entry6->f_0 = entry3->f_0;
              entry4 = (void *) ((u8 *) entry3 + 16);
              GT_STORE_P(entry6->f_4_ptr1 , handle2);
              entry6->f_8 = word3;
              entry6->f_c = word4;
              entry5 = (void *) ((u8 *) entry6 + 16);
            }
            while (((void *) entry4) != ((void *) (((GenObj_rem_000ea1ec_tmp4 *)(void *)(((u8 *)(entry2)) + (0x24))))));
            handle2 = GT_LOAD_P(void, entry4->f_0);
            entry6->f_14 = entry3->f_14;
            GT_STORE_P(entry6->f_10_ptr1 , handle2);
            entry4 = (void *) ((u8 *) value + state * 0x28 + 4);
            do
            {
              entry3 = (void *) entry4;
              entry5 = (void *) entry9;
              handle2 = GT_LOAD_P(void, entry5->f_4);
              word3 = entry5->f_8;
              word4 = entry5->f_c;
              entry3->f_0 = entry5->f_0;
              entry9 = (void *) ((u8 *) entry5 + 16);
              GT_STORE_P(entry3->f_4_ptr1 , handle2);
              entry3->f_8 = word3;
              entry3->f_c = word4;
              entry4 = (void *) ((u8 *) entry3 + 16);
            }
            while (((void *) entry9) != ((void *) ((u8 *) entry + 0x24)));
            handle2 = GT_LOAD_P(void, entry9->f_0);
            entry3->f_14 = entry5->f_14;
            GT_STORE_P(entry3->f_10_ptr1 , handle2);
            frame.f_70[8] = 0x3c;
            entry9 = (void *) frame.f_70;
            entry4 = (void *) ((u8 *) value + value->f_4ec * 0x28 + 4);
            do
            {
              entry3 = (void *) entry4;
              entry5 = (void *) entry9;
              handle2 = GT_LOAD_P(void, entry5->f_4);
              word3 = entry5->f_8;
              word4 = entry5->f_c;
              entry3->f_0 = entry5->f_0;
              entry9 = (void *) ((u8 *) entry5 + 16);
              GT_STORE_P(entry3->f_4_ptr1 , handle2);
              entry3->f_8 = word3;
              entry3->f_c = word4;
              entry4 = (void *) ((u8 *) entry3 + 16);
            }
            while (((void *) entry9) != ((void *) (frame.f_70 + 8)));
            handle2 = GT_LOAD_P(void, entry9->f_0);
            entry3->f_14 = entry5->f_14;
            GT_STORE_P(entry3->f_10_ptr1 , handle2);
          }
          else
          {
            entry->f_24 = entry->f_24 + (-1);
          }
        }

        goto label_1;
      }
      offset2 = entry->f_8;
      handle = GT_LOAD_P(void, entry9->f_0);
      goto label_4;
    }

    entry->f_28 = 0;
  }
  else
  {
    word2 = 0;
    if (((entry8 == 0) || (entry2 == 0)) || (GT_LOAD_P(void, frame.f_40) == 0))
      goto label_2;
    if (entry8->f_0 == (-1))
      goto label_3;
    handle = GT_LOAD_P(void, entry9->f_0);
    label_4:
    handle5 = gen_callee_636d41_000eae98(value->f_118, (s32) (*handle));

    entry8 = gen_callee_f269c3_000eac88(handle5, entry8, offset2 != 0);
    gen_callee_eeb71e_000ead18(handle5);
    gen_callee_d26268_000eadd8(handle5);
    entry7 = (void *) ((u8 *) value + (entry8->f_0 * 0x90) + 0x210);
    gen_callee_65709b_00332018(((void *) entry7) + 8, 0, 0x80);
    entry7->f_8 = 0xffff;
    entry7->f_8c = 0;
    entry7->f_90 = 0;
    entry7->f_91 = 0;
    entry7->f_88 = 0;
    if (offset2 == 0)
    {
      entry8->f_37 = '\x01';
    }
    GT_STORE_P(entry->f_10_ptr1 , entry2);
    GT_STORE_P(entry->f_1c_ptr , GT_LOAD_P(void, frame.f_40));
    GT_LOAD_FN(GenFp_000ea1ec_b4, value->f_b4)(entry8, ((void *) entry) + 8, value->f_bc);
    entry->f_28 = 0;
  }
  value->f_4ec = state;
  label_1:
  if ((*handle4) == 1)
  {
    *handle4 = 0;
  }

  return;
}
