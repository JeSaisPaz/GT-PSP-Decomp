/* GT PSP EBOOT 0x001eb278 - leaf helper */
#include "b07_proj_r2_02.h"
u32 fn_str_velocity_001eb278(Arg0Object_efa8c6 *object)
{
  Frame_001eb278 frame;
  s32 state;
  FnPtr_001eb278_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001eb278_ptr, GT_LOAD_P(Vtable_001eb278_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a3eb4, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001db9e4();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_b23f_0038450c(object, gen_arru8_004f2f14, gen_code_00407370);
  FUN_003838e8(object, gen_arru8_004a3f3c, gt_u32_from_ptr((const void *)gen_func_001eb70c), gt_u32_from_ptr((const void *)gen_func_001eb70c));
  FUN_02f4_003838e8(object, gen_str_004a3e2c, gen_code_001ea874, gen_code_001ea874);
  FUN_02f4_003838e8(object, gen_str_004a3dc8, gen_code_001ead04, gen_code_001ead04);
  FUN_b56e_003eabb4(object, gen_arru8_004a3f44, 0, gen_code_001ea1e0);
  FUN_00383108(object, gen_str_004a3f4c, gt_u32_from_ptr((const void *)gen_func_001eaa4c));
  FUN_003838e8(object, gen_str_004a3e68, gt_u32_from_ptr((const void *)gen_func_001ebf1c), gt_u32_from_ptr((const void *)gen_func_001ebf1c));
  FUN_003838e8(object, gen_str_004a3e78, gt_u32_from_ptr((const void *)gen_func_001ec0bc), gt_u32_from_ptr((const void *)gen_func_001ec0bc));
  FUN_02f4_003838e8(object, gen_str_004a3f5c, gen_code_001eb570, gen_code_001eb570);
  FUN_02f4_003838e8(object, gen_str_004a3e38, gen_code_004071d0, gen_code_00406dec);
  FUN_02f4_003838e8(object, gen_str_004a3e44, gen_code_0040719c, gen_code_00406db8);
  FUN_02f4_003838e8(object, gen_str_004a3e50, gen_code_00407168, gen_code_00406d84);
  FUN_02f4_003838e8(object, gen_str_004a3e5c, gen_code_00407134, gen_code_00406d50);
  FUN_02f4_003838e8(object, gen_str_004a3f68, gen_code_0040702c, gen_code_00406c18);
  FUN_02f4_003838e8(object, gen_str_004a3f70, gen_code_00406ff8, gen_code_00406be4);
  FUN_02f4_003838e8(object, gen_str_004a3f7c, gen_code_00406fc4, gen_code_00406bb0);
  FUN_02f4_003838e8(object, gen_str_004a3f8c, gen_code_00407100, gen_code_00406d1c);
  FUN_003838e8(object, gen_str_004a3f98, gt_u32_from_ptr((const void *)gen_func_001ea95c), gt_u32_from_ptr((const void *)gen_func_001ea95c));
  return FUN_02f4_003838e8(object, gen_str_004a3fa0, gen_code_004072a4, gen_code_00406ef0);
}
