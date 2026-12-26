/* GT PSP EBOOT 0x004532c8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_004532c8(GenVtObj_t31_004d38f8 *object, void *value2, u32 value3)
{
  u32 result;
  result = gen_callee_0045077c(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_0)) + (-0xc))))), 10);
  return gen_callee_00453080(object, value2, value3, result);
}
