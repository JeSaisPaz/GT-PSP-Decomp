/* GT PSP EBOOT 0x001d5080 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_getslope_001d5080(VtableObject_b07_proj_r2_01_00489240 *object)
{
  Frame_001d5080 frame;
  s32 state;
  FnPtr_001d5080_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001d5080_ptr, GT_LOAD_P(Vtable_001d5080_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_10c, gen_str_004a32d4, frame.slot_10f);
  (*word)(object, &frame.slot_10c);
  if (((GT_LOAD_P(u8, frame.slot_10c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_10c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_10c) + (-0xc), &frame.slot_110);
  }
  status = FUN_0020b03c();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  frame.slot_1c = gen_data_004892fc;
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_004892f8));
  frame.slot_24 = gen_data_004892f4;
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004892f0));
  object->s32_38 = status;
  FUN_00400ef8(object, gen_str_004a31d8, &frame.slot_20, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_004892e8));
  frame.slot_2c = gen_data_004892ec;
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_004892e0));
  frame.slot_34 = gen_data_004892e4;
  FUN_00401158(object, gen_str_004a31e8, &frame.slot_30, &frame.slot_38);
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_004892d8));
  frame.slot_3c = gen_data_004892dc;
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_004892d0));
  frame.slot_44 = gen_data_004892d4;
  FUN_00400a84(object, gen_str_004a31fc, &frame.slot_40, &frame.slot_48);
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_004892c8));
  frame.slot_4c = gen_data_004892cc;
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_004892c0));
  frame.slot_54 = gen_data_004892c4;
  FUN_00400c00(object, gen_str_004a3208, &frame.slot_50, &frame.slot_58);
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_004892b8));
  frame.slot_5c = gen_data_004892bc;
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_004892b0));
  frame.slot_64 = gen_data_004892b4;
  FUN_00400c00(object, gen_str_004a3214, &frame.slot_60, &frame.slot_68);
  GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_004892a8));
  frame.slot_6c = gen_data_004892ac;
  GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_004892a0));
  frame.slot_74 = gen_data_004892a4;
  FUN_00400d7c(object, gen_str_004a3228, &frame.slot_70, &frame.slot_78);
  GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00489298));
  frame.slot_7c = gen_data_0048929c;
  GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_00489290));
  frame.slot_84 = gen_data_00489294;
  FUN_00400c00(object, gen_str_004a32e4, &frame.slot_80, &frame.slot_88);
  GT_STORE_P(frame.slot_90 , (u8 *) GT_LOAD_P(void, gen_ptr_00489288));
  frame.slot_8c = gen_data_0048928c;
  GT_STORE_P(frame.slot_98 , (u8 *) GT_LOAD_P(void, gen_ptr_00489280));
  frame.slot_94 = gen_data_00489284;
  FUN_00400c00(object, gen_arru8_004a32f0, &frame.slot_90, &frame.slot_98);
  GT_STORE_P(frame.slot_a0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489278));
  frame.slot_9c = gen_data_0048927c;
  GT_STORE_P(frame.slot_a8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489270));
  frame.slot_a4 = gen_data_00489274;
  FUN_00400c00(object, gen_str_004a32f8, &frame.slot_a0, &frame.slot_a8);
  frame.slot_b4 = gen_data_00489264;
  frame.slot_b0 = gen_data_00489268;
  frame.slot_ac = gen_data_0048926c;
  frame.slot_b8 = gen_data_00489260;
  FUN_f357_00400a84(object, gen_str_004a3304, &frame.slot_b0, &frame.slot_b8);
  GT_STORE_P(frame.slot_c0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489258));
  frame.slot_bc = gen_data_0048925c;
  FUN_0040091c(object, gen_str_004a3314, &frame.slot_c0);
  GT_STORE_P(frame.slot_c8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489250));
  frame.slot_c4 = gen_data_00489254;
  FUN_00401354(object, gen_str_004a3328, &frame.slot_c8);
  GT_STORE_P(frame.slot_d0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489248));
  frame.slot_cc = gen_data_0048924c;
  FUN_0040091c(object, gen_str_004a333c, &frame.slot_d0);
  GT_STORE_P(frame.slot_d8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489240));
  frame.slot_d4 = gen_data_00489244;
  FUN_00401354(object, gen_str_004a334c, &frame.slot_d8);
  GT_STORE_P(frame.slot_e0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489238));
  frame.slot_dc = gen_data_0048923c;
  FUN_0040091c(object, gen_str_004a335c, &frame.slot_e0);
  GT_STORE_P(frame.slot_e8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489230));
  frame.slot_e4 = gen_data_00489234;
  FUN_00401354(object, gen_str_004a3374, &frame.slot_e8);
  GT_STORE_P(frame.slot_f0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489228));
  frame.slot_ec = gen_data_0048922c;
  FUN_0040091c(object, gen_str_004a338c, &frame.slot_f0);
  GT_STORE_P(frame.slot_f8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489220));
  frame.slot_f4 = gen_data_00489224;
  FUN_00401354(object, gen_str_004a3398, &frame.slot_f8);
  GT_STORE_P(frame.slot_100 , (u8 *) GT_LOAD_P(void, gen_ptr_00489218));
  frame.slot_fc = gen_data_0048921c;
  FUN_0040091c(object, gen_str_004a33a4, &frame.slot_100);
  GT_STORE_P(frame.slot_108 , (u8 *) GT_LOAD_P(void, gen_ptr_00489210));
  frame.slot_104 = gen_data_00489214;
  FUN_00401354(object, gen_str_004a33b0, &frame.slot_108);
  return;
}
