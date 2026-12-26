/* GT PSP EBOOT 0x001b53ac - leaf helper */
#include "g2x_extra.h"
void fn_str_children_001b53ac(s32 value, s32 value2)
{
  Frame_001b53ac frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f0c68, gen_str_004a1b00, 0x80, gen_code_001b52b8, gen_code_001b5b3c, gen_code_001b52dc);
    FUN_00179534(gen_arru32_004f0c58, gen_str_004a1b00, gt_u32_from_ptr((const void *) gen_func_001b5d00), gt_u32_from_ptr((const void *) gen_func_001b5cbc));
    GT_STORE_P(frame.slot_18 , (void *) GT_LOAD_P(void, gen_ptr_004889e0));
    frame.slot_14 = gen_data_004889e4;
    FUN_003fa5c8(gen_arru32_004f0c94, gen_str_004a1b0c, &frame.slot_18, gen_arru8_004f0c58);
    GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(void, gen_ptr_004889d8));
    frame.slot_1c = gen_data_004889dc;
    FUN_003fa5c8(gen_arru32_004f0c84, gen_str_004a1b14, &frame.slot_20, gen_arru8_004f0c58);
  }
  return;
}
