/* GT PSP EBOOT 0x001fc648 - leaf helper */
#include "g2x_extra.h"
void fn_str_children_001fc648(s32 value, s32 value2)
{
  Frame_001fc648 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      thunk_FUN_003304b0(gen_arru8_004f1d34);
      FUN_0028e114(gen_arru32_004f1cb8, gen_str_004a4a8c, 0x120, gen_code_001fc3c8, gen_code_001ff070, gen_code_001fc3ec);
      FUN_00179534(gen_arru32_004f1ca8, gen_str_004a4a8c, gt_u32_from_ptr((const void *) gen_func_001fed50), gt_u32_from_ptr((const void *) gen_func_001fe808));
      GT_STORE_P(frame.slot_18 , (void *) GT_LOAD_P(void, gen_ptr_00489bd8));
      frame.slot_14 = gen_data_00489bdc;
      FUN_0040b5e0(gen_arru32_004f1d24, gen_arru8_004a4a98, &frame.slot_18, gen_arru8_004f1ca8);
      GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(void, gen_ptr_00489bd0));
      frame.slot_1c = gen_data_00489bd4;
      FUN_0040b5e0(gen_arru32_004f1d14, gen_str_004a4aa0, &frame.slot_20, gen_arru8_004f1ca8);
      GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, gen_ptr_00489bc8));
      frame.slot_24 = gen_data_00489bcc;
      FUN_0040b5e0(gen_arru32_004f1d04, gen_str_004a4aac, &frame.slot_28, gen_arru8_004f1ca8);
      GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00489bc0));
      frame.slot_2c = gen_data_00489bc4;
      FUN_0040b5e0(gen_arru32_004f1cf4, gen_str_004a4ab8, &frame.slot_30, gen_arru8_004f1ca8);
      GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_00489bb8));
      frame.slot_34 = gen_data_00489bbc;
      FUN_0040b5e0(gen_arru32_004f1ce4, gen_str_004a4ac4, &frame.slot_38, gen_arru8_004f1ca8);
      GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_00489bb0));
      frame.slot_3c = gen_data_00489bb4;
      FUN_0040b5e0(gen_arru32_004f1cd4, gen_str_004a4ad4, &frame.slot_40, gen_arru8_004f1ca8);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f1d34);
    return;
  }
  return;
}
