/* GT PSP EBOOT 0x000b4f38 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_div.h"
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

void r2_rem_000b4f38_op(GenObj_rem_arg0_6dc38b *object, GenObj_rem_arg1_0a14ab *object2)
{
  GenFrame_000b4f38 frame;
  u8 word;
  u16 result;
  void *handle;
  GenObj_rem_000b4f38_tmp2 *entry;
  u32 offset;
  void *cursor;
  GenObj_rem_000b4f38_ptr *entry2;
  void *cursor2;
  GenObj_rem_000b4f38_ptr2 *entry3;
  GenObj_rem_000b4f38_ptr3 *entry4;
  GenObj_rem_000b4f38_tmp6 *entry5;
  u32 word2;
  u32 count;
  u32 result2;
  GenObj_rem_000b4f38_ptr4 *entry6;
  GenObj_rem_000b4f38_ptr5 *entry7;
  GenObj_rem_000b4f38_ptr6 *entry8;
  GenObj_rem_000b4f38_tmp9 *entry9;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  GenObj_rem_000b4f38_ptr7 *entry10 GT_SLOT_INIT;
  u32 *slot GT_SLOT_INIT;
  GenObj_rem_000b4f38_ptr9 *entry11 GT_SLOT_INIT;
  u32 *slot2 GT_SLOT_INIT;
  void *handle2;
  GenObj_rem_000b4f38_tmp2 *entry12;
  s32 loop_k;
  u32 pool_key;
  u32 blk_sz;
  u32 alloc_bytes;
  u32 outer_i;
  u32 inner_i;
  u32 outer_off;
  u32 inner_off;
  u32 state_code;
  object->f_18c = 0;
  object->f_194 = GenBitsF32((u32) 0);
  object->f_190 = GenBitsF32((u32) 0);
  object->f_198 = 0;
  if (object->f_188 == 0)
  {
    return;
  }
  if ((object2->f_0 & 1) == 0)
  {
    return;
  }
  entry4 = (void *) (&object->f_40);
  fvalue4 = (float) object->f_40;
  fvalue6 = (float) object->f_50;
  fvalue5 = (float) object->f_60;
  fvalue = (float) object2->f_18;
  fvalue8 = (float) object2->f_14;
  fvalue3 = (float) object2->f_1c;
  fvalue2 = (float) object->f_70;
  fvalue10 = GenAddF(GenAddF(GenAddF(GenMulF((float) object2->f_28, fvalue4), GenMulF((float) object2->f_2c, fvalue6)), GenMulF((float) object2->f_30, fvalue5)), fvalue2);
  fvalue9 = GenAddF(GenAddF(GenAddF(GenMulF((float) object2->f_28, (float) object->f_48), GenMulF((float) object2->f_2c, (float) object->f_58)), GenMulF((float) object2->f_30, (float) object->f_68)), (float) object->f_78);
  GT_STORE_P(frame.f_60 , (u32 *) (void *) (&object->f_88));
  fvalue7 = GenAddF(GenAddF(GenAddF(GenMulF(fvalue8, (float) object->f_48), GenMulF(fvalue, (float) object->f_58)), GenMulF(fvalue3, (float) object->f_68)), (float) object->f_78);
  frame.f_240 = fvalue10;
  frame.f_23c = fvalue9;
  handle2 = gen_callee_c0b043_000b2ac8(object, &frame.f_240);
  gen_callee_731979_000b2f80(object, handle2, &frame.f_240);
  object->f_88 = frame.f_240;
  GT_LOAD_P(u32, frame.f_60)[1] = gt_fpu_bits(frame.f_23c);
  frame.f_238 = GenAddF(GenAddF(GenAddF(GenMulF(fvalue8, fvalue4), GenMulF(fvalue, fvalue6)), GenMulF(fvalue3, fvalue5)), fvalue2);
  frame.f_234 = fvalue7;
  handle2 = gen_callee_c0b043_000b2ac8(object, &frame.f_238);
  result2 = 0xffffffff;
  if (((float) object->f_84) <= ((float) object->f_80))
  {
    result2 = 1;
  }
  gen_callee_baf209_000b30dc(object, handle2, result2, &frame.f_238);
  GT_STORE_P(frame.f_5c , (void *) (&object->f_90));
  GT_STORE_P(frame.f_218 , (void *) (&frame.f_220));
  entry6 = (void *) frame.f_10c;
  object->f_90_u32 = gt_fpu_bits(frame.f_238);
  object->f_94 = frame.f_234;
  fvalue = (float) object2->f_40;
  fvalue3 = (float) object2->f_44;
  fvalue2 = (float) object2->f_48;
  frame.f_230 = GenAddF(GenAddF(GenMulF(fvalue, (float) object->f_40), GenMulF(fvalue3, (float) object->f_50)), GenMulF(fvalue2, (float) object->f_60));
  frame.f_228 = GenAddF(GenAddF(GenMulF(fvalue, (float) object->f_48), GenMulF(fvalue3, (float) object->f_58)), GenMulF(fvalue2, (float) object->f_68));
  frame.f_22c = GenAddF(GenAddF(GenMulF(fvalue, (float) object->f_44), GenMulF(fvalue3, (float) object->f_54)), GenMulF(fvalue2, (float) object->f_64));
  frame.f_210 = 0;
  frame.f_220 = 0;
  frame.f_21c = 0;
  frame.f_20c = 0;
  frame.f_208 = 0;
  frame.f_204 = 0;
  GT_STORE_P(frame.f_200 , 0);
  GT_STORE_P(frame.f_1fc , 0);
  GT_STORE_P(frame.f_1f8 , 0);
  frame.f_1f4 = 0;
  do
  {
    loop_k = 6;
    do
    {
      word = loop_k != (-1);
      loop_k = loop_k - 1;
    }
    while (word);
    entry6->f_0_u32 = 0;
    entry6 = ((void *) entry6) + 0x48;
  }
  while (((void *) (((u32 *)(void *)(((u8 *)(frame.f_68)) + (52))))) != entry6);
  frame.f_68[0] = 0;
  GT_STORE_P(frame.f_214 , GT_LOAD_P(GT_PTR32(void), frame.f_218));
  gen_callee_d79cd5_000b1d24(frame.f_1f0);
  result = gen_callee_3bc7ac_000b1de0(&frame.f_230);
  gen_callee_b27ebb_003aefb4(frame.f_224);
  entry = gen_callee_0dfd46_003adf48();
  pool_key = 4U;
  entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry->f_30);
  if (entry9 != 0)
  {
    if (entry9->f_10 != 4)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      goto label_1;
    }
    entry6 = (void *) GT_LOAD_P(void, entry9->f_c_ptr6);
    if (entry6 == 0)
    {
      alloc_bytes = entry9->f_14_u32 * 4U;
      entry11 = gen_callee_u_003b2964(alloc_bytes);
      if (entry11 != 0)
      {
        entry6 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry9->f_4);
        if (entry6 == GT_LOAD_P(void, entry9->f_8))
        {
          gen_callee_1acc27_003afb64(entry9, entry6, &entry11);
        }
        else
        {
          if (entry6 == 0)
          {
            entry5 = 0;
          }
          else
          {
            GT_STORE_P(entry6->f_0_ptr7 , (void *) entry11);
            entry5 = GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry9->f_4);
          }
          GT_STORE_P(entry9->f_4_ptr3 , ((void *) entry5) + 4);
        }
        offset = entry9->f_14_u32;
        entry9->f_18_u32 = entry9->f_18_u32 + offset;
        GT_STORE_P(entry9->f_c_ptr7 , (void *) entry11);
        entry9->f_14_u32 = offset + (offset >> 1);
        entry8 = (GenObj_rem_000b4f38_ptr6 *) (void *) (((u8 *) entry11) + (((alloc_bytes - 4U) / 4U) * 4U));
        entry8->f_0_u32 = 0;
        entry6 = ((GenObj_rem_000b4f38_ptr4 *)(void *)(((u8 *)(entry8)) + ((-4))));
        if (((void *) entry8) == entry11)
          goto label_2;
        GT_STORE_P(entry6->f_0_ptr7 , (void *) entry8);
        if (((void *) entry11) == entry6)
          goto label_2;
        while (entry8 = ((GenObj_rem_000b4f38_ptr6 *)(void *)(((u8 *)(entry6)) + ((-4)))), ((void *) entry8) != entry11)
        {
          GT_STORE_P(entry8->f_0_ptr4 , (void *) entry6);
          entry6 = (void *) entry8;
        }

        label_3:
        GT_STORE_P(entry8->f_0_ptr4 , (void *) entry6);

      }
      goto label_2;
    }
    handle = (void *) GT_LOAD_P(void, entry6->f_0_ptr6);
    goto label_4;
  }
  handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
  label_1:
  entry12 = entry;
  entry2 = gen_callee_dd9736_003add0c(handle, entry12->f_28, &pool_key, gen_code_003adb40);

  if (((void *) entry2) == GT_LOAD_P(void, entry12->f_28_ptr))
  {
    entry11 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr6, entry12->f_c);
    label_5:
    if (entry11 == 0)
    {
      blk_sz = ((entry12->f_10 - 1U) & 0xfffffffcU) + 4U;
      alloc_bytes = blk_sz * entry12->f_14_u32;
      slot = gen_callee_u_003b2964(alloc_bytes);
      if (slot != 0)
      {
        entry6 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry12->f_4_ptr);
        if (entry6 == GT_LOAD_P(void, entry12->f_8))
        {
          gen_callee_1acc27_003afb64(entry12, entry6, &slot);
        }
        else
        {
          if (entry6 == 0)
          {
            entry5 = 0;
          }
          else
          {
            GT_STORE_P(entry6->f_0_ptr7 , (void *) slot);
            entry5 = GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry12->f_4_ptr);
          }
          GT_STORE_P(entry12->f_4 , ((GenObj_rem_000b4f38_tmp6 *)(void *)(((u8 *)(entry5)) + (4))));
        }
        offset = entry12->f_14_u32;
        entry12->f_18_u32 = entry12->f_18 + offset;
        GT_STORE_P(entry12->f_c , (void *) slot);
        entry12->f_14_u32 = offset + (offset >> 1);
        entry6 = (GenObj_rem_000b4f38_ptr4 *) (void *) (((u8 *) slot) + (blk_sz * gt_udiv(alloc_bytes - blk_sz, blk_sz)));
        entry6->f_0_u32 = 0;
        entry8 = (GenObj_rem_000b4f38_ptr6 *) (void *) (((u8 *) entry6) - blk_sz);
        if (((void *) entry6) != slot)
        {
          GT_STORE_P(entry8->f_0_ptr4 , (void *) entry6);
          if (((void *) slot) != entry8)
          {
            while (entry6 = (GenObj_rem_000b4f38_ptr4 *) (void *) (((u8 *) entry8) - blk_sz), ((void *) slot) != entry6)
            {
              GT_STORE_P(entry6->f_0_ptr7 , (void *) entry8);
              entry8 = (void *) entry6;
            }

            GT_STORE_P(entry6->f_0_ptr7 , (void *) entry8);
          }
        }
      }
      entry11 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr6, entry12->f_c);
      if (entry11 != 0)
      {
        handle = (void *) GT_LOAD_P(void, entry11->f_0_ptr);
        goto label_6;
      }
      count = entry12->f_1c_u32;
    }
    else
    {
      handle = (void *) GT_LOAD_P(void, entry11->f_0_ptr);
      label_6:
      GT_STORE_P(entry12->f_c , handle);

      count = entry12->f_1c_u32;
    }

    count = count + 1U;
    entry12->f_1c_u32 = count;
    if (entry12->f_20 < count)
    {
      entry12->f_20 = count;
    }
    entry6 = 0;
    if (entry11 != 0)
    {
      entry11->f_14 = entry12->f_38;
      entry11->f_20 = 0;
      entry11->f_10_u32 = pool_key;
      entry11->f_0 = 0;
      entry11->f_4 = 0;
      entry11->f_8 = 0;
      entry11->f_c = 0;
      entry11->f_18 = 0;
      entry11->f_1c = 0;
      entry2 = gen_callee_16eb4d_003afae4((GenObj_rem_000b4f38_tmp2 *)((u8 *) entry + 0x24), entry2, &entry11);
      entry12->f_34_u32 = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry12->f_24)->f_0;
      entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
      GT_STORE_P(entry12->f_30 , entry9);
      goto label_7;
    }
  }
  else
  {
    entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
    if (((u32) entry9->f_10) != pool_key)
    {
      entry11 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr6, entry12->f_c);
      goto label_5;
    }
    GT_STORE_P(entry12->f_30 , entry9);
    label_7:
    entry6 = (void *) GT_LOAD_P(void, entry9->f_c_ptr6);

    if (entry6 == 0)
    {
      blk_sz = ((entry9->f_10 - 1U) & 0xfffffffcU) + 4U;
      alloc_bytes = blk_sz * entry9->f_14_u32;
      slot = gen_callee_u_003b2964(alloc_bytes);
      if (slot != 0)
      {
        entry6 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry9->f_4);
        if (entry6 == GT_LOAD_P(void, entry9->f_8))
        {
          gen_callee_1acc27_003afb64(entry9, entry6, &slot);
        }
        else
        {
          if (entry6 == 0)
          {
            entry5 = 0;
          }
          else
          {
            GT_STORE_P(entry6->f_0_ptr7 , (void *) slot);
            entry5 = GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry9->f_4);
          }
          GT_STORE_P(entry9->f_4_ptr1 , ((GenObj_rem_000b4f38_tmp6 *)(void *)(((u8 *)(entry5)) + (4))));
        }
        offset = entry9->f_14_u32;
        entry9->f_18_u32 = entry9->f_18_u32 + offset;
        GT_STORE_P(entry9->f_c_ptr7 , (void *) slot);
        entry9->f_14_u32 = offset + (offset >> 1);
        entry8 = (GenObj_rem_000b4f38_ptr6 *) (void *) (((u8 *) slot) + (blk_sz * gt_udiv(alloc_bytes - blk_sz, blk_sz)));
        entry8->f_0_u32 = 0;
        entry6 = (GenObj_rem_000b4f38_ptr4 *) (void *) (((u8 *) entry8) - blk_sz);
        if (((void *) entry8) != slot)
        {
          GT_STORE_P(entry6->f_0_ptr7 , (void *) entry8);
          if (((void *) slot) != entry6)
          {
            while (entry8 = (GenObj_rem_000b4f38_ptr6 *) (void *) (((u8 *) entry6) - blk_sz), ((void *) slot) != entry8)
            {
              GT_STORE_P(entry8->f_0_ptr4 , (void *) entry6);
              entry6 = (void *) entry8;
            }

            goto label_3;
          }
        }
      }
      label_2:
      entry6 = (void *) GT_LOAD_P(void, entry9->f_c_ptr6);

      if (entry6 != 0)
      {
        handle = (void *) GT_LOAD_P(void, entry6->f_0_ptr6);
        goto label_4;
      }
      count = entry9->f_1c_u32;
    }
    else
    {
      handle = (void *) GT_LOAD_P(void, entry6->f_0_ptr6);
      label_4:
      GT_STORE_P(entry9->f_c_ptr7 , (void *) handle);

      count = entry9->f_1c_u32;
    }
    count = count + 1U;
    entry9->f_1c_u32 = count;
    if (entry9->f_20_u32 < count)
    {
      entry9->f_20_u32 = count;
    }
  }
  entry6->f_2 = result;
  entry6->f_0_u8 = 0xff;
  entry6->f_1 = 0;
  gen_callee_a2feb7_003b115c(frame.f_254, entry6);
  gen_callee_9697af_003ae660(&frame.f_200, frame.f_254);
  gen_callee_c2b16d_003adff0(frame.f_254);
  entry = gen_callee_0dfd46_003adf48();
  pool_key = 4U;
  entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry->f_30);
  if (entry9 != 0)
  {
    if (entry9->f_10 != 4)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      goto label_8;
    }
    entry6 = (void *) GT_LOAD_P(void, entry9->f_c_ptr6);
    if (entry6 == 0)
    {
      alloc_bytes = entry9->f_14_u32 * 4U;
      entry11 = gen_callee_u_003b2964(alloc_bytes);
      if (entry11 != 0)
      {
        entry6 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry9->f_4);
        if (entry6 == GT_LOAD_P(void, entry9->f_8))
        {
          gen_callee_1acc27_003afb64(entry9, entry6, &entry11);
        }
        else
        {
          if (entry6 == 0)
          {
            entry5 = 0;
          }
          else
          {
            GT_STORE_P(entry6->f_0_ptr7 , (void *) entry11);
            entry5 = GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry9->f_4);
          }
          GT_STORE_P(entry9->f_4_ptr1 , (GenObj_rem_000b4f38_tmp6 *)((void *)(((u8 *)(entry5)) + (4))));
        }
        offset = entry9->f_14_u32;
        entry9->f_18_u32 = entry9->f_18_u32 + offset;
        GT_STORE_P(entry9->f_c_ptr7 , (void *) entry11);
        entry9->f_14_u32 = offset + (offset >> 1);
        entry8 = (GenObj_rem_000b4f38_ptr6 *) (void *) (((u8 *) entry11) + (((alloc_bytes - 4U) / 4U) * 4U));
        entry8->f_0_u32 = 0;
        entry6 = (void *) (((u8 *) entry8) + (-4));
        if (((void *) entry8) == entry11)
          goto label_9;
        if (((void *) entry11) == entry6)
        {
          GT_STORE_P(entry6->f_0_ptr7 , (void *) entry8);
          goto label_9;
        }
        while (1)
        {
          entry3 = (void *) entry6;
          GT_STORE_P(entry3->f_0_ptr4 , (void *) entry8);
          entry6 = (void *) (((u8 *) entry3) + (-4));
          if (((void *) entry11) == entry6)
            break;
          entry8 = (void *) entry3;
        }

        label_10:
        GT_STORE_P(entry6->f_0_ptr7 , (void *) entry3);

      }
      goto label_9;
    }
    handle = (void *) GT_LOAD_P(void, entry6->f_0_ptr6);
    goto label_11;
  }
  handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
  label_8:
  entry12 = entry;
  entry2 = gen_callee_dd9736_003add0c(handle, entry12->f_28, &pool_key, gen_code_003adb40);

  if (((void *) entry2) == GT_LOAD_P(void, entry12->f_28_ptr))
  {
    entry8 = GT_LOAD_P(GenObj_rem_000b4f38_ptr6, entry12->f_c);
    label_12:
    if (entry8 == 0)
    {
      blk_sz = ((entry12->f_10 - 1U) & 0xfffffffcU) + 4U;
      alloc_bytes = blk_sz * entry12->f_14_u32;
      slot2 = gen_callee_u_003b2964(alloc_bytes);
      if (slot2 != 0)
      {
        entry6 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry12->f_4_ptr);
        if (entry6 == GT_LOAD_P(void, entry12->f_8))
        {
          gen_callee_1acc27_003afb64(entry12, entry6, &slot2);
        }
        else
        {
          if (entry6 == 0)
          {
            entry5 = 0;
          }
          else
          {
            GT_STORE_P(entry6->f_0_ptr7 , (void *) slot2);
            entry5 = GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry12->f_4_ptr);
          }
          GT_STORE_P(entry12->f_4 , (GenObj_rem_000b4f38_tmp6 *)((void *)(((u8 *)(entry5)) + (4))));
        }
        offset = entry12->f_14_u32;
        entry12->f_18_u32 = entry12->f_18 + offset;
        GT_STORE_P(entry12->f_c , (void *) slot2);
        entry12->f_14_u32 = offset + (offset >> 1);
        entry6 = (GenObj_rem_000b4f38_ptr4 *) (void *) (((u8 *) slot2) + (blk_sz * gt_udiv(alloc_bytes - blk_sz, blk_sz)));
        entry6->f_0_u32 = 0;
        entry8 = (GenObj_rem_000b4f38_ptr6 *) (void *) (((u8 *) entry6) - blk_sz);
        if (((void *) entry6) != slot2)
        {
          if (((void *) slot2) == entry8)
          {
            GT_STORE_P(entry8->f_0_ptr4 , (void *) entry6);
          }
          else
          {
            while (1)
            {
              entry3 = (void *) entry8;
              GT_STORE_P(entry3->f_0_ptr4 , (void *) entry6);
              entry8 = (GenObj_rem_000b4f38_ptr6 *) (void *) (((u8 *) entry3) - blk_sz);
              if (((void *) slot2) == entry8)
                break;
              entry6 = (void *) entry3;
            }

            GT_STORE_P(entry8->f_0_ptr4 , (void *) entry3);
          }
        }
      }
      entry8 = GT_LOAD_P(GenObj_rem_000b4f38_ptr6, entry12->f_c);
      if (entry8 != 0)
      {
        handle = (void *) GT_LOAD_P(void, entry8->f_0_ptr3);
        goto label_13;
      }
      count = entry12->f_1c_u32;
    }
    else
    {
      handle = (void *) GT_LOAD_P(void, entry8->f_0_ptr3);
      label_13:
      GT_STORE_P(entry12->f_c , handle);

      count = entry12->f_1c_u32;
    }

    count = count + 1U;
    entry12->f_1c_u32 = count;
    if (entry12->f_20 < count)
    {
      entry12->f_20 = count;
    }
    entry6 = 0;
    entry11 = (void *) entry8;
    if (entry8 != 0)
    {
      entry8->f_14 = entry12->f_38;
      entry8->f_20 = 0;
      entry8->f_10_u32 = pool_key;
      entry8->f_0_u32 = 0;
      entry8->f_4 = 0;
      entry8->f_8 = 0;
      entry8->f_c = 0;
      entry8->f_18 = 0;
      entry8->f_1c = 0;
      entry2 = gen_callee_16eb4d_003afae4((GenObj_rem_000b4f38_tmp2 *)((u8 *) entry + 0x24), entry2, &entry11);
      entry12->f_34_u32 = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry12->f_24)->f_0;
      entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
      GT_STORE_P(entry12->f_30 , entry9);
      goto label_14;
    }
  }
  else
  {
    entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
    if (((u32) entry9->f_10) != pool_key)
    {
      entry8 = GT_LOAD_P(GenObj_rem_000b4f38_ptr6, entry12->f_c);
      goto label_12;
    }
    GT_STORE_P(entry12->f_30 , entry9);
    label_14:
    entry6 = (void *) GT_LOAD_P(void, entry9->f_c_ptr6);

    if (entry6 == 0)
    {
      blk_sz = ((entry9->f_10 - 1U) & 0xfffffffcU) + 4U;
      alloc_bytes = blk_sz * entry9->f_14_u32;
      slot2 = gen_callee_u_003b2964(alloc_bytes);
      if (slot2 != 0)
      {
        entry6 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry9->f_4);
        if (entry6 == GT_LOAD_P(void, entry9->f_8))
        {
          gen_callee_1acc27_003afb64(entry9, entry6, &slot2);
        }
        else
        {
          if (entry6 == 0)
          {
            entry5 = 0;
          }
          else
          {
            GT_STORE_P(entry6->f_0_ptr7 , (void *) slot2);
            entry5 = GT_LOAD_P(GenObj_rem_000b4f38_tmp6, entry9->f_4);
          }
          GT_STORE_P(entry9->f_4_ptr1 , (GenObj_rem_000b4f38_tmp6 *)((void *)(((u8 *)(entry5)) + (4))));
        }
        offset = entry9->f_14_u32;
        entry9->f_18_u32 = entry9->f_18_u32 + offset;
        GT_STORE_P(entry9->f_c_ptr7 , (void *) slot2);
        entry9->f_14_u32 = offset + (offset >> 1);
        entry6 = (GenObj_rem_000b4f38_ptr4 *) (void *) (((u8 *) slot2) + (blk_sz * gt_udiv(alloc_bytes - blk_sz, blk_sz)));
        entry6->f_0_u32 = 0;
        entry3 = (GenObj_rem_000b4f38_ptr2 *) (void *) (((u8 *) entry6) - blk_sz);
        if (((void *) entry6) != slot2)
        {
          GT_STORE_P(entry3->f_0_ptr4 , (void *) entry6);
          if (((void *) slot2) != entry3)
          {
            while ((entry6 = (GenObj_rem_000b4f38_ptr4 *) (void *) (((u8 *) entry3) - blk_sz), ((void *) slot2) != entry6))
            {
              GT_STORE_P(entry6->f_0_ptr7 , (void *) entry3);
              entry3 = (void *) entry6;
            }

            goto label_10;
          }
        }
      }
      label_9:
      entry6 = (void *) GT_LOAD_P(void, entry9->f_c_ptr6);

      if (entry6 != 0)
      {
        handle = (void *) GT_LOAD_P(void, entry6->f_0_ptr6);
        goto label_11;
      }
      count = entry9->f_1c_s32;
    }
    else
    {
      handle = (void *) GT_LOAD_P(void, entry6->f_0_ptr6);
      label_11:
      GT_STORE_P(entry9->f_c_ptr7 , (void *) handle);

      count = entry9->f_1c_s32;
    }
    count = count + 1;
    entry9->f_1c_u32 = count;
    if (entry9->f_20_u32 < count)
    {
      entry9->f_20_u32 = count;
    }
  }
  entry6->f_0_u8 = 0xff;
  entry6->f_1 = 1;
  entry6->f_2 = 0;
  gen_callee_a2feb7_003b115c(frame.f_258, entry6);
  gen_callee_9697af_003ae660(&frame.f_1fc, frame.f_258);
  gen_callee_c2b16d_003adff0(frame.f_258);
  entry6 = (GenObj_rem_000b4f38_ptr4 *)(void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_200);
  frame.f_1f4 = 1U;
  entry8 = (void *) object;
  entry3 = (void *) frame.f_1f0;
  do
  {
    handle = (void *) GT_LOAD_P(void, entry8->f_4_ptr1);
    result2 = entry8->f_8;
    word2 = entry8->f_c;
    entry3->f_0_u32 = entry8->f_0_u32;
    entry8 = (GenObj_rem_000b4f38_ptr6 *)(void *)((u8 *) entry8 + 16);
    GT_STORE_P(entry3->f_4_ptr1 , handle);
    entry3->f_8 = result2;
    entry3->f_c = word2;
    entry3 = (GenObj_rem_000b4f38_ptr2 *)(void *)((u8 *) entry3 + 16);
  }
  while (((void *) entry8) != entry4);
  entry8 = (void *) frame.f_1b0;
  do
  {
    handle = (void *) GT_LOAD_P(void, entry4->f_4_ptr);
    result2 = entry4->f_8;
    word2 = entry4->f_c;
    entry8->f_0_u32 = entry4->f_0;
    entry4 = (GenObj_rem_000b4f38_ptr3 *)(void *)((u8 *) entry4 + 16);
    GT_STORE_P(entry8->f_4_ptr2 , (void *) handle);
    entry8->f_8 = result2;
    entry8->f_c = word2;
    entry8 = (GenObj_rem_000b4f38_ptr6 *)(void *)((u8 *) entry8 + 16);
  }
  while (((void *) entry4) != (void *)((u8 *) object + 0x80));
  frame.f_150 = object->f_a0;
  frame.f_164 = GT_LOAD_P(u32, frame.f_60)[1];
  frame.f_154 = object->f_9c;
  frame.f_168 = object->f_88;
  frame.f_15c = GT_LOAD_P(u32, frame.f_5c)[1];
  frame.f_160 = object->f_90_u32;
  frame.f_158 = object->f_98;
  frame.f_170 = object->f_80;
  frame.f_16c = object->f_84;
  outer_i = 0;
  entry7 = (void *) frame.f_14c;
  outer_off = 0;
  do
  {
    inner_i = 0;
    do
    {
      inner_off = inner_i * 8U;
      entry4 = (GenObj_rem_000b4f38_ptr3 *) (void *) (((u8 *) object) + inner_off + outer_off + 0xa4U);
      inner_i = inner_i + 1U;
      *((u32 *) (void *) (((u8 *) entry7) + inner_off + 4U)) = entry4->f_4;
      *((u32 *) (void *) (((u8 *) entry7) + inner_off)) = entry4->f_0;
    }
    while (inner_i != 8U);
    entry7->f_40_u32 = *((u32 *) (void *) (((u8 *) object) + outer_off + 0xe4U));
    outer_i = outer_i + 1U;
    entry7->f_44 = *((u32 *) (void *) (((u8 *) object) + outer_off + 0xe8U));
    outer_off = outer_off + 0x48U;
    entry7 = (GenObj_rem_000b4f38_ptr5 *)(void *)((u8 *) entry7 + 0x48);
  }
  while (outer_i != 3U);
  entry4 = (GenObj_rem_000b4f38_ptr3 *)(void *)((u8 *) object + 0x5f * 4);
  entry8 = (void *) frame.f_74;
  do
  {
    entry8->f_0_u32 = entry4->f_0;
    entry8 = (GenObj_rem_000b4f38_ptr6 *)(void *)((u8 *) entry8 + 4);
    entry4 = (GenObj_rem_000b4f38_ptr3 *)(void *)((u8 *) entry4 + 4);
  }
  while (((void *) frame.f_68) != (void *) entry8);
  frame.f_68[0] = object->f_188;
  handle2 = gt_ptr_from_u32(gt_fpu_bits(gen_callee_381103_000b2b48(GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_200)->f_c_ptr), GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc)->f_c_ptr), object)));
  GT_STORE_P(entry6->f_8_ptr1 , handle2);
  gen_callee_9697af_003ae660(&frame.f_1f8, &frame.f_200);
  gen_callee_d8c013_003b0368(frame.f_224, &frame.f_200);
  do
  {
    entry4 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc);
    if (frame.f_1f4 != 1U)
      break;
    if (frame.f_210 == 0)
    {
      frame.f_1f4 = 3U;
      break;
    }
    entry6 = (void *) GT_LOAD_P(void, GT_LOAD_P(GT_PTR32(void), frame.f_218)[4]);
    if (entry6 != 0)
    {
      entry6->f_10_ptr1 = entry6->f_10 + 1;
    }
    entry12 = gen_callee_3246ea_000b1d80(GT_LOAD_P(void, entry6->f_c_ptr), GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc)->f_c_ptr));
    if (entry12 == 0)
    {
      gen_callee_9697af_003ae660(entry4, entry6);
      gen_callee_9697af_003ae660(&frame.f_1f8, &frame.f_1fc);
      frame.f_1f4 = 2U;
      label_15:
      count = entry6->f_10;

    }
    else
    {
      entry6->f_10_ptr1 = entry6->f_10 + 1;
      entry10 = (void *) entry6;
      gen_callee_9d4d8b_003b2d50(frame.f_224, &entry10);
      entry4 = (void *) entry10;
      if (entry10 == 0)
      {
        count = entry6->f_10;
      }
      else
      {
        count = entry10->f_10;
        entry10->f_10_ptr1 = count + (-1);
        if ((count + (-1)) != 0)
          goto label_15;
        entry8 = GT_LOAD_P(GenObj_rem_000b4f38_ptr6, entry10->f_c);
        entry = gen_callee_0dfd46_003adf48();
        pool_key = 4U;
        entry9 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
        if (entry9 == 0)
        {
          handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
          label_16:
          entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

          entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
          GT_STORE_P(entry->f_34_ptr4 , (void *) entry9);
        }
        else
          if (entry9->f_10 != 4)
        {
          handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
          goto label_16;
        }
        if (entry8 != 0)
        {
          GT_STORE_P(entry9->f_1c_ptr1 , (void *) (GT_LOAD_P(u8, entry9->f_1c) + (-1)));
          entry8->f_0_u32 = entry9->f_c_u32;
          GT_STORE_P(entry9->f_c_ptr7 , (void *) entry8);
        }
        entry4->f_c = 0;
        gen_callee_c2b16d_003adff0(entry4);
        entry = gen_callee_0dfd46_003adf48();
        pool_key = 0x14U;
        entry9 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
        if (entry9 == 0)
        {
          handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
          label_17:
          entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

          entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
          GT_STORE_P(entry->f_34_ptr4 , (void *) entry9);
        }
        else
          if (entry9->f_10 != 0x14)
        {
          handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
          goto label_17;
        }
        if (entry4 != 0)
        {
          GT_STORE_P(entry9->f_1c_ptr1 , (void *) (GT_LOAD_P(u8, entry9->f_1c) + (-1)));
          entry4->f_0 = entry9->f_c_u32;
          GT_STORE_P(entry9->f_c_ptr7 , (void *) entry4);
          goto label_15;
        }
        count = entry6->f_10;
      }
    }
    state_code = frame.f_1f4;
    entry6->f_10_ptr1 = count + (-1);
    if ((count + (-1)) == 0)
    {
      entry4 = (void *) GT_LOAD_P(void, entry6->f_c_ptr);
      entry = gen_callee_0dfd46_003adf48();
      pool_key = 4U;
      entry5 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
      if (entry5 == 0)
      {
        handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
        label_18:
        entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

        entry5 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
        GT_STORE_P(entry->f_34_ptr4 , (void *) entry5);
      }
      else
        if (entry5->f_10 != 4)
      {
        handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
        goto label_18;
      }
      if (entry4 != 0)
      {
        entry5->f_1c = entry5->f_1c + (-1);
        entry4->f_0 = entry5->f_c_u32;
        GT_STORE_P(entry5->f_c_ptr4 , (void *) entry4);
      }
      entry6->f_c = 0;
      gen_callee_c2b16d_003adff0(entry6);
      entry = gen_callee_0dfd46_003adf48();
      pool_key = 0x14U;
      entry5 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
      if (entry5 == 0)
      {
        handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
        label_19:
        entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

        entry5 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
        GT_STORE_P(entry->f_34_ptr4 , (void *) entry5);
      }
      else
        if (entry5->f_10 != 0x14)
      {
        handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
        goto label_19;
      }
      if (entry6 != 0)
      {
        entry5->f_1c = entry5->f_1c + (-1);
        entry6->f_0_u32 = entry5->f_c_u32;
        GT_STORE_P(entry5->f_c_ptr4 , (void *) entry6);
      }
    }
  }
  while (state_code == 1U);
  object->f_18c = frame.f_1f4;
  if (frame.f_1f4 == 2U)
  {
    GT_STORE_P(frame.f_238_ptr , GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc));
    if (GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc) != 0)
    {
      GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc)->f_10 = GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc)->f_10 + 1U;
    }
    fvalue2 = 0.0f;
    fvalue = 0.0f;
    object->f_198 = 0;
    while (1)
    {
      entry4 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_238_ptr);
      entry7 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_238_ptr)->f_c_ptr);
      frame.f_24e = entry7->f_2;
      frame.f_250 = entry7->f_0;
      frame.f_24f = entry7->f_1;
      entry6 = gen_callee_b26d95_000b2698(object, &frame.f_250);
      handle = GT_LOAD_P(void, entry6->f_4);
      result2 = entry6->f_0_u32;
      gen_callee_9697af_003ae660(&frame.f_238_ptr, entry4);
      if (GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_238_ptr) == 0)
        break;
      fvalue2 = (float) object->f_194;
      fvalue = (float) object->f_190;
      object->f_190 = GenBitsF32((u32) result2);
      GT_STORE_P(object->f_194_ptr , (void *) handle);
      object->f_198 = object->f_198 + 1;
    }

    if (1 < ((u32) object->f_198))
    {
      fvalue4 = (float) object->f_190;
      fvalue3 = GenAddF(fvalue4, 0.4f);
      if (GenSubF(GenMulF(GenSubF((float) object->f_194, fvalue2), GenSubF(fvalue10, fvalue)), GenMulF(GenSubF(fvalue4, fvalue), GenSubF(fvalue9, fvalue2))) <= 0.0f)
      {
        fvalue3 = GenAddF(fvalue4, -0.4f);
      }
      object->f_190 = fvalue3;
    }
    gen_callee_c2b16d_003adff0(&frame.f_238_ptr);
  }
  gen_callee_b27ebb_003aefb4(frame.f_224);
  entry4 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1f8);
  count = 0;
  if (GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1f8) != 0)
  {
    count = GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1f8)->f_10;
    GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1f8)->f_10 = count - 1U;
  }
  if (count == 1)
  {
    entry6 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1f8)->f_c_ptr);
    entry = gen_callee_0dfd46_003adf48();
    pool_key = 4U;
    entry9 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
    if (entry9 == 0)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      label_20:
      entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

      entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
      GT_STORE_P(entry->f_34_ptr4 , (void *) entry9);
    }
    else
      if (entry9->f_10 != 4)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      goto label_20;
    }
    if (entry6 != 0)
    {
      GT_STORE_P(entry9->f_1c_ptr1 , (void *) (GT_LOAD_P(u8, entry9->f_1c) + (-1)));
      entry6->f_0_u32 = entry9->f_c_u32;
      GT_STORE_P(entry9->f_c_ptr7 , (void *) entry6);
    }
    entry4->f_c = 0;
    gen_callee_c2b16d_003adff0(entry4);
    entry = gen_callee_0dfd46_003adf48();
    pool_key = 0x14U;
    entry9 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
    if (entry9 == 0)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      label_21:
      entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

      entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
      GT_STORE_P(entry->f_34_ptr4 , (void *) entry9);
    }
    else
      if (entry9->f_10 != 0x14)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      goto label_21;
    }
    if (entry4 != 0)
    {
      GT_STORE_P(entry9->f_1c_ptr1 , (void *) (GT_LOAD_P(u8, entry9->f_1c) + (-1)));
      entry4->f_0 = entry9->f_c_u32;
      GT_STORE_P(entry9->f_c_ptr7 , (void *) entry4);
    }
  }
  entry4 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc);
  count = 0;
  if (GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc) != 0)
  {
    count = GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc)->f_10;
    GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc)->f_10 = count - 1U;
  }
  if (count == 1)
  {
    entry6 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_1fc)->f_c_ptr);
    entry = gen_callee_0dfd46_003adf48();
    pool_key = 4U;
    entry9 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
    if (entry9 == 0)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      label_22:
      entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

      entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
      GT_STORE_P(entry->f_34_ptr4 , (void *) entry9);
    }
    else
      if (entry9->f_10 != 4)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      goto label_22;
    }
    if (entry6 != 0)
    {
      GT_STORE_P(entry9->f_1c_ptr1 , (void *) (GT_LOAD_P(u8, entry9->f_1c) + (-1)));
      entry6->f_0_u32 = entry9->f_c_u32;
      GT_STORE_P(entry9->f_c_ptr7 , (void *) entry6);
    }
    entry4->f_c = 0;
    gen_callee_c2b16d_003adff0(entry4);
    entry = gen_callee_0dfd46_003adf48();
    pool_key = 0x14U;
    entry9 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
    if (entry9 == 0)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      label_23:
      entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

      entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
      GT_STORE_P(entry->f_34_ptr4 , (void *) entry9);
    }
    else
      if (entry9->f_10 != 0x14)
    {
      handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
      goto label_23;
    }
    if (entry4 != 0)
    {
      GT_STORE_P(entry9->f_1c_ptr1 , (void *) (GT_LOAD_P(u8, entry9->f_1c) + (-1)));
      entry4->f_0 = entry9->f_c_u32;
      GT_STORE_P(entry9->f_c_ptr7 , (void *) entry4);
    }
  }
  entry4 = (void *) GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_200);
  if (GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_200) == 0)
    goto label_24;
  count = GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_200)->f_10;
  GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_200)->f_10 = count - 1U;
  if (count != 1)
    goto label_24;
  entry6 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b4f38_ptr4, frame.f_200)->f_c_ptr);
  entry = gen_callee_fd136e_003adf48(frame.f_20c);
  pool_key = 4U;
  entry9 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
  if (entry9 == 0)
  {
    handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
    label_25:
    entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

    entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
    GT_STORE_P(entry->f_34_ptr4 , (void *) entry9);
  }
  else
    if (entry9->f_10 != 4)
  {
    handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
    goto label_25;
  }
  if (entry6 != 0)
  {
    GT_STORE_P(entry9->f_1c_ptr1 , (void *) (GT_LOAD_P(u8, entry9->f_1c) + (-1)));
    entry6->f_0_u32 = entry9->f_c_u32;
    GT_STORE_P(entry9->f_c_ptr7 , (void *) entry6);
  }
  entry4->f_c = 0;
  gen_callee_c2b16d_003adff0(entry4);
  entry = gen_callee_0dfd46_003adf48();
  pool_key = 0x14U;
  entry9 = (void *) GT_LOAD_P(void, entry->f_34_ptr3);
  if (entry9 == 0)
  {
    handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
    label_26:
    entry2 = gen_callee_dd9736_003add0c(handle, entry->f_28, &pool_key, gen_code_003adb40);

    entry9 = GT_LOAD_P(GenObj_rem_000b4f38_tmp9, entry2->f_0);
    GT_STORE_P(entry->f_34_ptr4 , (void *) entry9);
  }
  else
    if (entry9->f_10 != 0x14)
  {
    handle = GT_LOAD_P(GenObj_rem_GenObjNest_000b4f38_1, entry->f_24);
    goto label_26;
  }
  if (entry4 != 0)
  {
    GT_STORE_P(entry9->f_1c_ptr1 , (void *) (GT_LOAD_P(u8, entry9->f_1c) + (-1)));
    entry4->f_0 = entry9->f_c_u32;
    GT_STORE_P(entry9->f_c_ptr7 , (void *) entry4);
  }
  label_24:
  gen_callee_2b58cd_003ae340(frame.f_20c, frame.f_208, frame.f_260);

  if (frame.f_20c != 0)
  {
    gen_callee_51339e_003b2bfc(frame.f_20c, frame.f_21c);
  }
  gen_callee_afec1d_003aecfc(frame.f_224, frame.f_21c);
  return;
}
