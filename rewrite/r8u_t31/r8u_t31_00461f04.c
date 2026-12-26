/* GT PSP EBOOT 0x00461f04 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00461f04(u32 value, GenObj_t31_arg1_adf6af *object2, u32 value3, s32 value4, s8 value5, u32 value6, u32 value7, u32 value8)
{
  (void) value6;
  GenFrame_00461f04 frame;
  u32 word;
  GenObj_t31_00461f04_ptr *entry;
  s32 offset;
  u64 result;
  frame.f_54 = value3 & 0xff;
  frame.f_50 = (s32) value5;
  frame.f_174 = object2->f_4;
  frame.f_178 = object2->f_0;
  frame.f_58 = value;
  gen_callee_00358450(frame.f_188, value4 + 0x6c);
  entry = gen_callee2_00360c80(frame.f_188);
  frame.f_18c = gen_callee_00358230();
  frame.f_5c = gen_callee_0046b354(R8U_A(frame.f_2e0), 0, R8U_A(gen_str_004b1810), 0, value7, value8, R8U_A(&frame.f_18c), 0);
  GT_STORE_P(frame.f_60 , R8U_P(R8U_A((void *) frame.f_2e0) + frame.f_5c));
  if (((s8) entry->f_1c) == '\x01')
  {
    gen_callee3_00375a88(frame.f_430, frame.f_2e0, ((s32) R8U_A(GT_LOAD_P(void, frame.f_60))) - ((s32) R8U_A(frame.f_2e0)));
  }
  else
  {
    if (((s8) entry->f_1c) == '\0')
    {
      offset = 0;
      do
      {
        frame.f_170[offset] = (s8) offset;
        offset = offset + 1;
      }
      while (offset != 0x100);
      GT_LOAD_FN(GenVfn_00461f04_1, GT_LOAD_P(GenVt_00461f04_ptr, entry->f_0)->f_1c)(entry, frame.f_170, &frame.f_70, ((s32) R8U_A(entry)) + 0x1d);
      entry->f_1c_u8 = 1;
      offset = gen_callee6_00332170(frame.f_170, ((s32) R8U_A(entry)) + 0x1d, 0x100);
      if (offset != 0)
      {
        entry->f_1c_u8 = 2;
      }
    }
    GT_LOAD_FN(GenVfn_00461f04_1, GT_LOAD_P(GenVt_00461f04_ptr, entry->f_0)->f_1c)(entry, frame.f_2e0, GT_LOAD_P(void, frame.f_60), frame.f_430);
  }
  gen_callee_004709d0(&frame.f_184, frame.f_430, frame.f_5c, frame.f_18f);
  if (frame.f_54 == 0)
  {
    result = gen_callee2_00461724(frame.f_58, &frame.f_178, value4, frame.f_50, &frame.f_184);
  }
  else
  {
    result = gen_callee2_0046100c(frame.f_58, &frame.f_178, value4, frame.f_50, &frame.f_184);
  }
  frame.f_6c = (u32) (((u64) result) >> 0x20);
  word = frame.f_6c;
  frame.f_180 = (u32) result;
  frame.f_6c = (((u32) frame.f_6c) & 4294967040U) | ((((u32) ((u8) (((u64) result) >> 0x20))) & 255) << 0);
  frame.f_17c = (((u32) (((u32) ((((u32) frame.f_17c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) ((u8) frame.f_6c)) & 255);
  frame.f_70 = frame.f_180;
  if ((R8U_A((void *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_184)) + (-0xc)))) != R8U_A(gen_arru8_00573498)) && ((frame.f_6c = word, offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_184)) + (-4)), 0xffffffff), result = (((u64) frame.f_6c) << 32) | ((u32) frame.f_180), offset < 1)))
  {
    gen_callee_00470884((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_184)) + (-0xc))));
    result = (((u64) frame.f_6c) << 32) | ((u32) frame.f_180);
  }
  frame.f_6c = (u32) (((u64) result) >> 0x20);
  frame.f_180 = (u32) result;
  gen_callee_0035934c(frame.f_188);
  return (((u64) frame.f_17c) << 32) | ((u32) frame.f_180);
}
