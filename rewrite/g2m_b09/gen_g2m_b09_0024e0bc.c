/* GT PSP EBOOT 0x0024e0bc - leaf helper */
#include "g2m_b09.h"
u32 gen_g2m_b09_0024e0bc(u32 *object)
{
  Frame_0024e0bc frame;
  LocalView_g2m_b09_0024e0bc_ptr *object_ptr;
  object_ptr = (void *) FUN_00257c20(0x38, 4);
  FUN_00265b3c(frame.slot_20, gen_str_004ab428);
  FUN_0024e660(object_ptr, frame.slot_20);
  FUN_00265d68(frame.slot_20);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004b3e20);
  GT_STORE_P(frame.slot_1c , (void *) object_ptr);
  thunk_FUN_00257ab8(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_00257ad8(object, frame.slot_18[0]);
  }
  return FUN_002579ec(frame.slot_18);
}
