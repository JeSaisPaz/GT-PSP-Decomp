/* GT PSP EBOOT 0x0028e23c - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_0028e23c(void *value, Arg1Object_af2e7a *object2, Arg2Object_40bc4b *object3)
{
  void *aux_ptr;
  Arg2Object_40bc4b *object_ptr;
  void *temp_ptr;
  if (GT_LOAD_P(Arg2Object_40bc4b, object2->ptr_0)->s32_8 < 0x1a)
  {
    aux_ptr = GT_LOAD_P(void, object3->voidptr_0);
    object_ptr = ((GT_LOAD_P(Arg2Object_40bc4b, object2->ptr_0)->s32_8 * 4) + value) + 0x3c;
    temp_ptr = 0;
    if (aux_ptr != 0)
    {
      FUN_1eba_00257a08(aux_ptr);
      temp_ptr = aux_ptr;
    }
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
    if (aux_ptr != 0)
    {
      FUN_4202_00257930(aux_ptr);
    }
    GT_STORE_P(object_ptr->ptr_0 , temp_ptr);
  }
  FUN_0027a7e8(value, object2, object3);
  return;
}
