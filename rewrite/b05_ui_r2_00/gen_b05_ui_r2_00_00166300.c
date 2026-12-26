/* GT PSP EBOOT 0x00166300 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00166300(Arg0Object_9a641b *object)
{
  void *aux_ptr;
  aux_ptr = (void *) GT_LOAD_FN(Vcall_00166300_1, GT_LOAD_P(Vtable_00166300_object, object->ptr_0)->ptr_19c)(object);
  if (aux_ptr != 0)
  {
    for (aux_ptr = GT_LOAD_P(void, object->voidptr_f4); aux_ptr != 0; aux_ptr = FUN_00164a38(aux_ptr))
    {
      FUN_00166254(aux_ptr, 0);
    }

  }
  return;
}
