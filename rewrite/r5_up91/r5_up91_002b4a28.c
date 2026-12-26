/* GT PSP EBOOT 0x002b4a28 - leaf helper */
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

void r5_up91_002b4a28(GenObj_up91_arg0_6caf4a *object, u32 value2, GenObj_up91_arg2_c76783 *object3)
{
  GenObj_up91_002b4a28_tmp *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_up91_002b4a28_tmp, object->f_0);
  entry->f_210 = object3->f_0;
  entry->f_214 = object3->f_4;
  entry->f_218 = object3->f_8;
  return;
}
