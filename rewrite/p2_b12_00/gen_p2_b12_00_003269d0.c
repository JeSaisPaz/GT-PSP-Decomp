/* GT PSP EBOOT 0x003269d0 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_003269d0(Arg0Object_13af64 *object, Arg1Object_5d202b *object2)
{
  Frame_003269d0 frame;
  s32 offset;
  u32 *aux_ptr;
  u32 word;
  s32 delta;
  u32 *temp_ptr;
  u32 *call_ptr;
  u32 state;
  s32 distance;
  object->u32_0 = object2->u32_0;
  offset = object2->u32_4;
  delta = object2->u32_8;
  object->u32_4 = 0;
  state = (delta - offset) >> 2;
  object->u32_8 = 0;
  object->u32_c = 0;
  if (0x3fffffff < state)
  {
    FUN_003569c8();
  }
  distance = FUN_6e44_0035e344(state * 4);
  object->u32_c = distance + (state * 4);
  object->u32_4 = distance;
  object->u32_8 = distance;
  frame.slot_2c[0] = 0;
  thunk_FUN_0044c3ac(distance, state, frame.slot_2c, frame.slot_30);
  aux_ptr = GT_LOAD_P(void, object->voidptr_4);
  temp_ptr = GT_LOAD_P(void, object2->voidptr_4);
  call_ptr = (u32 *) (((u8 *) aux_ptr) + (state * 4));
  GT_STORE_P(object->ptr_8 , (void *) call_ptr);
  for (; aux_ptr <= ((u32 *) (((u8 *) call_ptr) + (-4))); aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4))
  {
    word = *temp_ptr;
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
    *aux_ptr = word;
  }

  return;
}
