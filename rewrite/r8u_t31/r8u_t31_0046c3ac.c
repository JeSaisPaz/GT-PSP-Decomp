/* GT PSP EBOOT 0x0046c3ac - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0046c3ac(GenObj_t31_arg0_58c5a1 *object, s32 *object2)
{
  GenObj_t31_0046c3ac_tmp *entry;
  u8 *handle;
  u32 state;
  handle = R8U_P(*object2);
  object->f_0 = 0;
  entry = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc)))));
  GT_STORE_P(object->f_4 , object2);
  if (((*((s32 *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object2))))) + 0x70)))) != 0) && ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object2))))) + 0x14)))) == 0))
  {
    gen_callee_0046c238(R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object2))))) + 0x70)))));
    handle = R8U_P(*object2);
  }
  entry = R8U_P(((s32) R8U_A(object2)) + (*((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))))));
  state = entry->f_14;
  if (state == 0)
  {
    object->f_0 = 1;
    return;
  }
  gen_callee_00450cfc(entry, state | 4);
  return;
}
