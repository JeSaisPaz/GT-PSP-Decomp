/* GT PSP EBOOT 0x00267418 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r5_up23_00267418(GenObj_up23_arg0_ff9f71 *source_object)
{
  GenFrame_00267418 frame;
  s32 status;
  u32 *data_ptr;
  GT_STORE_P(source_object->f_0 , gen_tbl_004ce338);
  callee_00266fbc(source_object);
  data_ptr = ((void *) GT_LOAD_P(void, source_object->f_1c)) + (-0xc);
  if ((data_ptr != gen_arru32_00570fd0) && ((status = callee_311373_0035c804(((void *) GT_LOAD_P(void, source_object->f_1c)) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(data_ptr, frame.f_20);
  }
  callee_0026e308(source_object);
  return callee_00257c54(source_object, 0x24, 4);
}
