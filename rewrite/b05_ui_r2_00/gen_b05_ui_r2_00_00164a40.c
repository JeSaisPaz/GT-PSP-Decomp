/* GT PSP EBOOT 0x00164a40 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00164a40(Arg0Object_98fd90 *object)
{
  void *aux_ptr;
  aux_ptr = (void *) GT_LOAD_FN(Vcall_00164a40_1, GT_LOAD_P(Vtable_00164a40_object, object->ptr_0)->ptr_19c)(object);
  if (aux_ptr != 0)
  {
    for (aux_ptr = GT_LOAD_P(void, object->voidptr_f4); aux_ptr != 0; aux_ptr = FUN_00164a38(aux_ptr))
    {
      gen_b05_ui_r2_00_00164a40(aux_ptr);
    }

  }
  return;
}
