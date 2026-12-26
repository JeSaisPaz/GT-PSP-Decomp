/* GT PSP EBOOT 0x002d6ac8 - leaf helper */
#include "p2r8_b11_00.h"
void *fn_str_getlinearfree_002d6ac8(u32 value)
{
  LocalView_p2r8_b11_00_002d6ac8_tmp *object_ptr;
  void *aux_ptr;
  object_ptr = fn_sgxbmg_78d2_002d5e74(value, gen_str_0048ccb4);
  aux_ptr = 0;
  if (object_ptr != 0)
  {
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b11_00_002d6ac8_tmp, object_ptr->ptr_2c)) - ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_38)));
    object_ptr = (LocalView_p2r8_b11_00_002d6ac8_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b11_00_002d6ac8_tmp, object_ptr->ptr_2c)) - ((u8 *) GT_LOAD_P(LocalView_p2r8_b11_00_002d6ac8_tmp, object_ptr->ptr_40)));
    if (((void *) object_ptr) < aux_ptr)
    {
      aux_ptr = object_ptr;
    }
  }
  return aux_ptr;
}
