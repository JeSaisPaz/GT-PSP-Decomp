/* GT PSP EBOOT 0x0017367c - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_0017367c(float value_float, Arg1Object_f2531e *value2)
{
  /* a0 (value2) goes to 0x173260 unchanged; $f12 stays live into the vtable call */
  LocalView_b05_ui_01_0017367c_ptr *object_ptr;
  if ((((u8) value2->s8_1b4) == '\0') && ((object_ptr = FUN_00173260(value2), object_ptr->s8_6e != '\0')))
  {
    GT_LOAD_FN(Vcall_0017367c_1, GT_LOAD_P(Vtable_0017367c_ptr, object_ptr->ptr_0)->ptr_16c)(value_float, object_ptr);
    return;
  }
  return;
}
