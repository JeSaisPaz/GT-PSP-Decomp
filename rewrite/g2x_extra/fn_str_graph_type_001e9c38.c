/* GT PSP EBOOT 0x001e9c38 - leaf helper */
#include "g2x_extra.h"
void fn_str_graph_type_001e9c38(s32 value, s32 value2)
{
  Frame_001e9c38 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_0028e114(gen_arru32_004f17d0, gen_str_004a3e14, 0xe70, gen_code_001e99f8, gen_code_001eb564, gen_code_001e9a1c);
      FUN_00324d34(gen_arru8_004f187c);
      FUN_0031c920(gen_arru32_004f1874, gen_arru8_004897dc);
      FUN_0031c920(gen_arru32_004f186c, gen_arru8_004897cc);
      FUN_00179534(gen_arru32_004f17c0, gen_str_004a3e14, gt_u32_from_ptr((const void *) gen_func_001ebe94), gt_u32_from_ptr((const void *) gen_func_001eb234));
      GT_STORE_P(frame.slot_18 , (void *) GT_LOAD_P(void, gen_ptr_00489838));
      frame.slot_14 = gen_data_0048983c;
      FUN_00406ac4(gen_arru32_004f185c, gen_str_004a3e20, &frame.slot_18, gen_arru8_004f17c0);
      GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(void, gen_ptr_00489830));
      frame.slot_1c = gen_data_00489834;
      FUN_00406ac4(gen_arru32_004f184c, gen_str_004a3e2c, &frame.slot_20, gen_arru8_004f17c0);
      GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, gen_ptr_00489828));
      frame.slot_24 = gen_data_0048982c;
      FUN_00406ac4(gen_arru32_004f183c, gen_str_004a3e38, &frame.slot_28, gen_arru8_004f17c0);
      GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00489820));
      frame.slot_2c = gen_data_00489824;
      FUN_00406ac4(gen_arru32_004f182c, gen_str_004a3e44, &frame.slot_30, gen_arru8_004f17c0);
      GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_00489818));
      frame.slot_34 = gen_data_0048981c;
      FUN_00406ac4(gen_arru32_004f181c, gen_str_004a3e50, &frame.slot_38, gen_arru8_004f17c0);
      GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_00489810));
      frame.slot_3c = gen_data_00489814;
      FUN_00406ac4(gen_arru32_004f180c, gen_str_004a3e5c, &frame.slot_40, gen_arru8_004f17c0);
      GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_00489808));
      frame.slot_44 = gen_data_0048980c;
      FUN_00406ac4(gen_arru32_004f17fc, gen_str_004a3e68, &frame.slot_48, gen_arru8_004f17c0);
      GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, gen_ptr_00489800));
      frame.slot_4c = gen_data_00489804;
      FUN_00406ac4(gen_arru32_004f17ec, gen_str_004a3e78, &frame.slot_50, gen_arru8_004f17c0);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    thunk_FUN_003306b4(gen_arru8_004f187c);
    return;
  }
  return;
}
