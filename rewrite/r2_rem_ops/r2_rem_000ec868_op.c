/* GT PSP EBOOT 0x000ec868 - leaf helper */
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

void r2_rem_000ec868_op(GenObj_rem_arg0_8bdd9a *value, GenObj_rem_arg1_5f8e73 *object2)
{
  GenFrame_000ec868 frame;
  u32 word;
  s32 offset;
  s32 offset2;
  value->f_4 = object2->f_0;
  value->f_8 = object2->f_4;
  word = object2->f_8;
  value->f_10 = 0;
  value->f_c = word;
  value->f_20 = 0;
  value->f_c4 = 0;
  gen_callee_c88a63_000eb828(((void *) value) + 0x24);
  gen_callee_25c328_000eb8b0(((void *) value) + 0xb6);
  value->f_c9 = value->f_b7;
  GT_STORE_P(value->f_14_ptr2 , ((void *) value) + 0x24);
  GT_STORE_P(value->f_18_ptr2 , ((void *) value) + 0xb6);
  GT_STORE_P(value->f_1c_ptr3 , (void *) value);
  offset = GT_LOAD_P(GenObj_rem_GenObjNest_000ec868_1, value->f_cc)->f_0;
  GT_STORE_P(frame.f_48 , (GenCode ) gen_func_000ed308);
  frame.f_44 = 0;
  frame.f_40 = gen_callee_88249c_003b4784(offset, offset + (GT_LOAD_P(GenObj_rem_GenObjNest_000ec868_1, value->f_cc)->f_4 * 0x54), &frame.f_48);
  offset2 = GT_LOAD_P(GenObj_rem_GenObjNest_000ec868_1, value->f_cc)->f_8;
  GT_STORE_P(frame.f_58 , (GenCode ) gen_func_000ecf1c);
  frame.f_54 = 0;
  frame.f_30 = frame.f_40;
  frame.f_50 = gen_callee_aecf85_003b4838(offset2, offset2 + (GT_LOAD_P(GenObj_rem_GenObjNest_000ec868_1, value->f_cc)->f_c * 8), &frame.f_58);
  frame.f_5c = 0;
  frame.f_30 = frame.f_50;
  gen_callee_167758_003b48ec(GT_LOAD_P(void, value->f_d4_ptr), ((u8 *) GT_LOAD_P(void, value->f_d4_ptr)) + value->f_d8, &frame.f_5c);
  value->f_e8 = 0;
  frame.f_60 = 0xffffffff;
  gen_callee_50710e_003b4760(GT_LOAD_P(void, value->f_dc_ptr), ((void *)(((u8 *)(GT_LOAD_P(void, value->f_dc_ptr))) + ((value->f_e0 * 2)))), &frame.f_60);
  value->f_e4 = value->f_dc;
  return;
}
