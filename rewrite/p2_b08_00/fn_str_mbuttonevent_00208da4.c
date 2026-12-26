/* GT PSP EBOOT 0x00208da4 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mbuttonevent_00208da4(Arg0Object_87765f *object)
{
  Frame_00208da4 frame;
  s32 state;
  FnPtr_00208da4_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00208da4_ptr, GT_LOAD_P(Vtable_00208da4_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_3c, gen_str_004a5454, frame.slot_3f);
  (*word)(object, &frame.slot_3c);
  if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
  }
  status = FUN_00161418();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_00386004(object, gen_arru8_004f2f24, gen_code_00208ba4);
  GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489f94));
  frame.slot_14 = gen_data_00489f98;
  FUN_004105e4(object, gen_arru8_004a5464, &frame.slot_18, 0);
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489f8c));
  frame.slot_1c = gen_data_00489f90;
  FUN_004105e4(object, gen_arru8_004a5468, &frame.slot_20, 0);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489f84));
  frame.slot_24 = gen_data_00489f88;
  FUN_0041033c(object, gen_str_004a546c, &frame.slot_28, 0);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489f7c));
  frame.slot_2c = gen_data_00489f80;
  FUN_00410490(object, gen_str_004a5474, &frame.slot_30, 0);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489f74));
  frame.slot_34 = gen_data_00489f78;
  FUN_0041033c(object, gen_arru8_004a547c, &frame.slot_38, 0);
  return;
}
