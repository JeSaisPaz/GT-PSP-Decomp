/* GT PSP EBOOT 0x0027b5fc - leaf helper */
#include "r5_up50.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up50_arg0_682b06 *r5_up50_0027b5fc(GenObj_up50_arg0_682b06 *source_object, u32 source, void *input)
{
  GenFrame_0027b5fc frame;
  s32 byte_position;
  u32 outcome;
  u8 *scan_ptr;
  u32 *data_ptr;
  s32 slot;
  s32 stride;
  frame.f_40 = source;
  callee_0026572c(source_object, input);
  if (((u32) source_object->f_0) != gen_data_004f2fdc)
  {
    callee_00259438(&frame.f_74);
    callee_002795fc(frame.f_40, &frame.f_74, source_object);
    if (frame.f_74 != 0)
    {
      callee_87e217_00384f44(&frame.f_70, (void *) (((u8 *) GT_LOAD_P(void, source_object->f_0_ptr)) + 4));
      byte_position = *((s32 *) (GT_LOAD_P(u8, frame.f_70) + (-0xc)));
      stride = byte_position + (-1);
      if ((-1) < stride)
      {
        slot = 0;
        scan_ptr = GT_LOAD_P(u8, frame.f_70);
        do
        {
          slot = slot + 1;
          if ((-1) < (*((s32 *) (scan_ptr + (-4)))))
          {
            callee_00384ff8(&frame.f_70);
            scan_ptr = GT_LOAD_P(u8, frame.f_70);
          }
        }
        while (((((s32) (*((s8 *) (scan_ptr + stride)))) - 0x30U) < 10) && ((stride = stride + (-1), byte_position != slot)));
      }
      callee_0038996c(&frame.f_6c, &frame.f_70, 0, stride + 1);
      callee_003815e0(&frame.f_70, &frame.f_6c);
      byte_position = 0;
      while (1)
      {
        callee_b3598f_00265654(frame.f_78, &frame.f_70);
        callee_0026623c(source_object, frame.f_78);
        callee_00f46b_00265d68(frame.f_78);
        callee_002795fc(frame.f_40, &frame.f_74, source_object);
        stride = byte_position + 1;
        if (frame.f_74 == 0)
          break;
        callee_0033367c(frame.f_68, 0x20, gen_arru8_004ad4a4, byte_position);
        callee_5c9747_00384f44(&frame.f_7c, &frame.f_6c);
        outcome = callee_b6f245_00331f60(frame.f_68);
        callee_003ead1c(&frame.f_7c, frame.f_68, outcome);
        callee_003815e0(&frame.f_70, &frame.f_7c);
        data_ptr = (void *) (GT_LOAD_P(u8, frame.f_7c) + (-0xc));
        byte_position = stride;
        if (data_ptr != gen_arru32_00570fd0)
        {
          stride = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_7c) + (-4), 0xffffffff);
          if (stride < 1)
          {
            callee_0038142c(data_ptr, frame.f_7e);
          }
        }
      }

      if (((GT_LOAD_P(u8, frame.f_6c) + (-0xc)) != gen_arru8_00570fd0) && ((byte_position = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_6c) + (-4), 0xffffffff), byte_position < 1)))
      {
        callee_0038142c(GT_LOAD_P(u8, frame.f_6c) + (-0xc), &frame.f_7f);
      }
      if (((GT_LOAD_P(u8, frame.f_70) + (-0xc)) != gen_arru8_00570fd0) && ((byte_position = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_70) + (-4), 0xffffffff), byte_position < 1)))
      {
        callee_0038142c(GT_LOAD_P(u8, frame.f_70) + (-0xc), &frame.f_80);
      }
    }
    callee_5725f3_002579ec(&frame.f_74);
  }
  return source_object;
}
