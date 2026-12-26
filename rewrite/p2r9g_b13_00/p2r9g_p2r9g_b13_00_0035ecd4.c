/* GT PSP EBOOT 0x0035ecd4 - leaf helper */
#include "p2r9g_b13_00.h"
void *p2r9g_p2r9g_b13_00_0035ecd4(Arg0Object_01d40e *object, u32 value2, Arg2Object_a11ed4 *object3, s32 value4)
{
  Frame_0035ecd4 frame;
  LocalView_p2r9g_b13_00_0035ecd4_ptr *object_ptr;
  frame.slot_3c = 0;
  object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035ecd4_ptr, object->ptr_0)) + (-4)))));
  frame.slot_30 = 0x10;
  GT_STORE_P(frame.slot_40 , 0);
  frame.slot_38 = 0;
  frame.slot_34 = 0;
  GT_LOAD_FN(Vcall_0035ecd4_1, GT_LOAD_P(Vtable_0035ecd4_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, value4, 6, object3, ((s32) ((__INTPTR_TYPE__) object)) + (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035ecd4_ptr, object->ptr_0)) + (-8)))), value2, object, &frame.slot_40);
  if (GT_LOAD_P(void, frame.slot_40) == 0)
  {
    return 0;
  }
  if ((frame.slot_34 & 6) == 6)
  {
    return GT_LOAD_P(void, frame.slot_40);
  }
  if (((frame.slot_38 & frame.slot_3c) & 6) == 6)
  {
    return GT_LOAD_P(void, frame.slot_40);
  }
  if ((frame.slot_38 & 5) == 4)
  {
    return 0;
  }
  if (frame.slot_34 == 0)
  {
    if (value4 < 0)
    {
      if (value4 != (-2))
      {
        frame.slot_34 = GT_LOAD_FN(Vcall_0035ecd4_2, GT_LOAD_P(Vtable_0035ecd4_object3, object3->ptr_0)->ptr_20)(object3, value4, GT_LOAD_P(void, frame.slot_40), value2, object);
        goto label_1;
      }
    }
    else
    {
      frame.slot_34 = 6;
      if (object == (GT_LOAD_P(void, frame.slot_40) + value4))
        goto label_1;
    }
    frame.slot_34 = 0;
  }
  label_1:
  if ((frame.slot_34 & 6) == 6)
  {
    return GT_LOAD_P(void, frame.slot_40);
  }

  return 0;
}
