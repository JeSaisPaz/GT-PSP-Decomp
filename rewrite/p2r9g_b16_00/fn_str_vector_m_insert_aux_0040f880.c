/* GT PSP EBOOT 0x0040f880 - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_insert_aux_0040f880(Arg0Object_76c4d7 *object, u32 *object2, u32 *object3)
{
  Frame_0040f880 frame;
  u32 state;
  s32 offset;
  u32 *cursor;
  s32 delta;
  u32 status;
  s32 distance;
  s32 result;
  u32 word;
  cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (cursor != GT_LOAD_P(void, object->voidptr_8))
  {
    if (cursor == 0)
    {
      delta = 0;
    }
    else
    {
      *cursor = cursor[-1];
      delta = object->s32_4;
    }
    object->s32_4 = delta + 4;
    word = *object3;
    FUN_5ca4_00375bac(delta - (((delta + (-4)) - ((s32) ((__INTPTR_TYPE__) object2))) & 0xfffffffcU), object2, (((delta + (-4)) - ((s32) ((__INTPTR_TYPE__) object2))) & 0xfffffffcU));
    *object2 = word;
    return;
  }
  state = (((s32) ((__INTPTR_TYPE__) cursor)) - object->s32_0) >> 2;
  if (state == 0x3fffffff)
  {
    state = FUN_73c9_00356ddc(gen_str_004a51f0);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    delta = -4;
    if (status < state)
      goto label_1;
  }
  delta = status << 2;
  label_1:
  offset = FUN_2dd3_00257c20(delta, 4);

  cursor = (void *) FUN_fix32c528_003eb178(GT_LOAD_P(void, object->voidptr_0), object2, offset, frame.slot_3e);
  if (cursor == 0)
  {
    result = object->s32_4;
  }
  else
  {
    *cursor = *object3;
    result = object->s32_4;
  }
  result = FUN_cdf0_003eb178(object2, result, (u32 *) (((u8 *) cursor) + 4), &frame.slot_3f);
  FUN_003eb140(object->s32_0, object->s32_4, &frame.slot_40);
  distance = object->s32_0;
  if (distance != 0)
  {
    thunk_FUN_00331254(distance, ((object->s32_8 - distance) >> 2) << 2, 4);
  }
  object->s32_8 = offset + delta;
  object->s32_4 = result;
  object->s32_0 = offset;
  return;
}
