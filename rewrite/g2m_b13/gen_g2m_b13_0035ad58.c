/* GT PSP EBOOT 0x0035ad58 - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_0035ad58(Arg0Object_bcf16f *object)
{
  Frame_0035ad58 frame;
  s32 state;
  u32 *aux_ptr;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-0xc));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d6ec8);
  if ((aux_ptr != gen_arru32_00573498) && ((state = FUN_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-4)), 0xffffffff), state < 1)))
  {
    thunk_FUN_00360654(aux_ptr, frame.slot_20);
  }
  FUN_003600f4(object);
  FUN_00360654(object);
  return;
}
