/* GT PSP EBOOT 0x002679ec - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up23_002679ec(GenObj_up23_arg0_9eba0d *source_object, void *source)
{
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, source_object->f_0);
  if (data_ptr == 0)
  {
    callee_00257b7c(gen_arru8_004ac5d8);
  }
  callee_0027dc60(data_ptr, source);
  return;
}
