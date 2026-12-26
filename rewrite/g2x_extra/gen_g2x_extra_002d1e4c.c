/* GT PSP EBOOT 0x002d1e4c - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002d1e4c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_0043a08c(gen_arru32_0053c598);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_0053c598 , (void *) gen_tbl_004d2ed8);
    FUN_0031b878(gen_arru32_0053c598);
    return;
  }
  return;
}
