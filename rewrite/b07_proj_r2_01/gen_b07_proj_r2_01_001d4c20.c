/* GT PSP EBOOT 0x001d4c20 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d4c20(Arg0Object_8816ba *object)
{
  Frame_001d4c20 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b8de0);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_78)) + (-0xc));
  GT_STORE_P(object->ptr_38 , gen_tbl_004b8fcc);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_78)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  FUN_0020c1f8(object);
  thunk_FUN_00331254(object, 0xa8, 4);
}
