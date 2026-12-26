/* GT PSP EBOOT 0x00305448 - leaf helper */
#include "p2r3_b12_00.h"
s32 gen_p2r3_b12_00_00305448(u32 value)
{
  Frame_00305448 frame;
  u32 result;
  u32 call_result;
  frame.slot_1c = 0x2000;
  GT_STORE_P(frame.slot_18 , (void *) ((GenCode ) gen_func_003058a8));
  frame.slot_20 = 0;
  frame.slot_14 = value;
  result = FUN_0032a314(3, 0xfffffffa);
  call_result = FUN_0032a134(result);
  GT_STORE_P(gen_ptr_0054344c , (GT_PTR32(void) *) fn_str_pdi_08d_0032a7dc(&frame.slot_18, &frame.slot_20, call_result));
  return FUN_0032a214(GT_LOAD_P(void, gen_ptr_0054344c));
}
