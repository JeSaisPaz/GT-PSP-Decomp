/* GT PSP EBOOT 0x00452cb4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_807d0c *r8u_t31_00452cb4(GenObj_t31_arg0_807d0c *object)
{
  GenFrame_00452cb4 frame;
  u8 *handle;
  GenObj_t31_00452cb4_ptr2 *entry;
  GenObj_t31_00452cb4_tmp *entry2;
  u32 state;
  object->f_4 = 0;
  gen_callee_00451fdc(frame.f_20, object, 1);
  if (frame.f_20[0] == '\0')
  {
    return object;
  }
  entry = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00452cb4_tmp, object->f_0)) + (-0xc)))))) + 0x78)))));
  handle = (void *) GT_LOAD_P(void, entry->f_8_ptr);
  if (R8U_A(handle) < R8U_A((void *) GT_LOAD_P(void, entry->f_c)))
  {
    state = (u32) (*handle);
    entry->f_8 = (s32) (R8U_A((void *) handle) + 1);
  }
  else
  {
    state = GT_LOAD_FN(GenVfn_00452cb4_1, GT_LOAD_P(GenVt_00452cb4_ptr2, entry->f_0)->f_28)(entry);
  }
  if (state == 0xffffffff)
  {
    entry2 = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00452cb4_tmp, object->f_0)) + (-0xc))))));
    gen_callee_00450cfc(entry2, entry2->f_14 | 2);
    return object;
  }
  object->f_4 = 1;
  return object;
}
