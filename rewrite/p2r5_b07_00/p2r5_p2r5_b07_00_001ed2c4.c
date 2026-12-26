/* GT PSP EBOOT 0x001ed2c4 - leaf helper */
#include "p2r5_b07_00.h"
void p2r5_p2r5_b07_00_001ed2c4(Arg0Object_831836 *object, void *value2, s32 value3, u32 *object4)
{
  Frame_001ed2c4 frame;
  void *cursor;
  u32 *aux_ptr;
  s32 offset;
  s32 delta;
  delta = 0;
  offset = value3 * 4;
  FUN_001f9978(object);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b65f8);
  thunk_FUN_422e_00272abc(((void *) object) + 0x1c, value2);
  object->u32_20 = 0;
  object->u32_24 = 0;
  object->u32_28 = 0;
  cursor = FUN_00257c20(offset, 4);
  GT_STORE_P(object->ptr_28 , cursor + offset);
  GT_STORE_P(object->ptr_20 , cursor);
  GT_STORE_P(object->ptr_24 , cursor);
  FUN_00272aa0(frame.slot_3c);
  FUN_00381af4(cursor, value3, frame.slot_3c, frame.slot_40);
  FUN_002579ec(frame.slot_3c);
  cursor = GT_LOAD_P(void, object->voidptr_20);
  GT_STORE_P(object->ptr_24 , offset + cursor);
  if (0 < value3)
  {
    while (1)
    {
      aux_ptr = (delta * 4) + cursor;
      delta = delta + 1;
      if (object4 != aux_ptr)
      {
        FUN_8cdc_00257ad8(aux_ptr, *object4);
      }
      object4 = (u32 *) (((u8 *) object4) + 4);
      if (value3 == delta)
        break;
      cursor = GT_LOAD_P(void, object->voidptr_20);
    }

  }
  return;
}
