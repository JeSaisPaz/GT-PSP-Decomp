/* GT PSP EBOOT 0x002a0330 - leaf helper */
#include "r5_up54.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up54_002a0330(GenObj_up54_arg0_416fd1 *source_object)
{
  GenFrame_002a0330 frame;
  s32 status;
  GT_STORE_P(source_object->f_4 , gen_arru8_00570fdc);
  source_object->f_0 = 0;
  callee_003824ec(&source_object->f_4_ptr1, 0x80);
  callee_002a05f8(frame.f_1c);
  callee_003815e0(&source_object->f_4_ptr1, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return;
}
