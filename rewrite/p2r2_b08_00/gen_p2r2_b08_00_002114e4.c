/* GT PSP EBOOT 0x002114e4 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002114e4(void *value, void *value2, void *value3)
{
  u8 *value3_bytes = (u8 *) value3;
  u8 *value2_bytes = (u8 *) value2;
  FUN_002113c4(value, value2, (void *) (value2_bytes + 4), (void *) (value2_bytes + 8), (void *) (value2_bytes + 0xc));
  FUN_002113c4(value, value3, (void *) (value3_bytes + 4), (void *) (value3_bytes + 8), (void *) (value3_bytes + 0xc));
  return;
}
