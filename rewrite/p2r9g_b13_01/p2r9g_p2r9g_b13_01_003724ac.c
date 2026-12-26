/* GT PSP EBOOT 0x003724ac - leaf helper */
#include "p2r9g_b13_01.h"
Arg1Object_c8e335 *p2r9g_p2r9g_b13_01_003724ac(Arg0Object_9d3597 *value, Arg1Object_c8e335 *object2, s32 value3)
{
  Frame_003724ac frame;
  s32 *aux_ptr;
  void *temp_ptr;
  s32 offset;
  u32 state;
  void *call_ptr;
  u32 status;
  u32 word;
  s32 mode;
  void *data_ptr;
  state = (value->u32_10 & 0x7ff) >> 3;
  data_ptr = (void *) FUN_00371edc(state, value);
  if (object2->s32_0 == 0)
  {
    return 0;
  }
  mode = 0;
  do
  {
    while (object2->s32_4 == 0)
    {
      offset = object2->s32_0;
      label_1:
      aux_ptr = (s32 *) ((((u8 *) object2) + offset) + 4);

      object2 = (Arg1Object_c8e335 *) ((((u8 *) object2) + offset) + 4);
      if ((*aux_ptr) == 0)
      {
        return 0;
      }
    }

    if (((value->u32_10 & 4) != 0) && ((offset = ((s32) ((__INTPTR_TYPE__) object2)) + (4 - object2->s32_4), mode != offset)))
    {
      state = FUN_00371f68(offset);
      data_ptr = (void *) FUN_00371edc(state & 0xff, value);
      mode = offset;
    }
    if (state == 0)
    {
      frame.slot_30 = object2->s32_8;
      frame.slot_2c[0] = object2->s32_c;
      if (frame.slot_30 != 0)
        goto label_2;
      label_3:
      offset = object2->s32_0;

      goto label_1;
    }
    call_ptr = (void *) FUN_5aeb_00371da0(state & 0xff, data_ptr, &object2->s32_8, &frame.slot_30);
    FUN_ec41_00371da0(state & 0xf, 0, call_ptr, frame.slot_2c);
    status = FUN_00371c8c(state & 0xff);
    word = 0xffffffff;
    if (status < 4)
    {
      word = (1 << ((status & 3) << 3)) - 1;
    }
    if ((word & frame.slot_30) != 0)
    {
      label_2:
      if ((value3 - frame.slot_30) < frame.slot_2c[0])
      {
        return object2;
      }

      goto label_3;
    }
    aux_ptr = (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (u32) (__UINTPTR_TYPE__) object2))) + 4);
    object2 = (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (u32) (__UINTPTR_TYPE__) object2))) + 4);
    if ((*aux_ptr) == 0)
    {
      return 0;
    }
  }
  while (1);
}
