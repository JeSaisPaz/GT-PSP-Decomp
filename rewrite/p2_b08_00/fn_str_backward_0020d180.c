/* GT PSP EBOOT 0x0020d180 - leaf helper */
#include "p2_b08_00.h"
void fn_str_backward_0020d180(VtableObject_p2_b08_00_0048a210 *object)
{
  Frame_0020d180 frame;
  s32 state;
  FnPtr_0020d180_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_0020d180_ptr, GT_LOAD_P(Vtable_0020d180_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_fc, gen_str_004a57a4, frame.slot_ff);
  (*word)(object, &frame.slot_fc);
  if (((GT_LOAD_P(u8, frame.slot_fc) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_fc) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_fc) + (-0xc), &frame.slot_100);
  }
  status = FUN_001b63dc();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  frame.slot_14 = gen_data_0048a264;
  frame.slot_18 = gen_data_0048a260;
  object->s32_38 = status;
  FUN_004110a4(object, gen_str_004a57c4, &frame.slot_18);
  frame.slot_20 = gen_data_0048a258;
  frame.slot_1c = gen_data_0048a25c;
  FUN_004110a4(object, gen_str_004a55fc, &frame.slot_20);
  frame.slot_28 = gen_data_0048a250;
  frame.slot_24 = gen_data_0048a254;
  FUN_004110a4(object, gen_arru8_004a560c, &frame.slot_28);
  frame.slot_30 = gen_data_0048a248;
  frame.slot_2c = gen_data_0048a24c;
  FUN_004110a4(object, gen_str_004a57d0, &frame.slot_30);
  frame.slot_38 = gen_data_0048a240;
  frame.slot_34 = gen_data_0048a244;
  FUN_004110a4(object, gen_arru8_004a57d8, &frame.slot_38);
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a238));
  frame.slot_3c = gen_data_0048a23c;
  FUN_b23f_004110a4(object, gen_str_004a5614, &frame.slot_40);
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a230));
  frame.slot_44 = gen_data_0048a234;
  FUN_b23f_004110a4(object, gen_str_004a561c, &frame.slot_48);
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a228));
  frame.slot_4c = gen_data_0048a22c;
  FUN_b23f_004110a4(object, gen_str_004a57e0, &frame.slot_50);
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a220));
  frame.slot_54 = gen_data_0048a224;
  FUN_b23f_004110a4(object, gen_str_004a57e8, &frame.slot_58);
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a218));
  frame.slot_5c = gen_data_0048a21c;
  FUN_b23f_004110a4(object, gen_arru8_004a57f4, &frame.slot_60);
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a210));
  frame.slot_64 = gen_data_0048a214;
  GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a208));
  frame.slot_6c = gen_data_0048a20c;
  FUN_00410c48(object, gen_str_004a56bc, &frame.slot_68, &frame.slot_70);
  GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a200));
  frame.slot_74 = gen_data_0048a204;
  GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1f8));
  frame.slot_7c = gen_data_0048a1fc;
  FUN_00410c48(object, gen_str_004a56d4, &frame.slot_78, &frame.slot_80);
  GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1f0));
  frame.slot_84 = gen_data_0048a1f4;
  GT_STORE_P(frame.slot_90 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1e8));
  frame.slot_8c = gen_data_0048a1ec;
  FUN_00410f40(object, gen_str_004a56e4, &frame.slot_88, &frame.slot_90);
  GT_STORE_P(frame.slot_98 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1e0));
  frame.slot_94 = gen_data_0048a1e4;
  GT_STORE_P(frame.slot_a0 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1d8));
  frame.slot_9c = gen_data_0048a1dc;
  FUN_00410f40(object, gen_str_004a56fc, &frame.slot_98, &frame.slot_a0);
  FUN_7570_0038951c(object, gen_str_004a57fc, gt_u32_from_ptr((const void *)gen_func_0020c358), 0);
  FUN_7570_0038951c(object, gen_str_004a5808, gt_u32_from_ptr((const void *)gen_func_0020c3e0), 0);
  GT_STORE_P(frame.slot_a8 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1d0));
  frame.slot_a4 = gen_data_0048a1d4;
  GT_STORE_P(frame.slot_b0 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1c8));
  frame.slot_ac = gen_data_0048a1cc;
  FUN_00410dc4(object, gen_str_004a5814, &frame.slot_a8, &frame.slot_b0);
  GT_STORE_P(frame.slot_b8 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1c0));
  frame.slot_b4 = gen_data_0048a1c4;
  GT_STORE_P(frame.slot_c0 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1b8));
  frame.slot_bc = gen_data_0048a1bc;
  FUN_00410dc4(object, gen_str_004a5824, &frame.slot_b8, &frame.slot_c0);
  GT_STORE_P(frame.slot_c8 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1b0));
  frame.slot_c4 = gen_data_0048a1b4;
  GT_STORE_P(frame.slot_d0 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1a8));
  frame.slot_cc = gen_data_0048a1ac;
  FUN_00410dc4(object, gen_str_004a5834, &frame.slot_c8, &frame.slot_d0);
  GT_STORE_P(frame.slot_d8 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a1a0));
  frame.slot_d4 = gen_data_0048a1a4;
  GT_STORE_P(frame.slot_e0 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a198));
  frame.slot_dc = gen_data_0048a19c;
  FUN_00410dc4(object, gen_str_004a5844, &frame.slot_d8, &frame.slot_e0);
  FUN_7570_003838e8(object, gen_str_004a5604, gt_u32_from_ptr((const void *)gen_func_0020c468), gt_u32_from_ptr((const void *)gen_func_0020c468));
  frame.slot_e8 = gen_data_0048a190;
  frame.slot_e4 = gen_data_0048a194;
  frame.slot_f0 = gen_data_0048a188;
  frame.slot_ec = gen_data_0048a18c;
  FUN_f357_00410c48(object, gen_str_004a5854, &frame.slot_e8, &frame.slot_f0);
  GT_STORE_P(frame.slot_f8 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a180));
  frame.slot_f4 = gen_data_0048a184;
  FUN_00411c70(object, gen_arru8_004a585c, 0, &frame.slot_f8);
  return;
}
