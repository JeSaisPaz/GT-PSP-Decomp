/* GT PSP EBOOT 0x003965c4 - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_insert_aux_003965c4(Arg0Object_1c41be *object, u32 *object2, u32 *object3)
{
  Frame_003965c4 frame;
  u32 *cursor;
  s32 offset;
  u32 state;
  u32 word;
  u32 status;
  s32 result;
  s32 delta;
  u32 value;
  cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (cursor != GT_LOAD_P(void, object->voidptr_8))
  {
    if (cursor == 0)
    {
      offset = 0;
    }
    else
    {
      *cursor = cursor[-1];
      offset = object->s32_4;
    }
    object->s32_4 = offset + 4;
    value = *object3;
    FUN_5ca4_00375bac(offset - (((offset + (-4)) - ((s32) ((__INTPTR_TYPE__) object2))) & 0xfffffffcU), object2, (((offset + (-4)) - ((s32) ((__INTPTR_TYPE__) object2))) & 0xfffffffcU));
    *object2 = value;
    return;
  }
  state = (((s32) ((__INTPTR_TYPE__) cursor)) - object->s32_0) >> 2;
  if (state == 0x3fffffff)
  {
    FUN_1eba_00356ddc(gen_str_0049c058);
    state = 0x3fffffff;
  }
  status = 1;
  if (state == 0)
  {
    label_1:
    offset = status << 2;

  }
  else
  {
    status = state << 1;
    offset = -4;
    if (state <= status)
    {
      delta = 0;
      offset = 0;
      if (status == 0)
        goto label_2;
      goto label_1;
    }
  }
  delta = FUN_e041_00331da0(offset);
  label_2:
  cursor = (void *) FUN_00396594((u32 *) ((__INTPTR_TYPE__) object->s32_0), object2, (u32 *) ((__INTPTR_TYPE__) delta));

  if (cursor == 0)
  {
    result = object->s32_4;
  }
  else
  {
    *cursor = *object3;
    result = object->s32_4;
  }
  result = FUN_cdf0_00396594(object2, result, (u32 *) (((u8 *) cursor) + 4), frame.slot_3f);
  FUN_00396584(object->s32_0, object->s32_4, &frame.slot_40);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  object->s32_8 = delta + offset;
  object->s32_4 = result;
  object->s32_0 = delta;
  return;
}
