/* GT PSP EBOOT 0x0035aea0 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0035aea0(Arg0Object_bcf16f *object)
{
  Frame_0035aea0 frame;
  s32 state;
  u32 *aux_ptr;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-0xc));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d6ee0);
  if ((aux_ptr != gen_arru32_00573498) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-4)), 0xffffffff), state < 1)))
  {
    thunk_FUN_00360654(aux_ptr, frame.slot_20);
  }
  FUN_003600f4(object);
  return;
}
