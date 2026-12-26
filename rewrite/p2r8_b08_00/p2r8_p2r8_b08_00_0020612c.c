/* GT PSP EBOOT 0x0020612c - leaf helper */
#include "p2r8_b08_00.h"
void p2r8_p2r8_b08_00_0020612c(void *value, void *value2, void *value3, void *value4)
{
  if ((value + 0xe8) != value2)
  {
    FUN_003eb574(value + 0xe8, value2);
  }
  if ((value + 0xf4) != value3)
  {
    FUN_e187_003eb574(value + 0xf4, value3);
  }
  if ((value + 0x100) == value4)
  {
    return;
  }
  FUN_0040ee58(value + 0x100, value4);
  return;
}
