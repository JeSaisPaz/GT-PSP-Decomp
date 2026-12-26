/* GT PSP EBOOT 0x00167abc - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00167abc(Arg0Object_969a9b *object)
{
  Frame_00167abc frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b52f8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b5530);
  FUN_5ca4_00161b78(object->u32_80);
  FUN_00164f98(object->u32_d0);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_cc)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_cc)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  FUN_002579ec(((void *) object) + 0xa0);
  FUN_001b4884(((void *) object) + 0x84);
  FUN_001b7ac8(object);
  thunk_FUN_00331254(object, 0xf0, 4);
}
