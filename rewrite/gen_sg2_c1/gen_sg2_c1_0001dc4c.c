/* GT PSP EBOOT 0x0001dc4c - leaf helper */
#include "gen_sg2_c1.h"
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

void gen_sg2_c1_0001dc4c(u32 value, s32 value2, void *value3)
{
  GenFrame_0001dc4c frame;
  s32 result;
  void *handle;
  void *handle2;
  void *cursor;
  GenObj_sg2_c1_0001dc4c_ptr *entry;
  u64 *handle3;
  u32 result2;
  u32 offset;
  u64 result3;
  GenVt_0001dc4c_ptr *entry2;
  (void) value;
  if (value2 < 1)
  {
    return;
  }
  frame.f_40 = value2;
  GT_STORE_P(frame.f_3c , value3);
  gen_callee_297b82_00294674(&frame.f_12c, value3);
  entry = GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_12c);
  if (GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_12c) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00495660);
    handle = 0;
  }
  else
  {
    handle = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_12c))[5];
  }
  GT_STORE_P(frame.f_110 , 0);
  cursor = (void *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) GT_LOAD_P(void, entry->f_18_ptr)) - ((s32)(__INTPTR_TYPE__) handle)) >> 2);
  handle = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) cursor) * 0x18);
  GT_STORE_P(frame.f_10c , 0);
  GT_STORE_P(frame.f_108 , 0);
  GT_STORE_P(frame.f_110 , (void *) gen_callee_030277_00257c20(handle, 4));
  GT_STORE_P(frame.f_108 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_110)) + ((u32)(__INTPTR_TYPE__) handle)));
  frame.f_f8 = 0;
  frame.f_f4 = 0;
  frame.f_f0 = 0;
  frame.f_ec = 0;
  frame.f_e8 = 0;
  GT_STORE_P(frame.f_10c , GT_LOAD_P(void, frame.f_110));
  gen_callee_8676b3_fix726804_00386a60(GT_LOAD_P(void, frame.f_110), cursor, &frame.f_f8, frame.f_137);
  gen_callee_3d64bc_00386644(frame.f_f0, frame.f_ec, &frame.f_138);
  if (frame.f_f0 != 0)
  {
    gen_callee_8d52c2_00257c54(gt_ptr_from_u32((u32) frame.f_f0), ((frame.f_e8 - frame.f_f0) >> 1) << 1, 4);
  }
  cursor = 0;
  GT_STORE_P(frame.f_10c , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + ((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_110))));
  for (offset = 0; result = (s32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_10c), handle = GT_LOAD_P(void, frame.f_110), entry = GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_12c), handle2 = (void *) (__INTPTR_TYPE__) (((s32) ((u32) ((gt_u32_from_ptr(GT_LOAD_P(void, frame.f_10c)) - gt_u32_from_ptr(GT_LOAD_P(void, frame.f_110))) >> 3) * 0xaaaaaaabu))), offset < ((u32)(__INTPTR_TYPE__) handle2); offset = offset + 1)
  {
    if (GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_12c) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00495660);
      handle = 0;
    }
    else
    {
      entry2 = (void *) GT_LOAD_P(GenVt_0001dc4c_ptr, GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_12c)->f_0);
    }
    GT_LOAD_FN(GenVfn_0001dc4c_1, entry2->f_84)(&frame.f_130, entry, offset);
    entry = GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_130);
    if (GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_130) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004955ec);
      handle = 0;
    }
    else
    {
      entry2 = (void *) GT_LOAD_P(GenVt_0001dc4c_ptr, GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_130)->f_0);
    }
    result3 = GT_LOAD_FN(GenVfn_0001dc4c_2, entry2->f_50)(entry);
    gen_callee_3403e7_002579ec(&frame.f_130);
    frame.f_c8 = gen_u8_00483f3c;
    gen_callee_65709b_00332018(frame.f_c7, 0, 0x7f);
    gen_callee_ae31c7_0012ca9c((s32) result3, (s32) (((u64) result3) >> 0x20), &frame.f_c8, 0x80);
    frame.f_104 = 0;
    frame.f_100 = 0;
    frame.f_fc = 0;
    gen_callee_ad2ed7_0001da98(&frame.f_104, &frame.f_c8);
    GT_STORE_P(frame.f_11c , 0);
    handle2 = (void *)(__INTPTR_TYPE__) ((frame.f_100 - frame.f_104) & 0xfffffffe);
    GT_STORE_P(frame.f_118 , 0);
    handle3 = (u64 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) + ((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_110)));
    GT_STORE_P(frame.f_114 , 0);
    GT_STORE_P(frame.f_11c , (void *) gen_callee_030277_00257c20(handle2, 4));
    GT_STORE_P(frame.f_114 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_11c)) + ((u32)(__INTPTR_TYPE__) handle2)));
    GT_STORE_P(frame.f_118 , GT_LOAD_P(void, frame.f_11c));
    GT_STORE_P(frame.f_118 , (void *) gen_callee_fbbdaf_fix670bc3_00386654(frame.f_104, frame.f_100, GT_LOAD_P(void, frame.f_11c), &frame.f_139));
    handle2 = (void *) ((((u8 *) GT_LOAD_P(void, frame.f_118)) - ((u8 *) GT_LOAD_P(void, frame.f_11c))) & 0xfffffffe);
    GT_STORE_P(frame.f_d8 , 0);
    GT_STORE_P(frame.f_d4 , 0);
    GT_STORE_P(frame.f_d0 , 0);
    frame.f_e0 = result3;
    GT_STORE_P(frame.f_d8 , (void *) gen_callee_030277_00257c20(handle2, 4));
    GT_STORE_P(frame.f_d0 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_d8)) + ((u32)(__INTPTR_TYPE__) handle2)));
    GT_STORE_P(frame.f_d4 , GT_LOAD_P(void, frame.f_d8));
    GT_STORE_P(frame.f_d4 , (void *) gen_callee_fcac12_fix970678_00386654(GT_LOAD_P(void, frame.f_11c), GT_LOAD_P(void, frame.f_118), GT_LOAD_P(void, frame.f_d8), &frame.f_13a));
    entry = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 8);
    *handle3 = frame.f_e0;
    if (((void *) entry) != (&frame.f_d8))
    {
      gen_callee_3d0d7f_fix1cc43f_00386d88(entry, &frame.f_d8);
    }
    gen_callee_5db0c1_fixd3da35_00386644(GT_LOAD_P(void, frame.f_d8), GT_LOAD_P(void, frame.f_d4), &frame.f_13b);
    if (GT_LOAD_P(void, frame.f_d8) != 0)
    {
      gen_callee_8d52c2_fixd2538e_00257c54(GT_LOAD_P(void, frame.f_d8), ((((u8 *) GT_LOAD_P(void, frame.f_d0)) - ((u8 *) GT_LOAD_P(void, frame.f_d8))) >> 1) << 1, 4);
    }
    gen_callee_5db0c1_fixd3da35_00386644(GT_LOAD_P(void, frame.f_11c), GT_LOAD_P(void, frame.f_118), &frame.f_13c);
    if (GT_LOAD_P(void, frame.f_11c) != 0)
    {
      gen_callee_8d52c2_fixd2538e_00257c54(GT_LOAD_P(void, frame.f_11c), ((((u8 *) GT_LOAD_P(void, frame.f_114)) - ((u8 *) GT_LOAD_P(void, frame.f_11c))) >> 1) << 1, 4);
    }
    gen_callee_3d64bc_00386644(frame.f_104, frame.f_100, &frame.f_13d);
    if (frame.f_104 != 0)
    {
      gen_callee_8d52c2_00257c54(gt_ptr_from_u32((u32) frame.f_104), ((frame.f_fc - frame.f_104) >> 1) << 1, 4);
    }
    cursor = cursor + 0x18;
  }

  if (GT_LOAD_P(void, frame.f_10c) != GT_LOAD_P(void, frame.f_110))
  {
    cursor = 0;
    if (handle2 != ((void *) 1))
    {
      do
      {
        handle2 = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) handle2) >> 1);
        cursor = cursor + 1;
      }
      while (handle2 != ((void *) 1));
      cursor = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) cursor) * 2);
    }
    gen_callee_7a56c7_fixce1dee_00387f44(GT_LOAD_P(void, frame.f_110), GT_LOAD_P(void, frame.f_10c), cursor, GT_LOAD_P(void, frame.f_10c));
    gen_callee_4646dd_0038733c(handle, result, result);
  }
  if (frame.f_40 != 1)
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_0001dc4c_ptr, frame.f_3c)->f_4_ptr1);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004955ec);
      handle = 0;
    }
    else
    {
      handle = (void *) GT_LOAD_P(GenVt_0001dc4c_ptr, entry->f_0);
    }
    result2 = 0;
    handle = (void *) GT_LOAD_FN(GenVfn_0001dc4c_3, GT_LOAD_P(GenVt_0001dc4c_ptr, entry->f_0)->f_3c)(entry);
    if (handle == 0)
      goto label_1;
  }
  result2 = 1;
  label_1:
  gen_callee_c5f282_002943e8(frame.f_134, &frame.f_12c);

  GT_STORE_P(frame.f_128 , 0);
  offset = (((u8 *) GT_LOAD_P(void, frame.f_10c)) - ((u8 *) GT_LOAD_P(void, frame.f_110))) & 0xfffffff8;
  GT_STORE_P(frame.f_124 , 0);
  GT_STORE_P(frame.f_120 , 0);
  GT_STORE_P(frame.f_128 , (void *) gen_callee_5637a3_00257c20(offset, 4));
  GT_STORE_P(frame.f_120 , GT_LOAD_P(void, frame.f_128) + offset);
  GT_STORE_P(frame.f_124 , GT_LOAD_P(void, frame.f_128));
  GT_STORE_P(frame.f_124 , (void *) gen_callee_aa7b2b_fix064ed4_00386f08(GT_LOAD_P(void, frame.f_110), GT_LOAD_P(void, frame.f_10c), GT_LOAD_P(void, frame.f_128), &frame.f_13e));
  gen_callee_9bfc6e_fix0905b5_003868a8(frame.f_134, &frame.f_128, result2);
  gen_callee_656d80_fix8fd925_003869e0(GT_LOAD_P(void, frame.f_128), GT_LOAD_P(void, frame.f_124), &frame.f_13f);
  if (GT_LOAD_P(void, frame.f_128) != 0)
  {
    gen_callee_8d52c2_fixd2538e_00257c54(GT_LOAD_P(void, frame.f_128), ((((u8 *) GT_LOAD_P(void, frame.f_120)) - ((u8 *) GT_LOAD_P(void, frame.f_128))) >> 3) << 3, 4);
  }
  gen_callee_3403e7_002579ec(frame.f_134);
  gen_callee_e98f53_fixc623f7_003869e0(GT_LOAD_P(void, frame.f_110), GT_LOAD_P(void, frame.f_10c), &frame.f_140);
  if (GT_LOAD_P(void, frame.f_110) != 0)
  {
    gen_callee_8d52c2_fixd2538e_00257c54(GT_LOAD_P(void, frame.f_110), ((((u8 *) GT_LOAD_P(void, frame.f_108)) - ((u8 *) GT_LOAD_P(void, frame.f_110))) >> 3) << 3, 4);
  }
  gen_callee_3403e7_002579ec(&frame.f_12c);
  return;
}
