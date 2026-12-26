/* GT PSP EBOOT 0x001d13bc - leaf helper */
#include "g3_missing.h"
u32 gen_g3_missing_001d13bc(u32 *object)
{
  Frame_001d13bc frame;
  LocalView_g3_missing_001d13bc_ptr *object_ptr;
  object_ptr = (void *) FUN_00257c20(0x3c, 4);
  FUN_001d2378(0.0f, 0.0f, object_ptr, 0, 0, 0, 0, 0);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c5888);
  GT_STORE_P(frame.slot_20 , (void *) object_ptr);
  thunk_FUN_00257ab8(frame.slot_1c, &frame.slot_20);
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  return FUN_002579ec(frame.slot_1c);
}
