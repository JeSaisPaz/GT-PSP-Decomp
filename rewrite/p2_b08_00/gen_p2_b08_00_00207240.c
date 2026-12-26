/* GT PSP EBOOT 0x00207240 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00207240(void *object1, void *object2)
{
  u8 result;
  result = FUN_002071a4(object1, object2);
  return (u8) (result ^ 1);
}
