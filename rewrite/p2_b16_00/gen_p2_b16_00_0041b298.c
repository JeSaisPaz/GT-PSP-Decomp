/* GT PSP EBOOT 0x0041b298 - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_0041b298(u32 value, u32 value2, Arg2Object_cd63f9 *object3)
{
  Frame_0041b298 frame;
  frame.slot_14 = object3->u32_4;
  frame.slot_18 = object3->u32_0;
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_0048aa8c));
  frame.slot_1c = gen_data_0048aa90;
  return FUN_0041b1d4(value, value2, &frame.slot_20, &frame.slot_18);
}
