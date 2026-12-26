/* GT PSP EBOOT 0x0009fff0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009fff0(GenObj_front_08_arg0_75304f *value)
{
  u32 result;
  void *handle;
  handle = ((void *) value) + 8;
  result = gen_callee_667f34_000a2164(handle);
  value->f_2fc = result;
  gen_callee_976f1c_000a20e8(handle, ((void *) value) + 0x1e8, 0x80);
  GT_STORE_P(value->f_30_ptr1 , handle);
  return;
}
