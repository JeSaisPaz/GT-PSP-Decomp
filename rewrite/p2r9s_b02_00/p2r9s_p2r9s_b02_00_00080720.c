/* GT PSP EBOOT 0x00080720 - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_00080720(Arg0Object_6a4ac0 *value)
{
  value->u32_c = 0x89;
  value->u32_10 = (value->u32_10 & 0xfffffff9) | 9;
  value->u16_12 = 0;
  return;
}
