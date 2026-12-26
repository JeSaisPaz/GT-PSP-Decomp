/* GT PSP EBOOT 0x001de860 - leaf helper */
#include "b07_proj_r2_02.h"
u32 fn_str_texcoord_001de860(Arg0Object_2865a0 *object)
{
  Frame_001de860 frame;
  s32 state;
  FnPtr_001de860_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001de860_ptr, GT_LOAD_P(Vtable_001de860_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_bc, gen_str_004a37a4, frame.slot_bf);
  (*word)(object, &frame.slot_bc);
  if (((GT_LOAD_P(u8, frame.slot_bc) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_bc) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_bc) + (-0xc), &frame.slot_c0);
  }
  status = FUN_00202e14();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001de3a0));
  FUN_00383108(object, gen_str_004a3838, gt_u32_from_ptr((const void *)gen_func_001df334));
  FUN_00383108(object, gen_str_004a3848, gt_u32_from_ptr((const void *)gen_func_001df334));
  frame.slot_14 = gen_data_00489604;
  GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489600));
  FUN_00404714(object, gen_str_004a3858, &frame.slot_18);
  FUN_003838e8(object, gen_str_004a361c, gt_u32_from_ptr((const void *)gen_func_001df334), gt_u32_from_ptr((const void *)gen_func_001df334));
  FUN_003838e8(object, gen_str_004a3864, gt_u32_from_ptr((const void *)gen_func_001df0bc), gt_u32_from_ptr((const void *)gen_func_001df0bc));
  FUN_003838e8(object, gen_str_004a3874, gt_u32_from_ptr((const void *)gen_func_001df5ac), gt_u32_from_ptr((const void *)gen_func_001df5ac));
  FUN_003eabb4(object, gen_str_004a3880, 0, gt_u32_from_ptr((const void *)gen_func_001de788));
  FUN_003838e8(object, gen_str_004a365c, gt_u32_from_ptr((const void *)gen_func_001dd7b8), gt_u32_from_ptr((const void *)gen_func_001dd7b8));
  FUN_003838e8(object, gen_str_004a366c, gt_u32_from_ptr((const void *)gen_func_001dd8bc), gt_u32_from_ptr((const void *)gen_func_001dd8bc));
  FUN_003838e8(object, gen_str_004a3664, gt_u32_from_ptr((const void *)gen_func_001dd9bc), gt_u32_from_ptr((const void *)gen_func_001dd9bc));
  FUN_b56e_003eabb4(object, gen_str_004a388c, 0, gen_code_001dd1a4);
  FUN_003eabb4(object, gen_str_004a389c, 0, gt_u32_from_ptr((const void *)gen_func_001dd26c));
  FUN_003eabb4(object, gen_str_004a38ac, 0, gt_u32_from_ptr((const void *)gen_func_001dd334));
  FUN_003eabb4(object, gen_str_004a38bc, 0, gt_u32_from_ptr((const void *)gen_func_001dd3fc));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_004895f8));
  frame.slot_1c = gen_data_004895fc;
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004895f0));
  frame.slot_24 = gen_data_004895f4;
  FUN_00404434(object, gen_str_004a36bc, &frame.slot_20, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_004895e8));
  frame.slot_2c = gen_data_004895ec;
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_004895e0));
  frame.slot_34 = gen_data_004895e4;
  FUN_00404434(object, gen_str_004a36cc, &frame.slot_30, &frame.slot_38);
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_004895d8));
  frame.slot_3c = gen_data_004895dc;
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_004895d0));
  frame.slot_44 = gen_data_004895d4;
  FUN_00404434(object, gen_str_004a36dc, &frame.slot_40, &frame.slot_48);
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_004895c8));
  frame.slot_4c = gen_data_004895cc;
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_004895c0));
  frame.slot_54 = gen_data_004895c4;
  FUN_004045b0(object, gen_str_004a36ec, &frame.slot_50, &frame.slot_58);
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_004895b8));
  frame.slot_5c = gen_data_004895bc;
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_004895b0));
  frame.slot_64 = gen_data_004895b4;
  FUN_004042b8(object, gen_str_004a36fc, &frame.slot_60, &frame.slot_68);
  GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_004895a8));
  frame.slot_6c = gen_data_004895ac;
  GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_004895a0));
  frame.slot_74 = gen_data_004895a4;
  FUN_004042b8(object, gen_str_004a3708, &frame.slot_70, &frame.slot_78);
  FUN_00383108(object, gen_str_004a38cc, gt_u32_from_ptr((const void *)gen_func_001dd4c4));
  GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00489598));
  frame.slot_7c = gen_data_0048959c;
  GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_00489590));
  frame.slot_84 = gen_data_00489594;
  FUN_00404434(object, gen_str_004a3694, &frame.slot_80, &frame.slot_88);
  GT_STORE_P(frame.slot_90 , (u8 *) GT_LOAD_P(void, gen_ptr_00489588));
  frame.slot_8c = gen_data_0048958c;
  GT_STORE_P(frame.slot_98 , (u8 *) GT_LOAD_P(void, gen_ptr_00489580));
  frame.slot_94 = gen_data_00489584;
  FUN_00404434(object, gen_str_004a36a8, &frame.slot_90, &frame.slot_98);
  GT_STORE_P(frame.slot_a0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489578));
  frame.slot_9c = gen_data_0048957c;
  GT_STORE_P(frame.slot_a8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489570));
  frame.slot_a4 = gen_data_00489574;
  FUN_004042b8(object, gen_str_004a3714, &frame.slot_a0, &frame.slot_a8);
  GT_STORE_P(frame.slot_b0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489568));
  frame.slot_ac = gen_data_0048956c;
  GT_STORE_P(frame.slot_b8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489560));
  frame.slot_b4 = gen_data_00489564;
  return FUN_004042b8(object, gen_str_004a371c, &frame.slot_b0, &frame.slot_b8);
}
