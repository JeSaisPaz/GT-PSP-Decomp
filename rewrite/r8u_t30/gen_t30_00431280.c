/* GT PSP EBOOT 0x00431280 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_00431280(GenObj_t30_arg0_5c4f79 *value, s32 value2, GenObj_t30_arg2_9d3597 *value3, u32 *object4)
{
  void *handle;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, (*object4) < value3->f_10)))))
  {
    result = 1;
  }
  handle = gen_callee2_00257c20(0x18, 4);
  if ((((void *) handle) + 0x10) != 0)
  {
    gen_callee2_0026572c(((void *) handle) + 0x10, object4);
    gen_callee_002aa214(((void *) handle) + 0x14, ((void *) object4) + 4);
  }
  gen_callee2_0035b2b8(result, handle, value3, ((void *) value) + 4);
  value->f_14 = value->f_14 + 1;
  return handle;
}
