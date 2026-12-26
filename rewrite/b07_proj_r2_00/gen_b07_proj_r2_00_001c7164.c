/* GT PSP EBOOT 0x001c7164 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c7164(Arg0Object_6b67ce *object)
{
  Frame_001c7164 frame;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 stride;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c5fd8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c6230);
  FUN_003fdf00(object->u32_150, object->u32_154, frame.slot_2d);
  offset = object->u32_150;
  if (offset != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)offset), gt_ptr_from_u32((u32)(object->u32_158 - offset)), gt_ptr_from_u32(4));
  }
  FUN_003fdf00(object->u32_144, object->u32_148, &frame.slot_2e);
  delta = object->u32_144;
  if (delta != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)delta), gt_ptr_from_u32((u32)(object->u32_14c - delta)), gt_ptr_from_u32(4));
  }
  FUN_003eaa84(object->u32_138, object->u32_13c, &frame.slot_2f);
  distance = object->u32_138;
  if (distance != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)distance), gt_ptr_from_u32(((object->u32_140 - distance) >> 2) << 2), gt_ptr_from_u32(4));
  }
  FUN_003eaa84(object->u32_12c, object->u32_130, &frame.slot_30);
  stride = object->u32_12c;
  if (stride != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)stride), gt_ptr_from_u32(((object->u32_134 - stride) >> 2) << 2), gt_ptr_from_u32(4));
  }
  FUN_00209d40(object);
  thunk_FUN_00331254(object, 0x170, 4);
}
