/* GT PSP EBOOT 0x0032f218 - leaf helper */
#include "p2r3_b12_00.h"
void gen_p2r3_b12_00_0032f218(void)
{
  Frame_0032f218 frame;
  u32 result;
  sceCtrlSetSamplingMode_00476be8(1);
  sceCtrlSetSamplingCycle_00476bf8(0);
  if (GT_LOAD_P(void, gen_ptr_005651e0) == 0)
  {
    GT_STORE_P(frame.slot_20 , gen_code_0032f534);
    gen_u8_005651e4 = 0;
    GT_STORE_P(frame.slot_1c , gen_arru8_005651d8);
    result = FUN_0032a314(3, 0);
    result = FUN_0032a134(result);
    GT_STORE_P(gen_ptr_005651e0 , (GT_PTR32(void) *) FUN_00317a54(&frame.slot_20, result));
    FUN_0032a214(GT_LOAD_P(void, gen_ptr_005651e0));
  }
  return;
}
