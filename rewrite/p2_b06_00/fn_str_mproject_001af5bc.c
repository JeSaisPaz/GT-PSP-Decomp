/* GT PSP EBOOT 0x001af5bc - leaf helper */
#include "p2_b06_00.h"
void fn_str_mproject_001af5bc(s32 value, s32 value2)
{
  Frame_001af5bc frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f0b78, gen_str_004a1630, 0x130, gen_code_001af418, gen_code_001afcd8, gen_code_001af43c);
    FUN_37d6_00179534(gen_arru32_004f0b68, gen_str_004a1630, gt_u32_from_ptr((const void *)gen_func_001b037c), gt_u32_from_ptr((const void *)gen_func_001afa58));
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00488914));
    frame.slot_1c = gen_data_00488918;
    FUN_003f9208(gen_arru32_004f0b94, gen_str_004a163c, &frame.slot_20, gen_arru8_004f0b68);
  }
  return;
}
