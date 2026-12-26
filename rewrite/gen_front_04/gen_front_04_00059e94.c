/* GT PSP EBOOT 0x00059e94 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_04_00059e94(GenObj_front_04_arg0_511a78 *value, u32 value2, u32 value3)
{
  void *handle;
  (void) value2;
  handle = gen_callee_0c0786_0035e344(0x60);
  gen_callee_ac0454_00090848(handle, value->f_5f4, value3);
  return handle;
}
