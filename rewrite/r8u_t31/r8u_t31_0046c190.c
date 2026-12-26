/* GT PSP EBOOT 0x0046c190 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0046c190(GenObj_t31_arg0_7bba08 *value)
{
  GenObj_t31_0046c190_tmp *entry;
  GenObj_t31_0046c190_ptr *entry2;
  if ((((((*((u32 *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046c190_tmp, value->f_4))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_0046c190_tmp, value->f_4)->f_0 + (-0xc)))))) + 0xc)))) & 0x2000) == 0) || ((entry = gen_callee_0035e318(), entry != 0))) || ((entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046c190_tmp, value->f_4))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_0046c190_tmp, value->f_4)->f_0 + (-0xc)))))) + 0x78))))), entry2 == 0))) || ((entry = R8U_P(GT_LOAD_FN(GenVfn_0046c190_1, GT_LOAD_P(GenVt_0046c190_ptr, entry2->f_0)->f_18)(entry2)), R8U_A(entry) != (-1))))
  {
    return;
  }
  entry = R8U_P(((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046c190_tmp, value->f_4))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_0046c190_tmp, value->f_4)->f_0 + (-0xc))))));
  gen_callee_00450cfc(entry, entry->f_14 | 1);
  return;
}
