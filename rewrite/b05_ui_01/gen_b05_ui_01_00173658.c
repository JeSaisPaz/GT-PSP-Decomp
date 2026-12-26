/* GT PSP EBOOT 0x00173658 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00173658(Arg0Object_5dd2c1 *value, u32 value2)
{
  if (GT_LOAD_FN(Vcall_00173658_1, value->ptr_1ac) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_00173658_1, value->ptr_1ac)(value2, value2);
  return;
}
