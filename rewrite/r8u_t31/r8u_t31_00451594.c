/* GT PSP EBOOT 0x00451594 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenVtObj_t31_004d38f8 *r8u_t31_00451594(GenVtObj_t31_004d38f8 *object, GenFp_00451594_object2 object2)
{
  (*object2)(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_0)) + (-0xc))))));
  return object;
}
