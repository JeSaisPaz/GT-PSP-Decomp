/* GT PSP EBOOT 0x003fa808 - leaf helper */
#include "gen_bulk2_3d_l.h"

void *gen_3d_l_003fa808(GenObj_3d_l_arg0_4d9e03 *value, s32 value2, GenObj_3d_l_arg2_9d3597 *value3, u32 *object4)
{
  void *handle;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, (*object4) < value3->f_10)))))
  {
    result = 1;
  }
  handle = gen_callee_00257c20(0x18, 4);
  if ((((void *) handle) + 0x10) != 0)
  {
    gen_callee_0026572c(((void *) handle) + 0x10, object4);
    gen_callee_00259424(((void *) handle) + 0x14, ((void *) object4) + 4);
  }
  gen_callee_0035b2b8(result, handle, value3, ((void *) value) + 4);
  GT_STORE_P(value->f_14 , ((void *) GT_LOAD_P(void, value->f_14)) + 1);
  return handle;
}
