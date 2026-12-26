/* GT PSP EBOOT 0x002033e0 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002033e0(u32 value, Arg1Object_d8abf2 *object2)
{
  Frame_002033e0 frame;
  u8 word;
  s32 offset;
  float value_f;
  (void) value;
  value_f = FUN_001a4b68(object2);
  frame.slot_24 = FUN_001a4b80(object2);
  offset = 0;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  frame.slot_30 = 0;
  frame.slot_2c = 0;
  frame.slot_28 = value_f;
  GT_LOAD_FN(Vcall_002033e0_1, GT_LOAD_P(Vtable_002033e0_object2, object2->ptr_0)->ptr_10c)(object2, gen_data_00488c00, 2, &frame.slot_30, 0, 0);
  return;
}
