/* GT PSP EBOOT 0x001f8fb8 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f8fb8(Arg0Object_67b509 *object)
{
  Frame_001f8fb8 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c3808);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c39a4);
  FUN_002579ec(((void *) object) + 0x68);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_64)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_64)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  return FUN_001b7ac8(object);
}
