/* GT PSP EBOOT 0x002a7f00 - leaf helper */
#include "g2m_b10.h"
u32 fn_str_stushort_002a7f00(u32 *object)
{
  Frame_002a7f00 frame;
  LocalView_g2m_b10_002a7f00_ptr *object_ptr;
  object_ptr = (void *) FUN_00257c20(0x38, 4);
  FUN_00265b3c(frame.slot_20, gen_str_004af22c);
  FUN_0024e660(object_ptr, frame.slot_20);
  FUN_00265d68(frame.slot_20);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d0e58);
  GT_STORE_P(frame.slot_1c , (void *) object_ptr);
  thunk_FUN_00257ab8(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_00257ad8(object, frame.slot_18[0]);
  }
  return FUN_002579ec(frame.slot_18);
}
