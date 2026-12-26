/* GT PSP EBOOT 0x004525f4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_004525f4(GenObj_t31_arg0_c5d2d3 *object)
{
  GenFrame_004525f4 frame;
  GenObj_t31_004525f4_tmp *entry;
  GenObj_t31_004525f4_ptr *entry2;
  u32 word;
  gen_callee_00451fdc(frame.f_20, object, 1);
  word = 0xffffffff;
  if ((frame.f_20[0] != '\0') && ((entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004525f4_tmp, object->f_0)) + (-0xc)))))) + 0x78))))), entry2 != 0)))
  {
    entry = R8U_P(GT_LOAD_FN(GenVfn_004525f4_1, GT_LOAD_P(GenVt_004525f4_ptr, entry2->f_0)->f_18)(entry2));
    word = 0;
    if (R8U_A(entry) == (-1))
    {
      entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004525f4_tmp, object->f_0)) + (-0xc))))));
      gen_callee_00450cfc(entry, entry->f_14 | 1);
      return 0xffffffff;
    }
  }
  return word;
}
