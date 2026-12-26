/* GT PSP EBOOT 0x0041b4c8 - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_0041b4c8(u32 value, u32 value2, Arg2Object_cd63f9 *object3)
{
  Frame_0041b4c8 frame;
  frame.slot_14 = object3->u32_4;
  frame.slot_18 = object3->u32_0;
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_0048abe0));
  frame.slot_1c = gen_data_0048abe4;
  return FUN_0041b404(value, value2, &frame.slot_20, &frame.slot_18);
}
