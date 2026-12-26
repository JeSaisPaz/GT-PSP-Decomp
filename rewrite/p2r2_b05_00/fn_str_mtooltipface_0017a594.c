/* GT PSP EBOOT 0x0017a594 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtooltipface_0017a594(s32 value, s32 value2)
{
  Frame_0017a594 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      thunk_FUN_003304b0(gen_arru8_004f0100);
      FUN_0028e114(gen_arru32_004f00d4, gen_str_0049f3b8, 0x240, gen_code_0017a298, gen_code_0017b128, gen_code_0017a2bc);
      FUN_37d6_00179534(gen_arru32_004f00c4, gen_str_0049f3b8, gt_u32_from_ptr((const void *)gen_func_0017bccc), gt_u32_from_ptr((const void *)gen_func_0017bc88));
      GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00487f18));
      frame.slot_1c = gen_data_00487f1c;
      FUN_003eaa60(gen_arru32_004f00f0, gen_str_0049f3c8, &frame.slot_20, gen_arru8_004f00c4);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f0100);
    return;
  }
  return;
}
