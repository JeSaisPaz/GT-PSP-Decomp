/* GT PSP EBOOT 0x00201884 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00201884(Arg0Object_f2ea31 *object)
{
  Frame_00201884 frame;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c31a0);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c338c);
  FUN_fixc9b04e_003e1c58(GT_LOAD_P(void, object->voidptr_a8), GT_LOAD_P(void, object->voidptr_ac), frame.slot_20);
  offset = object->u32_a8;
  if (offset != 0)
  {
    thunk_FUN_00331254(offset, ((object->u32_b0 - offset) >> 5) << 5, 4);
  }
  return FUN_001d4d30(object);
}
