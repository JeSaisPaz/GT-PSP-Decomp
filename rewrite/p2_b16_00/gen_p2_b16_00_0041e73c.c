/* GT PSP EBOOT 0x0041e73c - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_0041e73c(Arg0Object_981e76 *object)
{
  Frame_0041e73c frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cf6c0);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1c)) + (-0xc));
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1c)) + (-4)), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, frame.slot_1f);
    }
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_18)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_18)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_20);
  }
  GT_STORE_P(object->ptr_0 , gen_tbl_004cf680);
  return thunk_FUN_2d65_00257c54(object, 0x24, 4);
}
