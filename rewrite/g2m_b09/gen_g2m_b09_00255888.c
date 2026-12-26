/* GT PSP EBOOT 0x00255888 - leaf helper */
#include "g2m_b09.h"
void *gen_g2m_b09_00255888(void *value, u32 value2, Arg2Object_596d0a *value3)
{
  Frame_00255888 frame;
  u32 *aux_ptr;
  LocalView_g2m_b09_00255888_tmp *object_ptr;
  (void) value2;
  aux_ptr = (void *) GT_LOAD_P(void, value3->voidptr_1c);
  if (aux_ptr == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_00255888_tmp, value3->ptr_18);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab9ac);
    }
    aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
  }
  FUN_00281b1c(frame.slot_20, *aux_ptr);
  thunk_FUN_00257a78(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return value;
}
