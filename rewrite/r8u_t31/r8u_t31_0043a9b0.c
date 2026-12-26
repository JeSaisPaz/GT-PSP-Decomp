/* GT PSP EBOOT 0x0043a9b0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043a9b0(void *value, u32 *object2)
{
  GenFrame_0043a9b0 frame;
  GenObj_t31_0043a9b0_ptr *entry;
  if (((((s32) R8U_A(object2)) - ((s32) R8U_A((void *) value))) >> 3) < 0x11)
  {
    gen_callee_0043a8dc(value, object2);
    return;
  }
  entry = (GenObj_t31_0043a9b0_ptr *) R8U_P(R8U_P(R8U_A((void *) value) + 0x80));
  gen_callee2_0043a8dc(value, entry);
  for (; R8U_A(object2) != R8U_A(entry); entry = R8U_P(R8U_A((void *) entry) + 8))
  {
    frame.f_1c = entry->f_4;
    frame.f_20 = entry->f_0;
    gen_callee_0043a7e0(entry, &frame.f_20);
  }

  return;
}
