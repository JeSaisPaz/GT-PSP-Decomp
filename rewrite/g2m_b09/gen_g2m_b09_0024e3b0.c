/* GT PSP EBOOT 0x0024e3b0 - leaf helper */
#include "g2m_b09.h"
void *gen_g2m_b09_0024e3b0(void *value, u32 value2, Arg2Object_973075 *value3)
{
  Frame_0024e3b0 frame;
  u32 *aux_ptr;
  LocalView_g2m_b09_0024e3b0_tmp *object_ptr;
  (void) value2;
  aux_ptr = (void *) GT_LOAD_P(void, value3->voidptr_1c);
  if (aux_ptr == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_0024e3b0_tmp, value3->ptr_18);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab454);
    }
    aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
  }
  FUN_0025ba8c(frame.slot_20, *aux_ptr);
  thunk_FUN_00257a78(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return value;
}
