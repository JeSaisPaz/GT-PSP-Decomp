/* GT PSP EBOOT 0x00173790 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00173790(float value, Arg1Object_f2531e *value2)
{
  LocalView_b05_ui_01_00173790_tmp *object_ptr;
  if ((((u8) value2->s8_1b4) == '\0') && ((object_ptr = FUN_00173260(value2), object_ptr->s8_6e != '\0')))
  {
    FUN_001a6708(value, object_ptr);
    return;
  }
  return;
}
