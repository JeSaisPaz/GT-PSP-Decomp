/* GT PSP EBOOT 0x0017abcc - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_velocity_0017abcc(Arg0Object_06953c *object)
{
  Frame_0017abcc frame;
  s32 state;
  FnPtr_0017abcc_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_0017abcc_ptr, GT_LOAD_P(Vtable_0017abcc_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_0049f400, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_0017f07c));
  FUN_00383108(object, gen_str_0049f498, gt_u32_from_ptr((const void *)gen_func_0017a9e0));
  FUN_00383108(object, gen_str_0049f4a0, gt_u32_from_ptr((const void *)gen_func_0017a994));
  FUN_003eabb4(object, gen_arru8_0049f4a8, 0, gt_u32_from_ptr((const void *)gen_func_0017b474));
  FUN_7570_003838e8(object, gen_str_0049f4ac, gt_u32_from_ptr((const void *)gen_func_0017bde0), gt_u32_from_ptr((const void *)gen_func_0017b54c));
  FUN_003838e8(object, gen_arru8_0049f4b4, gen_code_0017a2d0, gen_code_0017a2d8);
  FUN_7570_003838e8(object, gen_str_0049f4bc, gt_u32_from_ptr((const void *)gen_func_0017bebc), gt_u32_from_ptr((const void *)gen_func_0017bebc));
  FUN_7570_003838e8(object, gen_str_0049f3c8, gt_u32_from_ptr((const void *)gen_func_0017bfa4), gt_u32_from_ptr((const void *)gen_func_0017bfa4));
  FUN_00383108(object, gen_str_0049f4c8, gt_u32_from_ptr((const void *)gen_func_0017a948));
  FUN_00383108(object, gen_str_0049f4d4, gt_u32_from_ptr((const void *)gen_func_0017a8dc));
  FUN_7570_003838e8(object, gen_str_0049f4e0, gt_u32_from_ptr((const void *)gen_func_0017c0e8), gt_u32_from_ptr((const void *)gen_func_0017c0e8));
  FUN_7570_003838e8(object, gen_str_0049f4f0, gt_u32_from_ptr((const void *)gen_func_0017c1b4), gt_u32_from_ptr((const void *)gen_func_0017c1b4));
  FUN_7570_003838e8(object, gen_str_0049f500, gt_u32_from_ptr((const void *)gen_func_0017c280), gt_u32_from_ptr((const void *)gen_func_0017c280));
  FUN_7570_003838e8(object, gen_str_0049f50c, gt_u32_from_ptr((const void *)gen_func_0017c37c), gt_u32_from_ptr((const void *)gen_func_0017c37c));
  FUN_00383108(object, gen_str_0049f518, gt_u32_from_ptr((const void *)gen_func_0017c470));
  FUN_7570_003838e8(object, gen_str_0049f524, gt_u32_from_ptr((const void *)gen_func_0017c4f8), gt_u32_from_ptr((const void *)gen_func_0017c4f8));
  FUN_7570_003838e8(object, gen_str_0049f52c, gt_u32_from_ptr((const void *)gen_func_0017c60c), gt_u32_from_ptr((const void *)gen_func_0017c60c));
  FUN_7570_003838e8(object, gen_arru8_0049f534, gt_u32_from_ptr((const void *)gen_func_0017c71c), gt_u32_from_ptr((const void *)gen_func_0017c71c));
  FUN_7570_003838e8(object, gen_str_0049f53c, gt_u32_from_ptr((const void *)gen_func_0017c870), gt_u32_from_ptr((const void *)gen_func_0017c870));
  FUN_7570_003838e8(object, gen_str_0049f54c, gt_u32_from_ptr((const void *)gen_func_0017c97c), gt_u32_from_ptr((const void *)gen_func_0017c97c));
  FUN_7570_003838e8(object, gen_str_0049f560, gt_u32_from_ptr((const void *)gen_func_0017ca84), gt_u32_from_ptr((const void *)gen_func_0017ca84));
  FUN_7570_003838e8(object, gen_str_0049f574, gt_u32_from_ptr((const void *)gen_func_0017cb8c), gt_u32_from_ptr((const void *)gen_func_0017cb8c));
  FUN_7570_003838e8(object, gen_str_0049f580, gt_u32_from_ptr((const void *)gen_func_0017cc94), gt_u32_from_ptr((const void *)gen_func_0017cc94));
  FUN_7570_003838e8(object, gen_str_0049f58c, gt_u32_from_ptr((const void *)gen_func_0017cd9c), gt_u32_from_ptr((const void *)gen_func_0017cd9c));
  FUN_7570_003838e8(object, gen_str_0049f598, gt_u32_from_ptr((const void *)gen_func_0017ce98), gt_u32_from_ptr((const void *)gen_func_0017ce98));
  FUN_7570_003838e8(object, gen_str_0049f5a0, gt_u32_from_ptr((const void *)gen_func_0017cf94), gt_u32_from_ptr((const void *)gen_func_0017cf94));
  FUN_7570_003838e8(object, gen_arru8_0049f5a8, gt_u32_from_ptr((const void *)gen_func_0017d120), gt_u32_from_ptr((const void *)gen_func_0017d120));
  FUN_7570_003838e8(object, gen_str_0049f5b0, gt_u32_from_ptr((const void *)gen_func_0017d230), gt_u32_from_ptr((const void *)gen_func_0017d230));
  FUN_7570_003838e8(object, gen_str_0049f5c4, gt_u32_from_ptr((const void *)gen_func_0017d334), gt_u32_from_ptr((const void *)gen_func_0017d334));
  FUN_7570_003838e8(object, gen_str_0049f5d8, gt_u32_from_ptr((const void *)gen_func_0017d438), gt_u32_from_ptr((const void *)gen_func_0017d438));
  FUN_7570_003838e8(object, gen_str_0049f5e8, gt_u32_from_ptr((const void *)gen_func_0017d52c), gt_u32_from_ptr((const void *)gen_func_0017d52c));
  FUN_7570_003838e8(object, gen_str_0049f5f8, gt_u32_from_ptr((const void *)gen_func_0017d620), gt_u32_from_ptr((const void *)gen_func_0017d620));
  FUN_7570_003838e8(object, gen_str_0049f600, gt_u32_from_ptr((const void *)gen_func_0017d718), gt_u32_from_ptr((const void *)gen_func_0017d718));
  FUN_7570_003838e8(object, gen_str_0049f608, gt_u32_from_ptr((const void *)gen_func_0017d810), gt_u32_from_ptr((const void *)gen_func_0017d810));
  FUN_7570_003838e8(object, gen_str_0049f618, gt_u32_from_ptr((const void *)gen_func_0017d904), gt_u32_from_ptr((const void *)gen_func_0017d904));
  FUN_7570_003838e8(object, gen_str_0049f628, gt_u32_from_ptr((const void *)gen_func_0017da28), gt_u32_from_ptr((const void *)gen_func_0017da28));
  FUN_7570_003838e8(object, gen_str_0049f638, gt_u32_from_ptr((const void *)gen_func_0017db28), gt_u32_from_ptr((const void *)gen_func_0017db28));
  FUN_7570_003838e8(object, gen_str_0049f648, gt_u32_from_ptr((const void *)gen_func_0017dc1c), gt_u32_from_ptr((const void *)gen_func_0017dc1c));
  FUN_7570_003838e8(object, gen_str_0049f658, gt_u32_from_ptr((const void *)gen_func_0017dd40), gt_u32_from_ptr((const void *)gen_func_0017dd40));
  FUN_7570_003838e8(object, gen_str_0049f668, gt_u32_from_ptr((const void *)gen_func_0017de40), gt_u32_from_ptr((const void *)gen_func_0017de40));
  FUN_7570_003838e8(object, gen_str_0049f674, gt_u32_from_ptr((const void *)gen_func_0017df34), gt_u32_from_ptr((const void *)gen_func_0017df34));
  FUN_7570_003838e8(object, gen_str_0049f684, gt_u32_from_ptr((const void *)gen_func_0017e03c), gt_u32_from_ptr((const void *)gen_func_0017e03c));
  return FUN_00383108(object, gen_str_0049f690, gt_u32_from_ptr((const void *)gen_func_0017a884));
}
