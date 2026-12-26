/* GT PSP EBOOT 0x000ef81c - leaf helper */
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
extern u8 gen_data_00486220[];

void r2_rem_000ef81c_op(GenObj_rem_arg0_2adea7 *value, GenObj_rem_arg1_dcc0bc *object2)
{
  GenFrame_000ef81c frame;
  u8 word;
  s32 word2;
  s32 word3;
  u32 result;
  s32 offset;
  float *handle;
  s32 offset2;
  u32 state;
  u32 result2;
  u8 *handle2;
  GenObj_rem_000ef81c_tmp8 *entry;
  u32 state2;
  u8 *handle3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  entry = ((GenObj_rem_000ef81c_tmp8 *)(void *)(((u8 *)(GT_LOAD_P(void, value->f_4_ptr))) + (((s32) gt_fpu_bits(object2->f_c) * 0x40))));
  frame.f_44 = gen_callee_405469_000ef084(value, object2);
  fvalue3 = GenAddF(entry->f_8, entry->f_8);
  gen_callee_58344a_003540f0(gt_fpu_from_bits(entry->f_14), &frame.f_160, &frame.f_15c);
  frame.f_f8[6] = object2->f_0;
  frame.f_f8[7] = object2->f_4;
  frame.f_160 = GenMulF(entry->f_8, frame.f_160);
  frame.f_f8[2] = object2->f_8;
  frame.f_15c = GenMulF(entry->f_8, frame.f_15c);
  fvalue = GenAddF(frame.f_160, frame.f_15c);
  fvalue2 = GenSubF(frame.f_15c, frame.f_160);
  frame.f_f8[9] = GenAddF(fvalue, frame.f_f8[6]);
  frame.f_f8[1] = GenAddF(fvalue, frame.f_f8[7]);
  frame.f_f8[3] = GenSubF(frame.f_f8[6], fvalue);
  frame.f_f8[10] = GenSubF(frame.f_f8[7], fvalue2);
  frame.f_f8[0] = GenAddF(fvalue2, frame.f_f8[6]);
  frame.f_f8[4] = GenAddF(fvalue2, frame.f_f8[7]);
  frame.f_f8[6] = GenSubF(frame.f_f8[6], fvalue2);
  frame.f_f8[7] = GenSubF(frame.f_f8[7], fvalue);
  frame.f_f8[5] = frame.f_f8[2];
  frame.f_f8[8] = frame.f_f8[2];
  frame.f_f8[11] = frame.f_f8[2];
  gen_callee_219165_003529a0();
  gen_callee_a2c0f7_003528dc(value->f_1b0);
  gen_callee_645b29_003567f0(&frame.f_158, ((void *) entry) + 0x30);
  gen_callee_68b778_00352940();
  word = entry->f_2;
  GT_STORE_P(value->f_1ac_ptr3 , (void *) (&frame.f_158));
  result2 = (u32) (word >> 6);
  value->f_1a4 = (result2 * 0x20) + gt_u32_from_ptr(gen_data_00486220);
  GT_STORE_P(value->f_1a8_ptr3 , (void *) frame.f_f8);
  if (0.0f <= frame.f_14c)
  {
    state2 = 0;
    offset2 = 0;
    state = 1;
    do
    {
      offset = offset2 * 4;
      handle = ((float *)(void *)(((u8 *)(frame.f_f8)) + ((offset2 * 4))));
      word2 = offset2 + 1;
      word3 = offset2 + 2;
      offset2 = offset2 + 3;
      if (GenAddF(GenAddF(GenAddF(GenMulF(*handle, frame.f_158), GenMulF(frame.f_f8[word2], frame.f_154)), GenMulF(frame.f_f8[word3], frame.f_150)), frame.f_14c) < 0.0f)
      {
        state2 = state2 | state;
        gen_callee_83103f_000ef2a4(value, (((u8 *)(frame.f_c8)) + (offset)), handle);
      }
      state = state << 1;
    }
    while (offset2 != 0xc);
    if ((state2 != 0) && ((frame.f_48 = state2 << 4, state2 != 0xf)))
    {
      offset2 = 0;
      state = 0x10;
      frame.f_4c = -1;
      result2 = 0x33;
      fvalue = 1.0f;
      frame.f_50 = -1;
      handle2 = frame.f_bc;
      handle3 = frame.f_c8;
      do
      {
        state2 = frame.f_48 & result2;
        if ((state2 != 0) && (state2 != (result2 & 0xf0)))
        {
          if (state2 == state)
          {
            fvalue2 = (float) gen_callee_b45107_000ef304(value, frame.f_134, offset2);
            frame.f_50 = offset2;
            gen_callee_1fdf3e_000ef400(GenMulF(fvalue3, fvalue2), value, frame.f_134, handle3);
          }
          else
          {
            fvalue2 = (float) gen_callee_b45107_000ef304(value, frame.f_148, offset2);
            frame.f_4c = offset2;
            gen_callee_1fdf3e_000ef400(GenMulF(fvalue3, GenSubF(fvalue, fvalue2)), value, frame.f_148, handle2);
          }
        }
        offset2 = offset2 + 1;
        result2 = result2 << 1;
        state = state << 1;
        handle3 = (((u8 *)(handle3)) + (0xc));
        handle2 = (((u8 *)(handle2)) + (0xc));
      }
      while (offset2 != 4);
      result = gen_callee_de5691_000ef484(value, frame.f_4c, frame.f_50, frame.f_98, frame.f_120, frame.f_148, frame.f_134, frame.f_c8);
      gen_callee_8fa640_000ef564(value, result, frame.f_98, frame.f_120);
      gen_callee_62fe48_000eef90(value, frame.f_98, frame.f_120, frame.f_44, entry->f_4, result);
      result = gen_callee_de5691_000ef484(value, frame.f_50, frame.f_4c, frame.f_98, frame.f_120, frame.f_134, frame.f_148, frame.f_f8);
      gen_callee_8fa640_000ef564(value, result, frame.f_98, frame.f_120);
      gen_callee_62fe48_000eef90(value, frame.f_98, frame.f_120, frame.f_44, frame.f_44, result);
      return;
    }
  }
  gen_callee_7c1f28_000ef254(value, frame.f_f8, frame.f_44, result2);
  return;
}
