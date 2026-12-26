/* GT PSP EBOOT 0x00431c80 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00431c80(void *value, u32 *object2)
{
  GenFrame_00431c80 frame;
  GenObj_t31_00431c80_ptr *entry;
  u32 *handle;
  if ((((s32) ((u32) ((((s32) R8U_A(object2)) - ((s32) R8U_A((void *) value))) >> 2) * 0xaaaaaaabu))) < 0x11)
  {
    gen_callee_00431a60(value, object2);
  }
  else
  {
    entry = (GenObj_t31_00431c80_ptr *) R8U_P(R8U_P(R8U_A((void *) value) + 0xc0));
    gen_callee2_00431a60(value, entry);
    if (R8U_A(entry) != R8U_A(object2))
    {
      frame.f_30 = entry->f_0;
      while (1)
      {
        gen_callee3_002aa214(frame.f_2c, R8U_P(R8U_A((void *) entry) + 4));
        frame.f_28 = entry->f_8;
        handle = R8U_P(R8U_A((void *) entry) + 0xc);
        gen_callee_00431920(entry, &frame.f_30, entry);
        gen_callee_002579ec(frame.f_2c);
        if (R8U_A(handle) == R8U_A(object2))
          break;
        frame.f_30 = *handle;
        entry = (void *) handle;
      }

    }
  }
  return;
}
