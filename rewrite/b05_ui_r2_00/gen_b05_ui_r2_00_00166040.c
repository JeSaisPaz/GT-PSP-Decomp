/* GT PSP EBOOT 0x00166040 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00166040(Arg0Object_92bbd5 *object)
{
  void *aux_ptr;
  aux_ptr = (void *) GT_LOAD_FN(Vcall_00166040_1, GT_LOAD_P(Vtable_00166040_object, object->ptr_0)->ptr_19c)(object);
  if (aux_ptr != 0)
  {
    for (aux_ptr = GT_LOAD_P(void, object->voidptr_f4); aux_ptr != 0; aux_ptr = FUN_00164a38(aux_ptr))
    {
      FUN_00165f64(aux_ptr, 0);
    }

  }
  return;
}
