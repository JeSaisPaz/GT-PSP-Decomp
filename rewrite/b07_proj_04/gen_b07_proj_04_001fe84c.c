/* GT PSP EBOOT 0x001fe84c - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fe84c(Arg0Object_5ecfda *object)
{
  Frame_001fe84c frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b5a00);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b5c58);
  FUN_002579ec(((void *) object) + 0x10c);
  FUN_002579ec(((void *) object) + 0x108);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_104)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_104)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  FUN_001b4884(((void *) object) + 0xe8);
  FUN_00167c0c(object);
  thunk_FUN_00331254(object, 0x120, 4);
}
