/* GT PSP EBOOT 0x00161ddc - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00161ddc(Arg0Object_d4ae63 *value, u32 value2)
{
  value->u32_e0 = ((value->u32_e0 & 0xfffffff0) | (value2 & 0xf)) | (value->u32_e0 & 0xe);
  return;
}
