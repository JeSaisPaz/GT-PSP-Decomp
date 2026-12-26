/* GT PSP EBOOT 0x00204f7c - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_getalpha_00204f7c(Arg0Object_6184f3 *object)
{
  Frame_00204f7c frame;
  s32 state;
  FnPtr_00204f7c_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00204f7c_ptr, GT_LOAD_P(Vtable_00204f7c_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_6c, gen_str_004a50c0, frame.slot_6f);
  (*word)(object, &frame.slot_6c);
  if (((GT_LOAD_P(u8, frame.slot_6c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_6c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_6c) + (-0xc), &frame.slot_70);
  }
  status = FUN_00161b18();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00204e58));
  FUN_7570_003838e8(object, gen_str_004a5120, gt_u32_from_ptr((const void *)gen_func_002043f0), gt_u32_from_ptr((const void *)gen_func_002042a8));
  FUN_00383108(object, gen_str_004a5128, gt_u32_from_ptr((const void *)gen_func_002043f0));
  FUN_00383108(object, gen_str_004a5134, gt_u32_from_ptr((const void *)gen_func_002042a8));
  FUN_00383108(object, gen_str_004a5140, gt_u32_from_ptr((const void *)gen_func_002044d4));
  FUN_00383108(object, gen_str_004a514c, gt_u32_from_ptr((const void *)gen_func_002047ac));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ef0));
  frame.slot_1c = gen_data_00489ef4;
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ee8));
  frame.slot_24 = gen_data_00489eec;
  FUN_0040ea8c(object, gen_str_004a5158, &frame.slot_20, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ee0));
  frame.slot_2c = gen_data_00489ee4;
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ed8));
  frame.slot_34 = gen_data_00489edc;
  FUN_0040e794(object, gen_str_004a5164, &frame.slot_30, &frame.slot_38);
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ed0));
  frame.slot_3c = gen_data_00489ed4;
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ec8));
  frame.slot_44 = gen_data_00489ecc;
  FUN_0040e910(object, gen_str_004a5174, &frame.slot_40, &frame.slot_48);
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ec0));
  frame.slot_4c = gen_data_00489ec4;
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489eb8));
  frame.slot_54 = gen_data_00489ebc;
  FUN_0040e794(object, gen_str_004a5184, &frame.slot_50, &frame.slot_58);
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00489eb0));
  frame.slot_5c = gen_data_00489eb4;
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ea8));
  frame.slot_64 = gen_data_00489eac;
  FUN_0040e794(object, gen_str_004a5190, &frame.slot_60, &frame.slot_68);
  FUN_7570_003838e8(object, gen_str_004a51a0, gt_u32_from_ptr((const void *)gen_func_002045b0), gt_u32_from_ptr((const void *)gen_func_002045b0));
  return FUN_003838e8(object, gen_str_004a4fb0, gen_code_00205274, gen_code_00205274);
}
