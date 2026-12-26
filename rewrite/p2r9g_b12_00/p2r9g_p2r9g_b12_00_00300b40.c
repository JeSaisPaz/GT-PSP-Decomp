/* GT PSP EBOOT 0x00300b40 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00300b40(Arg0Object_504053 *object, u32 value2, u32 value3)
{
  Frame_00300b40 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s16 state;
  LocalView_p2r9g_b12_00_00300b40_tmp *object_ptr;
  object_ptr = (void *) FUN_002ffb98(object, value2);
  FUN_00300a40(object->u32_0, object_ptr, value3);
  if ((object_ptr->u16_e2 & 0x4000) != 0)
  {
    GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(void, object->voidptr_0));
    frame.slot_50 = (((u32) (((u32) GenLoadLE(&frame.slot_50, 1, 3)) & 16777215)) << 8) | (((u32) ((s8) ((__INTPTR_TYPE__) object_ptr))) & 255);
    GT_STORE_P(frame.slot_28 , (void *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00300b40_1, frame.slot_2c)->voidptr_0) + ((*((s16 *) (((u8 *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00300b40_1, frame.slot_2c))[0x1f])) + ((object_ptr->s16_ea * 6))))) * 0xf0)));
    frame.slot_30 = frame.slot_50;
    GT_STORE_P(frame.slot_24 , 0);
    while (GT_LOAD_P(void, frame.slot_28) != 0)
    {
      if (object_ptr != GT_LOAD_P(void, frame.slot_28))
      {
        FUN_002ffe1c(object->u32_0, value2, GT_LOAD_P(void, frame.slot_28), value3);
      }
      GT_STORE_P(frame.slot_24 , (void *) GT_LOAD_P(void, frame.slot_28));
      state = FUN_00442d74(GT_LOAD_P(void, frame.slot_28), &frame.slot_30, object_ptr);
      GT_STORE_P(frame.slot_28 , 0);
      if ((-1) < state)
      {
        GT_STORE_P(frame.slot_28 , (void *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00300b40_1, frame.slot_2c)->voidptr_0) + (state * 0xf0)));
      }
    }

  }
  return;
}
