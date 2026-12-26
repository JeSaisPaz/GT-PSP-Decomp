/* GT PSP EBOOT 0x0046e40c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_374db9 *r8u_t31_0046e40c(GenObj_t31_arg0_374db9 *object, u32 value2, void *value3)
{
  GenFrame_0046e40c frame;
  GenObj_t31_0046e40c_tmp *entry;
  GenObj_t31_0046e40c_ptr *entry2;
  gen_callee_0046c314(frame.f_20, object);
  if ((frame.f_20[0] != '\0') && ((entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046e40c_tmp, object->f_0)) + (-0xc)))))) + 0x78))))), entry = R8U_P(GT_LOAD_FN(GenVfn_0046e40c_1, GT_LOAD_P(GenVt_0046e40c_ptr, entry2->f_0)->f_30)(entry2, value2, value3)), R8U_A(value3) != R8U_A(entry))))
  {
    entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046e40c_tmp, object->f_0)) + (-0xc))))));
    gen_callee_00450cfc(entry, entry->f_14 | 1);
  }
  if ((((((*((u32 *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046e40c_tmp, frame.f_1c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046e40c_tmp, frame.f_1c)->f_0) + (-0xc)))))) + 0xc)))) & 0x2000) != 0) && ((entry = gen_callee_0035e318(), entry == 0))) && ((entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046e40c_tmp, frame.f_1c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046e40c_tmp, frame.f_1c)->f_0) + (-0xc)))))) + 0x78))))), entry2 != 0))) && ((entry = R8U_P(GT_LOAD_FN(GenVfn_0046e40c_2, GT_LOAD_P(GenVt_0046e40c_ptr, entry2->f_0)->f_18)(entry2)), R8U_A(entry) == (-1))))
  {
    entry = R8U_P(((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046e40c_tmp, frame.f_1c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046e40c_tmp, frame.f_1c)->f_0) + (-0xc))))));
    gen_callee_00450cfc(entry, entry->f_14 | 1);
  }
  return object;
}
