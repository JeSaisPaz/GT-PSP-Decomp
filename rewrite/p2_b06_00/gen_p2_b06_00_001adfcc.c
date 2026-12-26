/* GT PSP EBOOT 0x001adfcc - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001adfcc(s32 value, void *value2)
{
  FUN_001ad874(value, value + 0x30, 0, value2);
  FUN_6207_001aba10(value, value + 0x30, value + 0x18);
  return;
}
