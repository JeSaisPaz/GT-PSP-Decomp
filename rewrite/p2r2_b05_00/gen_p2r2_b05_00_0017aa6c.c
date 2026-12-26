/* GT PSP EBOOT 0x0017aa6c - leaf helper */
#include "p2r2_b05_00.h"
u32 gen_p2r2_b05_00_0017aa6c(Arg0Object_390d9e *object)
{
  Frame_0017aa6c frame;
  s32 state;
  u32 *aux_ptr;
  s32 offset;
  s32 delta;
  s32 status;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c8ab8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c8cf4);
  FUN_002579ec(((void *) object) + 0x1f8);
  FUN_002579ec(((void *) object) + 0x1f4);
  FUN_003eae28(((void *) object) + 0x1e4);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1e0)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1e0)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_2d);
  }
  GT_STORE_P(object->ptr_f0 , gen_tbl_004ca158);
  FUN_003eaa84(object->u32_1d4, object->u32_1d8, &frame.slot_2e);
  offset = object->u32_1d4;
  if (offset != 0)
  {
    thunk_FUN_00331254(offset, ((object->u32_1dc - offset) >> 2) << 2, 4);
  }
  FUN_003eaa84(object->u32_1bc, object->u32_1c0, &frame.slot_2f);
  delta = object->u32_1bc;
  if (delta != 0)
  {
    thunk_FUN_00331254(delta, ((object->u32_1c4 - delta) >> 2) << 2, 4);
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_120)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((status = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_120)) + (-4)), 0xffffffff), status < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_30);
  }
  FUN_00179548(&object->voidptr_f0);
  FUN_00167c0c(object);
  return thunk_FUN_2d65_00257c54(object, 0x240, 4);
}
