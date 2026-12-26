/* GT PSP EBOOT 0x00208424 - leaf helper */
#include "g2m_b08.h"
u32 gen_g2m_b08_00208424(u32 *object)
{
  Frame_00208424 frame;
  LocalView_g2m_b08_00208424_ptr *object_ptr;
  object_ptr = (void *) FUN_00257c20(0x34, 4);
  FUN_00161984(object_ptr, 0, 0);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c2f40);
  object_ptr->u32_24 = 0;
  object_ptr->u32_28 = 0;
  object_ptr->u32_2c = 0;
  object_ptr->u32_30 = 0;
  GT_STORE_P(frame.slot_20 , (void *) object_ptr);
  thunk_FUN_00257ab8(frame.slot_1c, &frame.slot_20);
  if (object != frame.slot_1c)
  {
    FUN_00257ad8(object, frame.slot_1c[0]);
  }
  return FUN_002579ec(frame.slot_1c);
}
