/* GT PSP EBOOT 0x00164b9c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00164b9c(u32 value, Arg1Object_18982f *object2)
{
  void *aux_ptr;
  LocalView_b05_ui_r2_00_00164b9c_ptr *object_ptr;
  for (object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00164b9c_ptr, object2->ptr_90); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00164b9c_ptr, object_ptr->ptr_54))
  {
    GT_LOAD_FN(Vcall_00164b9c_1, GT_LOAD_P(Vtable_00164b9c_ptr, object_ptr->ptr_0)->ptr_1bc)(object_ptr, value);
  }

  aux_ptr = (void *) GT_LOAD_FN(Vcall_00164b9c_2, GT_LOAD_P(Vtable_00164b9c_object2, object2->ptr_0)->ptr_19c)(object2);
  if (aux_ptr != 0)
  {
    for (aux_ptr = GT_LOAD_P(void, object2->voidptr_f4); aux_ptr != 0; aux_ptr = FUN_00164a38(aux_ptr))
    {
      gen_b05_ui_r2_00_00164b9c(value, aux_ptr);
    }

  }
  return;
}
