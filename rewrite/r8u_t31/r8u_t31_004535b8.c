/* GT PSP EBOOT 0x004535b8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_472265 *r8u_t31_004535b8(GenObj_t31_arg0_472265 *object, void *value2)
{
  GenFrame_004535b8 frame;
  GenObj_t31_004535b8_tmp *entry;
  gen_callee_00451fdc(frame.f_20, object, 0);
  if (frame.f_20[0] == '\0')
  {
    if (value2 != 0)
    {
      return object;
    }
  }
  else
  {
    if (value2 == 0)
    {
      entry = GT_LOAD_P(GenObj_t31_004535b8_tmp, object->f_0);
      goto label_1;
    }
    entry = gen_callee_0035c65c(*((u32 *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004535b8_tmp, object->f_0)) + (-0xc)))))) + 0x78))), value2);
    if (entry != 0)
    {
      return object;
    }
  }
  entry = GT_LOAD_P(GenObj_t31_004535b8_tmp, object->f_0);
  label_1:
  entry = R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12))))) + ((s32) R8U_A(object)));

  gen_callee_00450cfc(entry, entry->f_14 | 4);
  return object;
}
