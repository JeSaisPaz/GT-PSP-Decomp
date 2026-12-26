/* GT PSP EBOOT 0x001e4cf4 - leaf helper */
#include "b07_proj_r2_02.h"
u32 fn_str_miconbox_001e4cf4(Arg0Object_a59940 *object)
{
  Frame_001e4cf4 frame;
  s32 state;
  FnPtr_001e4cf4_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001e4cf4_ptr, GT_LOAD_P(Vtable_001e4cf4_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_11c, gen_str_004a3a10, frame.slot_11f);
  (*word)(object, &frame.slot_11c);
  if (((GT_LOAD_P(u8, frame.slot_11c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_11c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_11c) + (-0xc), &frame.slot_120);
  }
  status = FUN_001968ec();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_b23f_0038450c(object, gen_arru8_004f2f14, gen_code_001e5504);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004897b8));
  frame.slot_24 = gen_data_004897bc;
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_004897b0));
  frame.slot_2c = gen_data_004897b4;
  FUN_00405d7c(object, gen_str_004a3a70, &frame.slot_28, &frame.slot_30);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_004897a8));
  frame.slot_34 = gen_data_004897ac;
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_004897a0));
  frame.slot_3c = gen_data_004897a4;
  FUN_00405d7c(object, gen_str_004a3a7c, &frame.slot_38, &frame.slot_40);
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489798));
  frame.slot_44 = gen_data_0048979c;
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489790));
  frame.slot_4c = gen_data_00489794;
  FUN_00405d7c(object, gen_str_004a38ec, &frame.slot_48, &frame.slot_50);
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489788));
  frame.slot_54 = gen_data_0048978c;
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00489780));
  frame.slot_5c = gen_data_00489784;
  FUN_00405d7c(object, gen_str_004a38f8, &frame.slot_58, &frame.slot_60);
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00489778));
  frame.slot_64 = gen_data_0048977c;
  GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_00489770));
  frame.slot_6c = gen_data_00489774;
  FUN_00405a84(object, gen_str_004a3904, &frame.slot_68, &frame.slot_70);
  GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_00489768));
  frame.slot_74 = gen_data_0048976c;
  GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00489760));
  frame.slot_7c = gen_data_00489764;
  FUN_00405a84(object, gen_str_004a3918, &frame.slot_78, &frame.slot_80);
  GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_00489758));
  frame.slot_84 = gen_data_0048975c;
  GT_STORE_P(frame.slot_90 , (u8 *) GT_LOAD_P(void, gen_ptr_00489750));
  frame.slot_8c = gen_data_00489754;
  FUN_00405a84(object, gen_str_004a3924, &frame.slot_88, &frame.slot_90);
  GT_STORE_P(frame.slot_98 , (u8 *) GT_LOAD_P(void, gen_ptr_00489748));
  frame.slot_94 = gen_data_0048974c;
  GT_STORE_P(frame.slot_a0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489740));
  frame.slot_9c = gen_data_00489744;
  FUN_00405c00(object, gen_str_004a3968, &frame.slot_98, &frame.slot_a0);
  GT_STORE_P(frame.slot_a8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489738));
  frame.slot_a4 = gen_data_0048973c;
  GT_STORE_P(frame.slot_b0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489730));
  frame.slot_ac = gen_data_00489734;
  FUN_00405c00(object, gen_str_004a3978, &frame.slot_a8, &frame.slot_b0);
  GT_STORE_P(frame.slot_b8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489728));
  frame.slot_b4 = gen_data_0048972c;
  GT_STORE_P(frame.slot_c0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489720));
  frame.slot_bc = gen_data_00489724;
  FUN_00405c00(object, gen_str_004a3994, &frame.slot_b8, &frame.slot_c0);
  GT_STORE_P(frame.slot_c8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489718));
  frame.slot_c4 = gen_data_0048971c;
  GT_STORE_P(frame.slot_d0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489710));
  frame.slot_cc = gen_data_00489714;
  FUN_00405c00(object, gen_str_004a3980, &frame.slot_c8, &frame.slot_d0);
  GT_STORE_P(frame.slot_d8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489708));
  frame.slot_d4 = gen_data_0048970c;
  GT_STORE_P(frame.slot_e0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489700));
  frame.slot_dc = gen_data_00489704;
  FUN_00405a84(object, gen_str_004a3930, &frame.slot_d8, &frame.slot_e0);
  GT_STORE_P(frame.slot_e8 , (u8 *) GT_LOAD_P(void, gen_ptr_004896f8));
  frame.slot_e4 = gen_data_004896fc;
  GT_STORE_P(frame.slot_f0 , (u8 *) GT_LOAD_P(void, gen_ptr_004896f0));
  frame.slot_ec = gen_data_004896f4;
  FUN_00405a84(object, gen_str_004a3940, &frame.slot_e8, &frame.slot_f0);
  GT_STORE_P(frame.slot_f8 , (u8 *) GT_LOAD_P(void, gen_ptr_004896e8));
  frame.slot_f4 = gen_data_004896ec;
  GT_STORE_P(frame.slot_100 , (u8 *) GT_LOAD_P(void, gen_ptr_004896e0));
  frame.slot_fc = gen_data_004896e4;
  FUN_00405a84(object, gen_str_004a3950, &frame.slot_f8, &frame.slot_100);
  frame.slot_10c = gen_data_004896d4;
  GT_STORE_P(frame.slot_108 , (u8 *) GT_LOAD_P(void, gen_ptr_004896d8));
  frame.slot_104 = gen_data_004896dc;
  GT_STORE_P(frame.slot_110 , (u8 *) GT_LOAD_P(void, gen_ptr_004896d0));
  FUN_00405a84(object, gen_str_004a395c, &frame.slot_108, &frame.slot_110);
  FUN_003838e8(object, gen_str_004a3a88, gt_u32_from_ptr((const void *)gen_func_001e7b1c), gt_u32_from_ptr((const void *)gen_func_001e7b1c));
  FUN_003838e8(object, gen_str_004a3a98, gt_u32_from_ptr((const void *)gen_func_001e7c24), gt_u32_from_ptr((const void *)gen_func_001e7c24));
  FUN_003838e8(object, gen_str_004a3aa8, gt_u32_from_ptr((const void *)gen_func_001e7d2c), gt_u32_from_ptr((const void *)gen_func_001e7d2c));
  FUN_00383108(object, gen_str_004a3ab8, gt_u32_from_ptr((const void *)gen_func_001e5544));
  FUN_00383108(object, gen_str_004a3ac4, gt_u32_from_ptr((const void *)gen_func_001e5620));
  FUN_00383108(object, gen_str_004a3ad0, gt_u32_from_ptr((const void *)gen_func_001e56fc));
  FUN_00383108(object, gen_str_004a3ad8, gt_u32_from_ptr((const void *)gen_func_001e57d8));
  FUN_00383108(object, gen_str_004a3ae4, gt_u32_from_ptr((const void *)gen_func_001e2160));
  FUN_00383108(object, gen_str_004a3af4, gt_u32_from_ptr((const void *)gen_func_001e58b4));
  FUN_00383108(object, gen_str_004a3b04, gt_u32_from_ptr((const void *)gen_func_001e4894));
  FUN_00383108(object, gen_str_004a3b14, gt_u32_from_ptr((const void *)gen_func_001e5944));
  FUN_00383108(object, gen_str_004a3b24, gt_u32_from_ptr((const void *)gen_func_001e3a00));
  FUN_00383108(object, gen_str_004a3b34, gt_u32_from_ptr((const void *)gen_func_001e5ac8));
  FUN_00383108(object, gen_str_004a3b44, gt_u32_from_ptr((const void *)gen_func_001e3630));
  FUN_00383108(object, gen_str_004a3b54, gt_u32_from_ptr((const void *)gen_func_001e5b94));
  FUN_00383108(object, gen_str_004a3b68, gt_u32_from_ptr((const void *)gen_func_001e3450));
  FUN_00383108(object, gen_str_004a3b7c, gt_u32_from_ptr((const void *)gen_func_001e5c60));
  FUN_00383108(object, gen_str_004a3b90, gt_u32_from_ptr((const void *)gen_func_001e3270));
  FUN_00383108(object, gen_str_004a3ba4, gt_u32_from_ptr((const void *)gen_func_001e5d2c));
  FUN_00383108(object, gen_str_004a3bb4, gt_u32_from_ptr((const void *)gen_func_001e309c));
  FUN_00383108(object, gen_str_004a3bc4, gt_u32_from_ptr((const void *)gen_func_001e5df8));
  FUN_00383108(object, gen_str_004a3bd4, gt_u32_from_ptr((const void *)gen_func_001e2d90));
  FUN_00383108(object, gen_str_004a3be4, gt_u32_from_ptr((const void *)gen_func_001e5ec4));
  FUN_00383108(object, gen_str_004a3bf8, gt_u32_from_ptr((const void *)gen_func_001e2bb0));
  FUN_00383108(object, gen_str_004a3c0c, gt_u32_from_ptr((const void *)gen_func_001e2460));
  FUN_00383108(object, gen_str_004a3c1c, gt_u32_from_ptr((const void *)gen_func_001e2fa0));
  frame.slot_114 = gen_data_004896cc;
  GT_STORE_P(frame.slot_118 , (u8 *) GT_LOAD_P(void, gen_ptr_004896c8));
  FUN_00406010(object, gen_str_004a3c2c, &frame.slot_118);
  FUN_003838e8(object, gen_str_004a3c38, gt_u32_from_ptr((const void *)gen_func_001e7b1c), gt_u32_from_ptr((const void *)gen_func_001e7b1c));
  FUN_003838e8(object, gen_str_004a3c48, gt_u32_from_ptr((const void *)gen_func_001e7c24), gt_u32_from_ptr((const void *)gen_func_001e7c24));
  return FUN_003838e8(object, gen_str_004a3c5c, gt_u32_from_ptr((const void *)gen_func_001e7d2c), gt_u32_from_ptr((const void *)gen_func_001e7d2c));
}
