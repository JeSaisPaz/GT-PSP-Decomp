/* GT PSP EBOOT 0x00471770 - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_00471770(Arg0Object_9eba0d *object)
{
  Frame_00471770 frame;
  s32 state;
  u32 *aux_ptr;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-0xc));
  if ((aux_ptr == gen_arru32_00573498) || ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-4)), 0xffffffff), 0 < state)))
  {
    return;
  }
  thunk_FUN_fc43_00360654(aux_ptr, frame.slot_20);
  return;
}
