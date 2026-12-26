/* GT PSP EBOOT 0x0020b5d4 - leaf helper */
#include "p2_b08_00.h"
void fn_str_initial_pause_0020b5d4(s32 value, s32 value2)
{
  Frame_0020b5d4 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_0028e114(gen_arru32_004f212c, gen_str_004a56b4, 0x78, gen_code_0020b050, gen_code_0020d700, gen_code_0020b074);
      thunk_FUN_003304b0(gen_arru8_004f21b0);
      FUN_0031c95c(gen_arru32_004f21a8, gen_arru8_0048a004, 0x10);
      FUN_37d6_00179534(gen_arru32_004f211c, gen_str_004a56b4, gt_u32_from_ptr((const void *)gen_func_0020c1d8), gt_u32_from_ptr((const void *)gen_func_0020c194));
      GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a138));
      frame.slot_14 = gen_data_0048a13c;
      FUN_00410850(gen_arru32_004f2198, gen_str_004a56bc, &frame.slot_18, gen_arru8_004f211c);
      GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a130));
      frame.slot_1c = gen_data_0048a134;
      FUN_00410850(gen_arru32_004f2188, gen_str_004a56cc, &frame.slot_20, gen_arru8_004f211c);
      GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a128));
      frame.slot_24 = gen_data_0048a12c;
      FUN_00410850(gen_arru32_004f2178, gen_str_004a56d4, &frame.slot_28, gen_arru8_004f211c);
      GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a120));
      frame.slot_2c = gen_data_0048a124;
      FUN_00410850(gen_arru32_004f2168, gen_str_004a5604, &frame.slot_30, gen_arru8_004f211c);
      GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a118));
      frame.slot_34 = gen_data_0048a11c;
      FUN_00410850(gen_arru32_004f2158, gen_str_004a56e4, &frame.slot_38, gen_arru8_004f211c);
      GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_0048a110));
      frame.slot_3c = gen_data_0048a114;
      FUN_00410850(gen_arru32_004f2148, gen_str_004a56fc, &frame.slot_40, gen_arru8_004f211c);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f21b0);
    return;
  }
  return;
}
