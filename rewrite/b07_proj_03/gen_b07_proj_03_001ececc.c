/* GT PSP EBOOT 0x001ececc - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001ececc(Arg0Object_d3eb4e *object)
{
  Frame_001ececc frame;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b65f8);
  FUN_003816b0(object->u32_20, object->u32_24, frame.slot_20);
  offset = object->u32_20;
  if (offset != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32) offset), ((object->u32_28 - offset) >> 2) << 2, 4);
  }
  FUN_002579ec(((void *) object) + 0x1c);
  FUN_001f9e00(object);
  thunk_FUN_00331254(object, 0x2c, 4);
  return;
}
