/* GT PSP EBOOT 0x00452a90 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_bbeb83 *r8u_t31_00452a90(GenObj_t31_arg0_bbeb83 *object, u32 value2, void *value3)
{
  GenFrame_00452a90 frame;
  GenObj_t31_00452a90_tmp *entry;
  GenObj_t31_00452a90_ptr *entry2;
  GT_STORE_P(object->f_4 , 0);
  gen_callee_00451fdc(frame.f_20, object, 1);
  if (frame.f_20[0] != '\0')
  {
    entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00452a90_tmp, object->f_0)) + (-0xc)))))) + 0x78)))));
    entry = R8U_P(GT_LOAD_FN(GenVfn_00452a90_1, GT_LOAD_P(GenVt_00452a90_ptr, entry2->f_0)->f_20)(entry2, value2, value3));
    GT_STORE_P(object->f_4 , entry);
    if (R8U_A(value3) != R8U_A(entry))
    {
      entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00452a90_tmp, object->f_0)) + (-0xc))))));
      gen_callee_00450cfc(entry, entry->f_14 | 6);
      return object;
    }
  }
  return object;
}
