/* GT PSP EBOOT 0x00164ccc - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00164ccc(Arg0Object_305a52 *object, void *value2)
{
  s32 state;
  state = FUN_00164c38(object);
  if (state != 0)
  {
    state = FUN_001a51cc(value2);
    if (state == 1)
    {
      if (((object->s32_e0 & 0x8000U) != 0) || ((object->s32_e4 & 0x40U) != 0))
        goto label_1;
    }
    else
      if (state == 2)
    {
      label_1:
      FUN_001a90e0(value2, object);

      GT_LOAD_FN(Vcall_00164ccc_1, GT_LOAD_P(Vtable_00164ccc_object, object->ptr_0)->ptr_228)(object, value2);
      FUN_001a4d6c(value2, object);
      return;
    }
  }
  return;
}
