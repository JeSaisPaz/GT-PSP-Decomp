/* GT PSP EBOOT 0x001f8944 - leaf helper */
#include "g2x_extra.h"
void fn_str_external_path_001f8944(s32 value, s32 value2)
{
  Frame_001f8944 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f1b74, gen_str_004a4720, 0x6c, gen_code_001f88d0, gen_code_001f92b4, gen_code_001f88f4);
    FUN_00179534(gen_arru32_004f1b64, gen_str_004a4720, gt_u32_from_ptr((const void *) gen_func_001f9478), gt_u32_from_ptr((const void *) gen_func_001f9434));
    GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(void, gen_ptr_00489afc));
    frame.slot_1c = gen_data_00489b00;
    FUN_0040acd0(gen_arru32_004f1b90, gen_str_004a4730, &frame.slot_20, gen_arru8_004f1b64);
  }
  return;
}
