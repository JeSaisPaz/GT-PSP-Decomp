/* GT PSP EBOOT 0x0046e194 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_116625 *r8u_t31_0046e194(GenObj_t31_arg0_116625 *object, u8 value2)
{
  GenFrame_0046e194 frame;
  GenObj_t31_0046e194_ptr *entry;
  GenObj_t31_0046e194_tmp *entry2;
  u32 state;
  gen_callee_0046c314(frame.f_20, object);
  if (frame.f_20[0] != '\0')
  {
    entry = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046e194_tmp, object->f_0)) + (-0xc)))))) + 0x78)))));
    if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046e194_1, entry->f_14)) < R8U_A((void *) GT_LOAD_P(void, entry->f_18)))
    {
      GT_LOAD_P(GenObj_t31_GenObjNest_0046e194_1, entry->f_14)->f_0 = value2;
      state = (u32) value2;
      GT_STORE_P(entry->f_14 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046e194_1, entry->f_14)) + 1));
    }
    else
    {
      state = GT_LOAD_FN(GenVfn_0046e194_1, GT_LOAD_P(GenVt_0046e194_ptr, entry->f_0)->f_34)(entry, value2);
    }
    if (state == 0xffffffff)
    {
      entry2 = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046e194_tmp, object->f_0)) + (-0xc))))));
      gen_callee_00450cfc(entry2, entry2->f_14 | 1);
    }
  }
  if ((((((*((u32 *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046e194_tmp, frame.f_1c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046e194_tmp, frame.f_1c)->f_0) + (-0xc)))))) + 0xc)))) & 0x2000) != 0) && ((entry2 = gen_callee_0035e318(), entry2 == 0))) && ((entry = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046e194_tmp, frame.f_1c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046e194_tmp, frame.f_1c)->f_0) + (-0xc)))))) + 0x78))))), entry != 0))) && ((entry2 = R8U_P(GT_LOAD_FN(GenVfn_0046e194_2, GT_LOAD_P(GenVt_0046e194_ptr, entry->f_0)->f_18)(entry)), R8U_A(entry2) == (-1))))
  {
    entry2 = R8U_P(((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046e194_tmp, frame.f_1c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046e194_tmp, frame.f_1c)->f_0) + (-0xc))))));
    gen_callee_00450cfc(entry2, entry2->f_14 | 1);
  }
  return object;
}
