/* GT PSP EBOOT 0x00265798 - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up21_00265798(GenObj_up21_arg0_8b3fb7 *source_object, void *source)
{
  GT_STORE_P(source_object->f_0_ptr1 , source);
  if (source == 0)
  {
    return;
  }
  callee_00265638(source);
  return;
}
