/* GT PSP EBOOT 0x00166254 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00166254(Arg0Object_8470f4 *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  void *aux_ptr;
  if (((object->s32_e0 & 0x1000U) == 0) || ((aux_ptr = FUN_91c7_00162174(object), aux_ptr != 0)))
  {
    FUN_00166178(object, 0);
  }
  else
  {
    FUN_0016609c(object, 0);
  }
  if ((value2 != '\0') && ((aux_ptr = (void *) GT_LOAD_FN(Vcall_00166254_1, GT_LOAD_P(Vtable_00166254_object, object->ptr_0)->ptr_19c)(object), aux_ptr != 0)))
  {
    for (aux_ptr = GT_LOAD_P(void, object->voidptr_f4); aux_ptr != 0; aux_ptr = FUN_00164a38(aux_ptr))
    {
      gen_b05_ui_r2_00_00166254(aux_ptr, 1);
    }

  }
  return;
}
