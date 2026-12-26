/* GT PSP EBOOT 0x002b4a04 - leaf helper */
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

void r5_up91_002b4a04(GenObj_up91_arg0_9c3320 *object, u32 value2, GenObj_up91_arg2_c76783 *object3)
{
  GenObj_up91_002b4a04_tmp *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_up91_002b4a04_tmp, object->f_0);
  entry->f_234 = object3->f_0;
  entry->f_238 = object3->f_4;
  entry->f_23c = object3->f_8;
  return;
}
