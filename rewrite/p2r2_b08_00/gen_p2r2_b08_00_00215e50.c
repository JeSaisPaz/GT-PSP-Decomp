/* GT PSP EBOOT 0x00215e50 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00215e50(Arg0Object_ed124e *object)
{
  Frame_00215e50 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc658);
  FUN_002579ec(((void *) object) + 0x24);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  FUN_00179548(object);
  FUN_00360654(object);
  return;
}
