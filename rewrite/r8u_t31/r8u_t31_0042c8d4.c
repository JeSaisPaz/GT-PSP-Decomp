/* GT PSP EBOOT 0x0042c8d4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 *r8u_t31_0042c8d4(u8 *object, u8 *object2)
{
  u8 word;
  GenObj_t31_0042c8d4_ptr *entry;
  void *handle;
  s32 *handle2;
  handle = R8U_P(((s32) R8U_A(object2)) - ((s32) R8U_A(object)));
  handle2 = gen_arrs32_00570fdc;
  if (R8U_A(object) != R8U_A(object2))
  {
    entry = gen_callee_0038143c(handle, 0);
    handle2 = (void *) (&entry->f_c);
    if (R8U_A(handle) == 1)
    {
      entry->f_c = *object;
    }
    else
    {
      gen_callee_00375a88(handle2, object, handle);
    }
    word = gen_u8_004b3430;
    GT_STORE_P(entry->f_0 , handle);
    entry->f_8 = 0;
    *((u8 *) R8U_P(R8U_P(R8U_A((void *) handle) + ((s32) R8U_A(handle2))))) = word;
  }
  return handle2;
}
