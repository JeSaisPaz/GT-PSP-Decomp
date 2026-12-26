/* GT PSP EBOOT 0x001fed70 - leaf helper */
#include "b07_proj_04.h"
u32 fn_str_getchild_001fed70(Arg0Object_4927df *object)
{
  Frame_001fed70 frame;
  s32 state;
  FnPtr_001fed70_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001fed70_ptr, GT_LOAD_P(Vtable_001fed70_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_3c, gen_str_004a4b14, frame.slot_3f);
  (*word)(object, &frame.slot_3c);
  if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001feb08));
  frame.slot_24 = gen_data_00489c3c;
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489c40));
  frame.slot_1c = gen_data_00489c44;
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489c38));
  FUN_0040ba48(object, gen_str_004a4aa0, &frame.slot_20, &frame.slot_28);
  FUN_00383108(object, gen_str_004a4ba8, gt_u32_from_ptr((const void *)gen_func_001fd9a0));
  FUN_00383108(object, gen_str_004a4bb4, gt_u32_from_ptr((const void *)gen_func_001fd8d8));
  FUN_00383108(object, gen_str_004a4bc0, gt_u32_from_ptr((const void *)gen_func_001fd780));
  FUN_00383108(object, gen_str_004a4bcc, gt_u32_from_ptr((const void *)gen_func_001fd668));
  FUN_00383108(object, gen_str_004a4bd8, gt_u32_from_ptr((const void *)gen_func_001fd558));
  FUN_00383108(object, gen_str_004a4be4, gt_u32_from_ptr((const void *)gen_func_001fda24));
  FUN_00383108(object, gen_str_004a4bf4, gt_u32_from_ptr((const void *)gen_func_001fe2dc));
  FUN_00383108(object, gen_str_004a4c00, gt_u32_from_ptr((const void *)gen_func_001fd4dc));
  FUN_00383108(object, gen_str_004a4c0c, gt_u32_from_ptr((const void *)gen_func_001fdffc));
  FUN_00383108(object, gen_str_004a4c1c, gt_u32_from_ptr((const void *)gen_func_001fdee8));
  FUN_00383108(object, gen_str_004a4c2c, gt_u32_from_ptr((const void *)gen_func_001fe35c));
  FUN_00383108(object, gen_str_004a4c38, gt_u32_from_ptr((const void *)gen_func_001fd8d8));
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489c30));
  frame.slot_2c = gen_data_00489c34;
  FUN_0040c0a0(object, gen_str_004a4c48, &frame.slot_30);
  frame.slot_34 = gen_data_00489c2c;
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489c28));
  FUN_0040bf04(object, gen_str_004a4c54, &frame.slot_38);
  FUN_7570_0038951c(object, gen_str_004a4c68, gt_u32_from_ptr((const void *)gen_func_001fe434), 0);
  FUN_7570_0038951c(object, gen_arru8_004a4c70, gt_u32_from_ptr((const void *)gen_func_001fe4c8), 0);
  FUN_7570_0038951c(object, gen_str_004a4c78, gt_u32_from_ptr((const void *)gen_func_001fe55c), 0);
  return FUN_7570_0038951c(object, gen_str_004a4c88, gt_u32_from_ptr((const void *)gen_func_001fe5f4), 0);
}
