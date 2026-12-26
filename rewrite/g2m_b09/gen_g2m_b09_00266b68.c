/* GT PSP EBOOT 0x00266b68 - leaf helper */
#include "g2m_b09.h"
void gen_g2m_b09_00266b68(u32 *object)
{
  Frame_00266b68 frame;
  LocalView_g2m_b09_00266b68_ptr *object_ptr;
  FUN_002656e4(frame.slot_2c);
  object_ptr = (void *) FUN_00257c20(0x18, 4);
  FUN_00272acc(object_ptr);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004b2b88);
  FUN_0026572c(((void *) object_ptr) + 0x14, frame.slot_2c);
  GT_STORE_P(frame.slot_30 , (void *) object_ptr);
  thunk_FUN_00257ab8(frame.slot_28, &frame.slot_30);
  if (object != frame.slot_28)
  {
    FUN_00257ad8(object, frame.slot_28[0]);
  }
  FUN_002579ec(frame.slot_28);
  FUN_00265d68(frame.slot_2c);
  return;
}
