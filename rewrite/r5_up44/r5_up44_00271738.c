/* GT PSP EBOOT 0x00271738 - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up44_00271738(GenObj_up44_arg0_a31912 *source_object, GenObj_up44_arg1_135ced *target_object, u32 source, void *input)
{
  GenFrame_00271738 frame;
  u32 outcome;
  s32 status;
  void *data_ptr;
  callee_00294220(source_object, target_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004cfae8);
  callee_0027b8e8(&frame.f_2c, source, 0, gen_arru8_004acd94);
  callee_5c9747_00384f44(&frame.f_28, &frame.f_2c);
  callee_003ead1c(&frame.f_28, gen_arru8_004acd94, 2);
  data_ptr = GT_LOAD_P(void, GT_LOAD_P(GenObj_up44_GenObjNest_00271738_1, target_object->f_0)->f_4_ptr);
  callee_5c9747_00384f44(&frame.f_24, &frame.f_28);
  outcome = callee_00331f60(data_ptr);
  callee_003ead1c(&frame.f_24, data_ptr, outcome);
  callee_00265654(((void *) source_object) + 0x14, &frame.f_24);
  if ((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00570fd0)
  {
    status = callee_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff);
    if (status < 1)
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), frame.f_2e);
    }
  }
  if ((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0)
  {
    status = callee_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff);
    if (status < 1)
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), &frame.f_2f);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  callee_00272abc(((void *) source_object) + 0x18, input);
  return;
}
