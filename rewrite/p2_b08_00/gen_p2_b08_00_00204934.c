/* GT PSP EBOOT 0x00204934 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00204934(Arg0Object_5dde6a *object)
{
  Frame_00204934 frame;
  s32 offset;
  s32 delta;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b8288);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b84c0);
  FUN_001f5b74(((void *) object) + 0x10c);
  FUN_0040e060(object->u32_100, object->u32_104, frame.slot_1e);
  if (object->u32_100 != 0)
  {
    FUN_5ca4_00331254(object->u32_100);
  }
  FUN_003eaa84(object->u32_f4, object->u32_f8, &frame.slot_1f);
  offset = object->u32_f4;
  if (offset != 0)
  {
    thunk_FUN_00331254(offset, ((object->u32_fc - offset) >> 2) << 2, 4);
  }
  FUN_003eaa84(object->u32_e8, object->u32_ec, &frame.slot_20);
  delta = object->u32_e8;
  if (delta != 0)
  {
    thunk_FUN_00331254(delta, ((object->u32_f0 - delta) >> 2) << 2, 4);
  }
  FUN_00167c0c(object);
  return thunk_FUN_2d65_00257c54(object, 0x1b0, 4);
}
