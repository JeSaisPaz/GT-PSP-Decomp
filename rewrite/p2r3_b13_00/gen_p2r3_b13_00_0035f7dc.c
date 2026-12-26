/* GT PSP EBOOT 0x0035f7dc - leaf helper */
#include "p2r3_b13_00.h"
void *gen_p2r3_b13_00_0035f7dc(s32 value, Arg1Object_b9f94c *object2, Arg2Object_fa30d1 *object3)
{
  Frame_0035f7dc frame;
  u8 state;
  s8 *aux_ptr;
  u8 *temp_ptr;
  void *cursor;
  u32 result;
  result = 0;
  if (value != 0)
  {
    result = FUN_0036e6fc(value);
  }
  object3->u32_0 = result;
  state = object2->u8_0;
  if (state == 0xff)
  {
    object3->u32_4 = result;
    aux_ptr = ((void *) object2) + 2;
    state = object2->s8_1;
    object3->s8_14 = state;
  }
  else
  {
    result = FUN_0035f574(state, value);
    aux_ptr = FUN_0035f6a0(state, result, &object2->s8_1, &object3->u32_4);
    state = *aux_ptr;
    aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
    object3->s8_14 = state;
  }
  if (state == 0xff)
  {
    GT_STORE_P(object3->ptr_c , 0);
    object3->s8_15 = *aux_ptr;
    cursor = FUN_0035f614((s8 *) (((u8 *) aux_ptr) + 1), frame.slot_30);
    GT_STORE_P(object3->ptr_10 , cursor + frame.slot_30[0]);
    return cursor;
  }
  temp_ptr = FUN_0035f614(aux_ptr, frame.slot_30);
  GT_STORE_P(object3->ptr_c , temp_ptr + frame.slot_30[0]);
  object3->u8_15 = *temp_ptr;
  cursor = FUN_dbe8_0035f614(temp_ptr + 1, frame.slot_30);
  GT_STORE_P(object3->ptr_10 , cursor + frame.slot_30[0]);
  return cursor;
}
