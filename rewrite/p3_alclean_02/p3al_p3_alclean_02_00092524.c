/* GT PSP EBOOT 0x00092524 - leaf helper */
#include "p3_alclean_02.h"
void *p3al_p3_alclean_02_00092524(u32 value, u32 value2, void *value3)
{
  u32 result;
  s32 offset;
  (void) value;
  (void) value2;
  result = FUN_00094230();
  FUN_f1a2_00332018(value3, 0, result);
  offset = FUN_00094230();
  return (void *) (((u8 *) value3) + offset);
}
