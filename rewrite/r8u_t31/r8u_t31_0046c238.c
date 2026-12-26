/* GT PSP EBOOT 0x0046c238 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_8f0125 *r8u_t31_0046c238(GenObj_t31_arg0_8f0125 *object)
{
  GenObj_t31_0046c238_tmp *entry;
  GenObj_t31_0046c238_ptr *entry2;
  entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046c238_tmp, object->f_0)) + (-0xc)))))) + 0x78)))));
  if ((entry2 == 0) || ((entry = R8U_P(GT_LOAD_FN(GenVfn_0046c238_1, GT_LOAD_P(GenVt_0046c238_ptr, entry2->f_0)->f_18)(entry2)), R8U_A(entry) != (-1))))
  {
    return object;
  }
  entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046c238_tmp, object->f_0)) + (-0xc))))));
  gen_callee_00450cfc(entry, entry->f_14 | 1);
  return object;
}
