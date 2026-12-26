/* GT PSP EBOOT 0x00071038 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00071038(GenObj_front_06_arg0_8b3fb7 *object, u32 value2)
{
  void *handle;
  handle = gen_callee_0c0786_0035e344(0x858);
  gen_callee_3e47c2_000725d4(handle, value2);
  GT_STORE_P(object->f_0_ptr1 , handle);
  return;
}
