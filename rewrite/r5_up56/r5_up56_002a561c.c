/* GT PSP EBOOT 0x002a561c - leaf helper */
#include "r5_up56.h"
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

void r5_up56_002a561c(GenObj_up56_arg0_04f11a *source_object)
{
  GenFrame_002a561c frame;
  s32 byte_position;
  GT_STORE_P(source_object->f_0 , gen_tbl_004d1358);
  gen_callee_cabceb_fixe3d886_0042bbf8(GT_LOAD_P(void, source_object->f_38_ptr), GT_LOAD_P(void, source_object->f_3c), frame.f_20);
  byte_position = source_object->f_38;
  if (byte_position != 0)
  {
    callee_00257c54(gt_ptr_from_u32((u32)byte_position), ((source_object->f_40 - byte_position) >> 2) << 2, 4);
  }
  callee_0042ea04(((void *) source_object) + 0x20, source_object->f_28);
  callee_0042e95c(((void *) source_object) + 8, source_object->f_10);
  callee_002579ec(((void *) source_object) + 4);
  callee_00360654(source_object);
  return;
}
