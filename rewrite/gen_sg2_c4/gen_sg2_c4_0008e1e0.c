/* GT PSP EBOOT 0x0008e1e0 - leaf helper */
#include "gen_sg2_c4.h"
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

void gen_sg2_c4_0008e1e0(void *value, GenObj_sg2_c4_arg1_9f3715 *value2, s32 value3, u32 value4, u32 value5, u32 value6, u32 value7_word)
{
  u8 value7 = (u8) value7_word;
  GenFrame_0008e1e0 frame;
  u32 word;
  s32 offset;
  GenObj_sg2_c4_0008e1e0_ptr *entry;
  s32 offset2;
  GenObj_sg2_c4_0008e1e0_ptr2 *entry2;
  u32 word2;
  GenObj_sg2_c4_0008e1e0_tmp5 *entry3;
  u64 result;
  word = value2->f_dc;
  entry3 = (GenObj_sg2_c4_0008e1e0_tmp5 *)(__INTPTR_TYPE__) (((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) + (value3 * 0x20));
  GT_STORE_P(frame.f_4c , value);
  GT_STORE_P(frame.f_48 , value2);
  frame.f_44 = value5;
  gen_callee_282950_000a39ac(frame.f_90, 0);
  offset = gen_callee_9a6bc0_000d8d28(frame.f_44, value4);
  word = entry3->f_4;
  gen_callee_00419c_000a2de4(frame.f_90, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  if (value7 == '\0')
  {
    gen_callee_71f3cb_000a0068(offset, frame.f_90);
    word = entry3->f_14;
  }
  else
  {
    gen_callee_fd6aef_000a2c18(offset + 8, frame.f_90);
    gen_callee_54aa61_0009da3c(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008e1e0_1, frame.f_4c)->f_90, value4, frame.f_90, 0);
    word = entry3->f_14;
  }
  GT_STORE_P(frame.f_40 , (void *) (&entry3->f_10));
  entry = (GenObj_sg2_c4_0008e1e0_ptr *)(__INTPTR_TYPE__) ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  GT_STORE_P(frame.f_50 , entry);
  for (offset = 0; word = entry3->f_10, offset < ((s32) ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18))); offset = offset + 1)
  {
    offset2 = gen_callee_a03750_000944c4(value6, value4, offset);
    gen_callee_03ee26_00093b8c(frame.f_88);
    word = entry->f_0;
    result = gen_callee_31690e_000a1ee0(frame.f_90);
    gen_callee_eedf63_00093f60(frame.f_88, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18), (s32) result, (s32) (((u64) result) >> 0x20));
    if (value7 == '\0')
    {
      gen_callee_a3183a_000941e0(offset2, frame.f_88);
    }
    else
    {
      gen_callee_2825dc_00093470(offset2 + 0x20, frame.f_88);
    }
    gen_callee_dce70a_000938b4(frame.f_88);
    entry = ((void *) entry) + 0x10;
  }

  if (value7 == '\x01')
  {
    word = entry3->f_8;
    gen_callee_1c2c9d_0009d3f4(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008e1e0_1, frame.f_4c)->f_90, value4, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
    gen_callee_d8a52d_000d9714(frame.f_44, value4, value4);
  }
  word = entry3->f_8;
  gen_callee_0a2ffb_0009e240(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008e1e0_1, frame.f_4c)->f_90, value4, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  word = GT_LOAD_P(GenObj_sg2_c4_arg1_9f3715, frame.f_48)->f_e4;
  if (((((word & 0xff) != 0) || (((word >> 8) & 0xff) != 0)) || (((word >> 0x10) & 0xff) != 0)) || ((word >> 0x18) != 0))
  {
    word2 = GT_LOAD_P(GenObj_sg2_c4_arg1_9f3715, frame.f_48)->f_68;
    word = entry3->f_c;
    gen_callee_9e4e39_000d67ac(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008e1e0_1, frame.f_4c)->f_8c, value4, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18), ((((word2 & 0xff) != 0) || (((word2 >> 8) & 0xff) != 0)) || (((word2 >> 0x10) & 0xff) != 0)) || ((word2 >> 0x18) != 0));
  }
  entry = GT_LOAD_P(GenObj_sg2_c4_0008e1e0_ptr, frame.f_50);
  offset = 0;
  while (1)
  {
    word = GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008e1e0_3, frame.f_40)->f_0;
    if (((s32) ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18))) <= offset)
      break;
    entry2 = gen_callee_74197b_000944c4(value6, value4, offset);
    word = entry->f_4;
    GT_LOAD_FN(GenVfn_0008e1e0_1, GT_LOAD_P(GenVt_0008e1e0_ptr2, entry2->f_0)->f_70)(entry2, value4, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
    entry = ((void *) entry) + 0x10;
    offset = offset + 1;
  }

  gen_callee_7ab1f8_000a3548(frame.f_90);
  return;
}
