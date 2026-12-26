/* GT PSP EBOOT 0x00175d50 - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_loadfile_00175d50(Arg0Object_b1bd30 *object)
{
  Frame_00175d50 frame;
  s32 state;
  FnPtr_00175d50_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00175d50_ptr, GT_LOAD_P(Vtable_00175d50_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_4c, gen_str_0049ef94, frame.slot_4f);
  (*word)(object, &frame.slot_4c);
  if (((GT_LOAD_P(u8, frame.slot_4c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_4c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_4c) + (-0xc), &frame.slot_50);
  }
  status = FUN_00272a94();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_003838e8(object, gen_str_0049efe8, gen_code_00174e78, gen_code_00174e78);
  FUN_7570_003838e8(object, gen_str_0049effc, gt_u32_from_ptr((const void *)gen_func_00174f6c), gt_u32_from_ptr((const void *)gen_func_00174f6c));
  FUN_7570_003838e8(object, gen_str_0049f00c, gt_u32_from_ptr((const void *)gen_func_00175060), gt_u32_from_ptr((const void *)gen_func_00175060));
  FUN_0038951c(object, gen_str_0049f01c, gen_code_00175154, 0);
  FUN_00383108(object, gen_str_0049f024, gt_u32_from_ptr((const void *)gen_func_00175174));
  FUN_00383108(object, gen_str_0049f038, gt_u32_from_ptr((const void *)gen_func_00175240));
  FUN_00383108(object, gen_str_0049f050, gt_u32_from_ptr((const void *)gen_func_0017530c));
  FUN_00383108(object, gen_str_0049f064, gt_u32_from_ptr((const void *)gen_func_00175410));
  FUN_00383108(object, gen_str_0049f07c, gt_u32_from_ptr((const void *)gen_func_00176ff0));
  FUN_00383108(object, gen_str_0049f090, gt_u32_from_ptr((const void *)gen_func_001732b8));
  FUN_00383108(object, gen_str_0049f0a4, gt_u32_from_ptr((const void *)gen_func_00175514));
  GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00487e28));
  frame.slot_14 = gen_data_00487e2c;
  FUN_003ea500(object, gen_str_0049f0b8, &frame.slot_18);
  FUN_00383108(object, gen_str_0049f0cc, gt_u32_from_ptr((const void *)gen_func_00177fec));
  FUN_00383108(object, gen_str_0049f0dc, gt_u32_from_ptr((const void *)gen_func_001746d0));
  FUN_00383108(object, gen_str_0049f0ec, gt_u32_from_ptr((const void *)gen_func_00176ee4));
  FUN_00383108(object, gen_str_0049f0f8, gt_u32_from_ptr((const void *)gen_func_00176d70));
  FUN_00383108(object, gen_str_0049f108, gt_u32_from_ptr((const void *)gen_func_00176bf8));
  FUN_00383108(object, gen_str_0049f118, gt_u32_from_ptr((const void *)gen_func_00176ab4));
  FUN_00383108(object, gen_str_0049f120, gt_u32_from_ptr((const void *)gen_func_001769c4));
  FUN_00383108(object, gen_str_0049f130, gt_u32_from_ptr((const void *)gen_func_001768bc));
  FUN_00383108(object, gen_str_0049f140, gt_u32_from_ptr((const void *)gen_func_001767bc));
  FUN_00383108(object, gen_str_0049f150, gt_u32_from_ptr((const void *)gen_func_00176588));
  FUN_00383108(object, gen_str_0049f15c, gt_u32_from_ptr((const void *)gen_func_00176244));
  FUN_00383108(object, gen_str_0049f168, gt_u32_from_ptr((const void *)gen_func_001740e0));
  FUN_00383108(object, gen_str_0049f17c, gt_u32_from_ptr((const void *)gen_func_00174248));
  FUN_00383108(object, gen_str_0049f190, gt_u32_from_ptr((const void *)gen_func_001755ac));
  FUN_00382fb0(object, gen_arru8_0049f1a4, gt_u32_from_ptr((const void *)gen_func_00174080));
  FUN_00383108(object, gen_str_0049f1ac, gt_u32_from_ptr((const void *)gen_func_001732d0));
  FUN_00383108(object, gen_str_0049f1c4, gt_u32_from_ptr((const void *)gen_func_001732d8));
  FUN_00383108(object, gen_str_0049f1dc, gt_u32_from_ptr((const void *)gen_func_00175820));
  FUN_00383108(object, gen_str_0049f1ec, gt_u32_from_ptr((const void *)gen_func_00175910));
  FUN_00383108(object, gen_str_0049f200, gt_u32_from_ptr((const void *)gen_func_00175738));
  FUN_00383108(object, gen_str_0049f218, gt_u32_from_ptr((const void *)gen_func_00175a20));
  FUN_00383108(object, gen_str_0049f22c, gt_u32_from_ptr((const void *)gen_func_0017437c));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00487e20));
  frame.slot_1c = gen_data_00487e24;
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00487e18));
  frame.slot_24 = gen_data_00487e1c;
  FUN_003ea39c(object, gen_str_0049f238, &frame.slot_20, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00487e10));
  frame.slot_2c = gen_data_00487e14;
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00487e08));
  frame.slot_34 = gen_data_00487e0c;
  FUN_003ea39c(object, gen_str_0049f244, &frame.slot_30, &frame.slot_38);
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00487e00));
  frame.slot_3c = gen_data_00487e04;
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00487df8));
  frame.slot_44 = gen_data_00487dfc;
  return FUN_003ea39c(object, gen_str_0049f24c, &frame.slot_40, &frame.slot_48);
}
