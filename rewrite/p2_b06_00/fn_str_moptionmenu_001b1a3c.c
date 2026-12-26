/* GT PSP EBOOT 0x001b1a3c - leaf helper */
#include "p2_b06_00.h"
void fn_str_moptionmenu_001b1a3c(s32 value, s32 value2)
{
  Frame_001b1a3c frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f0bec, gen_str_004a18bc, 0x180, gen_code_001b17f8, gen_code_001b4574, gen_code_001b181c);
    FUN_37d6_00179534(gen_arru32_004f0bdc, gen_str_004a18bc, gt_u32_from_ptr((const void *)gen_func_001b46a4), gt_u32_from_ptr((const void *)gen_func_001b3334));
    GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00488988));
    frame.slot_14 = gen_data_0048898c;
    FUN_003f9f00(gen_arru32_004f0c18, gen_str_004a18c8, &frame.slot_18, gen_arru8_004f0bdc);
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00488980));
    frame.slot_1c = gen_data_00488984;
    FUN_003f9f00(gen_arru32_004f0c08, gen_str_004a18d0, &frame.slot_20, gen_arru8_004f0bdc);
  }
  return;
}
