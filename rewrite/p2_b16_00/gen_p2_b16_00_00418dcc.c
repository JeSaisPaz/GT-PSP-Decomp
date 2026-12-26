/* GT PSP EBOOT 0x00418dcc - leaf helper */
#include "p2_b16_00.h"
s32 gen_p2_b16_00_00418dcc(Arg0Object_9eba0d *object, void *value2)
{
  Frame_00418dcc frame;
  u32 offset;
  u32 *aux_ptr;
  u32 delta;
  void *temp_ptr;
  s32 state;
  temp_ptr = GT_LOAD_P(void, object->voidptr_0);
  delta = *((u32 *) (((u8 *) temp_ptr) + (-0xc)));
  frame.slot_30 = delta;
  offset = FUN_9c7e_00331f60(value2);
  frame.slot_2c[0] = offset;
  aux_ptr = frame.slot_2c;
  if (delta <= offset)
  {
    aux_ptr = &frame.slot_30;
  }
  state = FUN_a961_00332170(temp_ptr, value2, *aux_ptr);
  if (state == 0)
  {
    state = delta - offset;
  }
  return state;
}
