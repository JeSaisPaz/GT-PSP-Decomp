/* GT PSP EBOOT 0x00453324 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_d7bc4f *r8u_t31_00453324(GenObj_t31_arg0_d7bc4f *object, u8 *object2)
{
  GenFrame_00453324 frame;
  u32 state;
  u8 *handle;
  GenObj_t31_00453324_tmp2 *entry;
  GenObj_t31_00453324_ptr2 *entry2;
  u32 state2;
  object->f_4 = 0;
  gen_callee_00451fdc(frame.f_20, object, 1);
  state = 0;
  if (frame.f_20[0] != '\0')
  {
    entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00453324_tmp2, object->f_0)) + (-0xc)))))) + 0x78)))));
    handle = (void *) GT_LOAD_P(void, entry2->f_8_ptr);
    if (R8U_A(handle) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
    {
      state2 = (u32) (*handle);
      entry2->f_8 = (s32) (R8U_A((void *) handle) + 1);
    }
    else
    {
      state2 = GT_LOAD_FN(GenVfn_00453324_1, GT_LOAD_P(GenVt_00453324_ptr2, entry2->f_0)->f_28)(entry2);
    }
    state = 2;
    if (state2 != 0xffffffff)
    {
      state = 0;
      object->f_4 = 1;
      *object2 = (s8) state2;
    }
  }
  if (object->f_4 == 0)
  {
    state = state | 4;
  }
  else
    if (state == 0)
  {
    return object;
  }
  entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00453324_tmp2, object->f_0)) + (-0xc))))));
  gen_callee_00450cfc(entry, entry->f_14 | state);
  return object;
}
