/* GT PSP EBOOT 0x00182058 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_00182058(Arg0Object_c3ebb4 *object)
{
  Frame_00182058 frame;
  s32 state;
  u32 *aux_ptr;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_30)) + (-0xc));
  GT_STORE_P(object->ptr_0 , gen_tbl_004ca1a8);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_30)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  FUN_001e8c78(object);
  FUN_00360654(object);
  return;
}
