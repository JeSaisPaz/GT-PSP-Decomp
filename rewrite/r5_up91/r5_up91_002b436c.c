/* GT PSP EBOOT 0x002b436c - leaf helper */
#include "r5_up91.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void r5_up91_002b436c(GenObj_up91_arg0_169ffa *value)
{
  s8 state;
  s8 *handle;
  handle = GT_LOAD_P(void, value->f_4_ptr1);
  if (handle == 0)
  {
    return;
  }
  state = *handle;
  while ((state != '\0') && ((((handle = (s8 *) (((u8 *) handle) + 1), (state == ' ') || (state == '\t'))) || (state == '\n')) || (state == '\r')))
  {
    GT_STORE_P(value->f_4 , handle);
    state = *handle;
  }

  return;
}
