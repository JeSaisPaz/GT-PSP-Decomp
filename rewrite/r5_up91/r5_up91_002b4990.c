/* GT PSP EBOOT 0x002b4990 - leaf helper */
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

float r5_up91_002b4990(GenObj_up91_arg0_135436 *object, u32 value2, u32 *object3)
{
  GenObj_up91_002b4990_tmp *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_up91_002b4990_tmp, object->f_0);
  if (object3 != 0)
  {
    *object3 = (u32) entry->f_248;
  }
  return entry->f_240;
}
