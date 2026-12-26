/* GT PSP EBOOT 0x0042d354 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_t30_0042d354(void *value)
{
  GenFrame_0042d354 frame;
  gen_callee_0042d34c(value, frame.f_20);
  return frame.f_20[0];
}
