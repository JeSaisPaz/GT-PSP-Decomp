/* GT PSP EBOOT 0x0042b2e4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_0042b2e4(GenObj_t31_arg0_257d42 *object, void *value2, void *value3)
{
  void *handle;
  void *handle2;
  void *handle3;
  s32 offset;
  offset = object->f_0;
  handle2 = GT_LOAD_P(void, object->f_4);
  handle = R8U_P(R8U_A((void *) value2) - offset);
  if ((R8U_A(handle2) == R8U_A(GT_LOAD_P(void, object->f_8))) || (R8U_A(handle2) != R8U_A(value2)))
  {
    gen_callee_0038603c(object, value2, value3);
    offset = object->f_0;
  }
  else
  {
    handle3 = 0;
    if (handle2 != 0)
    {
      gen_callee2_00272abc(handle2, value3);
      handle3 = GT_LOAD_P(void, object->f_4);
      offset = object->f_0;
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle3) + 4));
  }
  return offset + ((R8U_A(handle) >> 2) * 4);
}
