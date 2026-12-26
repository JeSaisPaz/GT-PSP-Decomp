/* GT PSP EBOOT 0x002f4490 - leaf helper */
#include "p2r5_b11_01.h"
void p2r5_p2r5_b11_01_002f4490(void)
{
  if (GT_LOAD_P(void, gen_ptr_005431b8) == 0)
  {
    return;
  }
  FUN_002f4434(*((u32 *) GT_LOAD_P(void, gen_ptr_005431b8)));
  return;
}
