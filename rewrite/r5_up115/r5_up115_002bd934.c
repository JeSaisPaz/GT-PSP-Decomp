/* GT PSP EBOOT 0x002bd934 - leaf helper */
#include "r5_up115.h"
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

void r5_up115_002bd934(u32 source, GenObj_up115_arg1_cd63f9 *source_object, GenObj_up115_arg2_80885a *target_object)
{
  GenFrame_002bd934 frame;
  s32 status;
  u32 outcome;
  GenObj_up115_002bd934_tmp3 *node;
  s32 byte_position;
  (void) source;
  source_object->f_0 = 0;
  source_object->f_4 = 0;
  node = (GenObj_up115_002bd934_tmp3 *) ((u8 *) target_object + target_object->f_0);
  if (target_object->f_2 != 0)
  {
    byte_position = 0;
    do
    {
      callee_002be6a4(frame.f_38, node);
      status = callee_002be690(frame.f_38);
      byte_position = byte_position + 1;
      if (status == 0x54524754)
      {
        callee_e86059_002be6d4(&frame.f_34, 0);
        callee_002be730(&frame.f_3c, frame.f_38, 0);
        frame.f_34 = frame.f_3c;
        callee_002be6dc(&frame.f_3c);
        status = callee_6a4e63_002be864(&frame.f_34);
        if ((-1) < status)
        {
          outcome = callee_68126d_002be900(&frame.f_34);
          source_object->f_0 = outcome;
        }
        callee_002be730(&frame.f_40, frame.f_38, 1);
        frame.f_34 = frame.f_40;
        callee_002be6dc(&frame.f_40);
        status = callee_6a4e63_002be864(&frame.f_34);
        if ((-1) < status)
        {
          outcome = callee_68126d_002be900(&frame.f_34);
          source_object->f_4 = outcome;
        }
        callee_002be6dc(&frame.f_34);
      }
      node = (GenObj_up115_002bd934_tmp3 *) ((u8 *) node + node->f_6);
      callee_002be6b4(frame.f_38);
    }
    while (byte_position < ((s32) ((u32) target_object->f_2)));
  }
  return;
}
