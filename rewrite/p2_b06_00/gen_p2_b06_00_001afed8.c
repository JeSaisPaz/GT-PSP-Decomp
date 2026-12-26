/* GT PSP EBOOT 0x001afed8 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001afed8(Arg0Object_966ef1 *object)
{
  Frame_001afed8 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b7320);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b7578);
  thunk_FUN_003447b8(((void *) object) + 0x120);
  FUN_002579ec(((void *) object) + 0x11c);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_118)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_118)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  FUN_001fe98c(object);
  return thunk_FUN_2d65_00257c54(object, 0x130, 4);
}
