/* GT PSP EBOOT 0x0026c940 - leaf helper */
#include "r5_up26.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up26_0026c940(GenObj_up26_arg0_f297db *source_object)
{
  GenFrame_0026c940 frame;
  s32 status;
  u32 *data_ptr;
  data_ptr = ((void *) GT_LOAD_P(void, source_object->f_18)) + (-0xc);
  GT_STORE_P(source_object->f_0 , gen_tbl_004c9860);
  if ((data_ptr != gen_arru32_00570fd0) && ((status = callee_311373_0035c804(((void *) GT_LOAD_P(void, source_object->f_18)) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(data_ptr, frame.f_20);
  }
  callee_3403e7_002579ec(((void *) source_object) + 0x14);
  callee_002740b0(source_object);
  return callee_00257c54(source_object, 0x1c, 4);
}
