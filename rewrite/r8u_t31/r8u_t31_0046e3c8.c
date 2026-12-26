/* GT PSP EBOOT 0x0046e3c8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_0046e3c8(GenVtObj_t31_004d38f8 *object)
{
  void *handle;
  void *handle2;
  handle = gen_callee3_0045077c(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_0)) + (-0xc))))), 10);
  handle2 = gen_callee_0046e194(object, handle);
  return gen_callee_0046c30c(handle2);
}
