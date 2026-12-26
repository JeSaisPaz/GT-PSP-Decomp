/* GT PSP EBOOT 0x001667b0 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001667b0(Arg0Object_ced6a4 *value, u32 value2)
{
  if ((value2 & 0xff) != (value->u32_e4 & 1))
  {
    value->u32_e4 = ((value->u32_e4 & 0xfffffffe) | (value2 & 1)) | 4;
    FUN_0016490c(value);
  }
  if ((value->u32_60 & 0x100) == 0)
  {
    FUN_001664e0(value);
    FUN_1fdc_00166254(value, 0);
    return;
  }
  return;
}
