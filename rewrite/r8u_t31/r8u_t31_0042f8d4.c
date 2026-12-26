/* GT PSP EBOOT 0x0042f8d4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_0042f8d4(s32 value, GenObj_t31_arg1_ca5ef5 *object2)
{
  GenFrame_0042f8d4 frame;
  GenObj_t31_0042f8d4_tmp *entry;
  s32 state;
  s32 state2;
  u32 *handle;
  u32 offset;
  u32 offset2;
  entry = gen_callee_0042dd6c(gt_ptr_from_u32(value), object2);
  if ((value + 4) != R8U_A(entry))
  {
    offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object2->f_0)) + (-0xc))));
    frame.f_3c = offset;
    offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
    frame.f_38 = offset2;
    handle = &frame.f_38;
    if (offset <= offset2)
    {
      handle = &frame.f_3c;
    }
    state = gen_callee5_00332170(GT_LOAD_P(u8, object2->f_0), GT_LOAD_P(u8, entry->f_10), *handle);
    state2 = offset - offset2;
    if (state != 0)
    {
      state2 = state;
    }
    if ((-1) < state2)
      goto label_1;
  }
  gen_callee_00384f44(frame.f_34, object2);
  GT_STORE_P(frame.f_34[1] , 0);
  entry = gen_callee_0042f5fc(value, entry, frame.f_34);
  if ((R8U_A((void *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0042f8d4_tmp, frame.f_34[0])) + (-0xc)))) != R8U_A(gen_arru8_00570fd0)) && ((state2 = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0042f8d4_tmp, frame.f_34[0])) + (-4)), 0xffffffff), state2 < 1)))
  {
    gen_callee_0038142c((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0042f8d4_tmp, frame.f_34[0])) + (-0xc))), frame.f_40);
  }
  label_1:
  return R8U_A((void *) entry) + 0x14;

}
