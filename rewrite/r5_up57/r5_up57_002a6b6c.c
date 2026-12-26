/* GT PSP EBOOT 0x002a6b6c - leaf helper */
#include "r5_up57.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up57_002a6b6c(GenObj_up57_arg0_2111a3 *source, u32 input)
{
  GenFrame_002a6b6c frame;
  s32 status;
  s32 lock_status;
  u32 *data_ptr;
  u32 byte_position;
  u32 slot;
  void *frame_ptr;
  void *object_ptr;
  s32 match_status;
  GenObj_up57_002a6b6c_tmp *outcome;
  object_ptr = GT_LOAD_P(void, source->f_4);
  if (object_ptr == 0)
  {
    callee_00257b7c(gen_str_004af0b0);
  }
  callee_d63559_00381eb8(&frame.f_3c, input, frame.f_3e);
  outcome = callee_0042dd6c(((void *) source) + 8, &frame.f_3c);
  if (((void *) source + 0xc) == ((void *) outcome))
  {
    label_1:
    callee_438e7c_00384f44(frame.f_30, &frame.f_3c);

    GT_STORE_P(frame.f_30[1] , 0);
    outcome = callee_0042f5fc(((void *) source) + 8, outcome, frame.f_30);
    if ((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) != gen_arru8_00570fd0)
    {
      lock_status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff);
      if (0 < lock_status)
      {
        outcome = GT_LOAD_P(GenObj_up57_002a6b6c_tmp, outcome->f_14);
        goto label_2;
      }
      callee_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), &frame.f_3f);
    }
  }
  else
  {
    byte_position = *((u32 *) (GT_LOAD_P(u8, frame.f_3c) + (-0xc)));
    frame.f_38 = byte_position;
    slot = *(u32 *)(GT_LOAD_P(u8, outcome->f_10) - 0xc);
    data_ptr = &frame.f_34;
    if (byte_position <= slot)
    {
      data_ptr = &frame.f_38;
    }
    frame.f_34 = slot;
    status = callee_00332170(GT_LOAD_P(u8, frame.f_3c), GT_LOAD_P(u8, outcome->f_10), *data_ptr);
    lock_status = byte_position - slot;
    if (status != 0)
    {
      lock_status = status;
    }
    if (lock_status < 0)
      goto label_1;
  }
  outcome = GT_LOAD_P(GenObj_up57_002a6b6c_tmp, outcome->f_14);
  label_2:
  callee_0026db00(object_ptr, outcome->f_4);

  if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((match_status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), match_status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
  }
  return;
}
