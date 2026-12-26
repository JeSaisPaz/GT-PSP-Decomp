/* GT PSP EBOOT 0x002c464c - leaf helper */
#include "g2m_b11.h"
u32 gen_g2m_b11_002c464c(void)
{
  Frame_002c464c frame;
  u32 result;
  u32 call_result;
  gen_data_004dbb3c = 0;
  FUN_0032aeb8(gen_arrs32_004fbf58);
  FUN_0032aeb8(gen_arrs32_004fbf44);
  FUN_0032aeb8(gen_arrs32_004fbf30);
  FUN_00333640(frame.slot_210, gen_str_004b0780, 0x90, 0x20, 0x18, 0x18, 0x20, 0x30, 8, 0, 1, 0, 0, 0, 0x20, 0x10, 0x10, 0x200, 0, 0x1000, 2);
  FUN_002d5738(gen_code_002c4634);
  FUN_002d5748(gen_code_002c4644);
  fn_sgxsys_002d50ac(frame.slot_210);
  sceAtracReinit_00476b20(0, 2);
  FUN_002ebb40(0, 5);
  FUN_002ebc14(0, 0x23, 0x23);
  FUN_002ebc74(0, 0, 0x1e);
  FUN_002ebc74(0, 1, 0x1e);
  gen_u8_004fbf99 = 1;
  frame.slot_21c = 0x1000;
  GT_STORE_P(frame.slot_218 , (void *) gen_code_002c448c);
  frame.slot_214 = 0;
  frame.slot_220 = 0;
  result = FUN_0032a314(2, 0);
  call_result = FUN_0032a134(result);
  gen_data_004fbf9c = FUN_0031792c(&frame.slot_218, &frame.slot_220, call_result, 0);
  return FUN_002e801c(gen_code_002c4928);
}
