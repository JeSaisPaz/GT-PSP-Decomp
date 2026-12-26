/* GT PSP EBOOT 0x001fb260 - leaf helper */
#include "g2x_extra.h"
void fn_str_children_001fb260(s32 value, s32 value2)
{
  Frame_001fb260 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f1c5c, gen_str_004a49b0, 0x9c, gen_code_001fb13c, gen_code_001fc1c8, gen_code_001fb160);
    FUN_00179534(gen_arru32_004f1c4c, gen_str_004a49b0, gt_u32_from_ptr((const void *) gen_func_001fbff0), gt_u32_from_ptr((const void *) gen_func_001fbfac));
    GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(void, gen_ptr_00489b6c));
    frame.slot_1c = gen_data_00489b70;
    FUN_0040af64(gen_arru32_004f1c98, gen_str_004a49c0, &frame.slot_20, gen_arru8_004f1c4c);
    GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, gen_ptr_00489b64));
    frame.slot_24 = gen_data_00489b68;
    FUN_0040af64(gen_arru32_004f1c88, gen_str_004a49cc, &frame.slot_28, gen_arru8_004f1c4c);
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00489b5c));
    frame.slot_2c = gen_data_00489b60;
    FUN_0040af64(gen_arru32_004f1c78, gen_str_004a49d8, &frame.slot_30, gen_arru8_004f1c4c);
  }
  return;
}
