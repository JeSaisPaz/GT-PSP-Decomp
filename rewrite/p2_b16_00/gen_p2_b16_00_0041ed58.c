/* GT PSP EBOOT 0x0041ed58 - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_0041ed58(Arg0Object_d409dd *object)
{
  Frame_0041ed58 frame;
  s32 state;
  u32 *aux_ptr;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_14)) + (-0xc));
  GT_STORE_P(object->ptr_0 , gen_tbl_004cf150);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_14)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  FUN_1eba_002740b0(object);
  return thunk_FUN_2d65_00257c54(object, 0x1c, 4);
}
