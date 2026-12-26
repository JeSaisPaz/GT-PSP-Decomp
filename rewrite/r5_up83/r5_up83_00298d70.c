/* GT PSP EBOOT 0x00298d70 - leaf helper */
#include "r5_up83.h"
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

void *r5_up83_00298d70(void *source, u32 input, GenObj_up83_arg2_9eba0d *source_object)
{
  GenFrame_00298d70 frame;
  void *data_ptr;
  s32 status;
  if ((*((s32 *) ((void *) (((u8 *) GT_LOAD_P(void, source_object->f_0)) + (-0xc))))) == 0)
  {
    callee_b22c20_00381eb8(source, gen_arru8_0048ba68, frame.f_3c);
  }
  else
  {
    data_ptr = callee_00297e00(input);
    callee_87e217_00384f44(&frame.f_34, data_ptr);
    callee_002a05f8(&frame.f_38);
    callee_554b1b_002a11e0(&frame.f_30, &frame.f_38, source_object);
    if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_3d);
    }
    callee_002a153c(frame.f_2c, &frame.f_34, &frame.f_30);
    callee_1d57a9_00384f44(source, frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_3e);
    }
    if (((GT_LOAD_P(u8, frame.f_30) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_30) + (-4), 0xffffffff), status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_30) + (-0xc), &frame.f_3f);
    }
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
    }
  }
  return source;
}
