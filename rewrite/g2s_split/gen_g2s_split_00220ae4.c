/* GT PSP EBOOT 0x00220ae4 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_00220ae4(Arg0Object_beea5e *value, void *value2)
{
  if (value->u8_1d == '\0')
  {
    return;
  }
  fn_str_center_rpm_00220584(value2, value->u32_14);
  return;
}
