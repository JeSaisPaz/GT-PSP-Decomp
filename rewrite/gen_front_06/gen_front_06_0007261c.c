/* GT PSP EBOOT 0x0007261c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007261c(GenObj_front_06_arg0_5f8e73 *object, u32 value2)
{
  object->f_0 = value2;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_d26f19_002cc7b8(((void *) object) + 0x10);
  gen_callee_21aa56_002cc4ac(((void *) object) + 0x3e0);
  gen_callee_ba9f75_00077e64(((void *) object) + 0x814);
  gen_callee_0d2e1e_000723e8(((void *) object) + 0x82c);
  return;
}
