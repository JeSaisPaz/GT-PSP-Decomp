/* GT PSP EBOOT 0x002b43cc - leaf helper */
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

void r5_up91_002b43cc(GenObj_up91_arg0_169ffa *value)
{
  s8 state;
  s8 *handle;
  handle = GT_LOAD_P(void, value->f_4_ptr1);
  if ((handle != 0) && ((state = *handle, state != '\0')))
  {
    while ((state != ';') && ((state != ' ') && (state != '\t')))
    {
      if (state == '\n')
      {
        return;
      }
      handle = (s8 *) (((u8 *) handle) + 1);
      if (state == '\r')
      {
        return;
      }
      GT_STORE_P(value->f_4 , handle);
      state = *handle;
      if (state == '\0')
      {
        return;
      }
    }

  }
  return;
}
