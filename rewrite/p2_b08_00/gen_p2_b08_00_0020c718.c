/* GT PSP EBOOT 0x0020c718 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020c718(u8 *value, u32 *object2)
{
  FUN_003304e0(gen_arru8_004f21b0);
  if (((void *) (value + 0x68)) != object2)
  {
    FUN_8cdc_00257ad8(value + 0x68, *object2);
  }
  return FUN_0033057c(gen_arru8_004f21b0);
}
