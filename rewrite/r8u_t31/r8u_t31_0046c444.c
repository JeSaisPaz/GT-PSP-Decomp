/* GT PSP EBOOT 0x0046c444 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_5f4a0e *r8u_t31_0046c444(GenObj_t31_arg0_5f4a0e *object, s32 *object2)
{
  GenFrame_0046c444 frame;
  u8 *handle;
  GenObj_t31_0046c444_ptr *entry;
  s32 offset;
  handle = R8U_P(*object2);
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_1c = 0;
  offset = *((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))));
  object->f_4 = 0xffffffff;
  object->f_0 = 0xffffffff;
  if (((*((u32 *) R8U_P(R8U_P((((s32) R8U_A(object2)) + offset) + 0x14)))) & 5) == 0)
  {
    entry = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object2)) + offset) + 0x78)))));
    GT_LOAD_FN(GenVfn_0046c444_1, GT_LOAD_P(GenVt_0046c444_ptr, entry->f_0)->f_10)(&frame.f_30, entry, 0, 0, 1, 0x10);
    object->f_0 = frame.f_30;
    object->f_4 = frame.f_2c;
    object->f_8 = frame.f_28;
    object->f_c = frame.f_24;
    object->f_10 = frame.f_20;
    object->f_14 = frame.f_1c;
    object->f_18 = frame.f_18;
    object->f_1c = frame.f_14;
    return object;
  }
  return object;
}
