/* GT PSP EBOOT 0x002b6200 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002b6200(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_00438140(gen_arru32_004fba20);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_004fba20 , (void *) gen_tbl_004d2008);
    FUN_0031bd74(gen_arru32_004fba20);
    return;
  }
  return;
}
