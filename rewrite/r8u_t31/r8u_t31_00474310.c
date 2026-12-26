/* GT PSP EBOOT 0x00474310 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00474310(GenObj_t31_arg0_b21832 *object)
{
  GenObj_t31_00474310_tmp *entry;
  entry = gen_callee_00474130(R8U_P(R8U_A((void *) object) + 8));
  if (entry == 0)
  {
    entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00474310_tmp, object->f_0)) + (-0xc))))));
    gen_callee_00450cfc(entry, entry->f_14 | 4);
    return;
  }
  return;
}
