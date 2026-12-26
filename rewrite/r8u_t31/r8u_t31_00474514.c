/* GT PSP EBOOT 0x00474514 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00474514(GenObj_t31_arg0_1f9768 *object, u32 value2, u32 value3)
{
  GenObj_t31_00474514_tmp *entry;
  entry = gen_callee_0047435c(R8U_P(R8U_A((void *) object) + 0xc), value2, value3);
  if (entry == 0)
  {
    entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00474514_tmp, object->f_0)) + (-0xc))))));
    gen_callee_00450cfc(entry, entry->f_14 | 4);
    return;
  }
  gen_callee2_00450cfc(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00474514_tmp, object->f_0)) + (-0xc))))), 0);
  return;
}
