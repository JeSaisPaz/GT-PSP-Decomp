/* GT PSP EBOOT 0x001f45e0 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f45e0(Arg0Object_f2ea31 *object)
{
  Frame_001f45e0 frame;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c3c38);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c3e24);
  FUN_fixc9b04e_003e1b74(GT_LOAD_P(void, object->voidptr_a8), GT_LOAD_P(void, object->voidptr_ac), frame.slot_20);
  offset = object->u32_a8;
  if (offset != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32) offset), ((object->u32_b0 - offset) >> 6) << 6, 4);
  }
  FUN_001d4d30(object);
  return thunk_FUN_00331254(object, 0xb8, 4);
}
