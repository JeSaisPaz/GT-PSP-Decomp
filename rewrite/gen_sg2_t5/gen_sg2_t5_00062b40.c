/* GT PSP EBOOT 0x00062b40 - leaf helper */
#include "gen_sg2_t5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void gen_sg2_t5_00062b40(GenObj_sg2_t5_arg0_4ac68c *value, GenObj_sg2_t5_arg1_29a010 *object2)
{
  GenFrame_00062b40 frame;
  void *cursor;
  GenObj_sg2_t5_00062b40_tmp2 *entry;
  u32 result;
  void *handle;
  void *handle2;
  handle2 = ((u8 *) value) + 0x4524u;
  handle = GT_LOAD_P(void, object2->f_0);
  result = object2->f_4;
  gen_callee_58a701_001073d8(GT_LOAD_P(GenObj_sg2_t5_00062b40_tmp2, value->f_98));
  gen_callee_7f0cb0_0010756c(GT_LOAD_P(GenObj_sg2_t5_00062b40_tmp2, value->f_98));
  gen_callee_43df98_001073e0(gt_fpu_from_bits(0x3f800000), GT_LOAD_P(GenObj_sg2_t5_00062b40_tmp2, value->f_98), result, 0);
  gen_callee_0a9b23_002ee640(handle2);
  cursor = gen_callee_85f29d_00112c58(((u8 *) value) + 0x45dcu, handle);
  GT_STORE_P(frame.f_44 , cursor + 4);
  if (cursor == 0)
  {
    GT_STORE_P(frame.f_44 , 0);
  }
  GT_STORE_P(GT_LOAD_P(GenObj_sg2_t5_00062b40_tmp2, value->f_98)->f_30_ptr , GT_LOAD_P(void, frame.f_44));
  entry = GT_LOAD_P(GenObj_sg2_t5_00062b40_tmp2, value->f_98);
  frame.f_48 = entry->f_28;
  frame.f_38 = entry->f_e0;
  frame.f_58 = entry->f_20;
  frame.f_54 = entry->f_8;
  frame.f_50 = entry->f_10;
  frame.f_4c = entry->f_18;
  frame.f_40 = 0;
  frame.f_3c = 0;
  frame.f_34 = 0;
  frame.f_30 = 0;
  GT_STORE_P(frame.f_5c , handle2);
  gen_callee_a839f6_000860f4(((u8 *) value) + 0x4584u, &frame.f_5c, ((u8 *) value) + 0x45d4u, handle);
  if (cursor != 0)
  {
    gen_callee_779047_00113060(cursor, &frame.f_5c, ((u8 *) value) + 0x45d4u, handle);
  }
  GT_STORE_P(GT_LOAD_P(GenObj_sg2_t5_00062b40_tmp2, value->f_98)->f_34 , handle2);
  frame.f_70 = value->f_3f98;
  GT_STORE_P(frame.f_68 , GT_LOAD_P(GenObj_sg2_t5_00062b40_tmp2, value->f_98));
  frame.f_6c = 0;
  GT_LOAD_FN(GenVfn_00062b40_1, GT_LOAD_P(GenVt_00062b40_obj1, ((GenObj_sg2_t5_00062b40_obj1 *) GT_LOAD_P(void, value->f_94))->f_0)->f_30)(GT_LOAD_P(void, value->f_94), &frame.f_70, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x94))));
  GT_LOAD_FN(GenVfn_00062b40_2, GT_LOAD_P(GenVt_00062b40_obj1, ((GenObj_sg2_t5_00062b40_obj1 *) GT_LOAD_P(void, value->f_94))->f_0)->f_14)(((GenObj_sg2_t5_00062b40_obj1 *) GT_LOAD_P(void, value->f_94)));
  return;
}
