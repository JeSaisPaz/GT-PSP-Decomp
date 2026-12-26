/* GT PSP EBOOT 0x0046bee4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_9975fc *r8u_t31_0046bee4(GenObj_t31_arg0_9975fc *object, u8 value2)
{
  u8 result;
  GenObj_t31_0046bee4_tmp *entry;
  entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046bee4_tmp, object->f_0)) + (-0xc))))));
  if (entry->f_75 == '\0')
  {
    result = gen_callee2_0045077c(entry, 0x20);
    entry->f_75_u8 = 1;
    entry->f_74 = result;
  }
  entry->f_74 = value2;
  return object;
}
