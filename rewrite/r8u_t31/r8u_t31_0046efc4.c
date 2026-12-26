/* GT PSP EBOOT 0x0046efc4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_0046efc4(GenObj_t31_arg0_0c6308 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  s32 state;
  u32 word;
  state = GT_LOAD_FN(GenVfn_0046efc4_1, GT_LOAD_P(GenVt_0046efc4_object, object->f_0)->f_24)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), value6, fvalue7, fvalue8);
  word = 0xffffffff;
  if (state != (-1))
  {
    word = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_0046efc4_1, object->f_8)->f_0;
    GT_STORE_P(object->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046efc4_1, object->f_8)) + 1)));
  }
  return word;
}
