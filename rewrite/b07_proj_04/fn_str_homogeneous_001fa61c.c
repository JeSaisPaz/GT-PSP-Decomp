/* GT PSP EBOOT 0x001fa61c - leaf helper */
#include "b07_proj_04.h"
void fn_str_homogeneous_001fa61c(s32 value, s32 value2)
{
  Frame_001fa61c frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004f1bf4, gen_str_004a48bc, 0x140, gen_code_001fa428, gen_code_001faad8, gen_code_001fa44c);
    FUN_00179534(gen_arru32_004f1be4, gen_str_004a48bc, gt_u32_from_ptr((const void *)gen_func_001fac9c), gt_u32_from_ptr((const void *)gen_func_001fac58));
    GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489b44));
    frame.slot_14 = gen_data_00489b48;
    FUN_0040ae7c(gen_arru32_004f1c20, gen_str_004a48c4, &frame.slot_18, gen_arru8_004f1be4);
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489b3c));
    frame.slot_1c = gen_data_00489b40;
    FUN_0040ae7c(gen_arru32_004f1c10, gen_str_004a48d0, &frame.slot_20, gen_arru8_004f1be4);
  }
  return;
}
