/* GT PSP EBOOT 0x00450de4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_00450de4(GenObj_t31_arg0_ee76c5 *value, u8 value2, s8 value3)
{
  s32 state;
  GenObj_t31_00450de4_ptr *entry;
  s32 state2;
  entry = GT_LOAD_P(GenObj_t31_00450de4_ptr, value->f_7c);
  if (entry == 0)
  {
    gen_callee_003569fc();
  }
  state = (s32) (*((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + value2) + 0x11d))));
  if (state != 0)
  {
    return state;
  }
  state2 = GT_LOAD_FN(GenVfn_00450de4_1, GT_LOAD_P(GenVt_00450de4_ptr, entry->f_0)->f_20)(entry, (s32) ((s8) value2), (s32) value3);
  if (value3 != state2)
  {
    *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + value2) + 0x11d))) = (s8) state2;
  }
  return (s32) ((s8) state2);
}
