/* GT PSP EBOOT 0x001d1a90 - leaf helper */
#include "g2m_b07.h"
u32 gen_g2m_b07_001d1a90(u32 *object)
{
  Frame_001d1a90 frame;
  LocalView_g2m_b07_001d1a90_ptr *object_ptr;
  object_ptr = (void *) FUN_00257c20(0x40, 4);
  FUN_001d2378(0.0f, 0.0f, object_ptr, 0, 0, 0, 0, 0);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c5758);
  object_ptr->u8_3c = 0;
  GT_STORE_P(frame.slot_20 , (void *) object_ptr);
  thunk_FUN_00257ab8(frame.slot_1c, &frame.slot_20);
  if (object != frame.slot_1c)
  {
    FUN_00257ad8(object, frame.slot_1c[0]);
  }
  return FUN_002579ec(frame.slot_1c);
}
