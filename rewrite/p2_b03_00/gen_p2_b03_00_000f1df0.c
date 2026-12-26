/* GT PSP EBOOT 0x000f1df0 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f1df0(float value_float, Arg1Object_2111a3 *value2)
{
  LocalView_p2_b03_00_000f1df0_tmp *object_ptr;
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, value2->voidptr_4);
  FUN_000f25e4(0.0f, 0.0f, gen_arru8_004e5e9c);
  while (object_ptr = aux_ptr, object_ptr != 0)
  {
    FUN_000f33ec(value_float, object_ptr, gen_arru8_004e5e9c);
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_108);
    if ((object_ptr->u32_100 & 0x100) == 0)
    {
      FUN_b23f_000f1c54(value2, &value2->voidptr_4, object_ptr);
      FUN_b23f_000f1bb8(value2, ((void *) value2) + 8, object_ptr);
    }
  }

  return;
}
