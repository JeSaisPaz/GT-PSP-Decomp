/* GT PSP EBOOT 0x001fcb6c - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fcb6c(Arg0Object_9c4cb3 *object, u32 value2)
{
  void *aux_ptr;
  void *temp_ptr;
  aux_ptr = FUN_001fcb0c(object);
  while (aux_ptr != 0)
  {
    temp_ptr = FUN_91c7_00164a98(aux_ptr);
    FUN_1eba_00257a28(aux_ptr);
    GT_LOAD_FN(Vcall_001fcb6c_1, GT_LOAD_P(Vtable_001fcb6c_object, object->ptr_0)->ptr_234)(object, value2, aux_ptr);
    FUN_00257970(aux_ptr);
    aux_ptr = temp_ptr;
  }

  return;
}
