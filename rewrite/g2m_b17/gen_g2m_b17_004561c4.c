/* GT PSP EBOOT 0x004561c4 - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_004561c4(Arg0Object_84926b *object)
{
  void *aux_ptr;
  LocalView_g2m_b17_004561c4_ptr *object_ptr;
  void *temp_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d77f0);
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  aux_ptr = (void *) FUN_00358274();
  if (temp_ptr == aux_ptr)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_004561c4_ptr, object->ptr_8);
  }
  else
    if (object->u32_10 == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_004561c4_ptr, object->ptr_8);
  }
  else
  {
    thunk_FUN_00360654(object->u32_10);
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_004561c4_ptr, object->ptr_8);
  }
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_004561c4_1, GT_LOAD_P(Vtable_004561c4_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
  }
  FUN_0035dbc8(((void *) object) + 0xc);
  FUN_00358280(object);
  FUN_00360654(object);
  return;
}
