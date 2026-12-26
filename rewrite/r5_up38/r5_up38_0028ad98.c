/* GT PSP EBOOT 0x0028ad98 - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up38_0028ad98(GenObj_up38_arg0_592577 *source_object)
{
  GenFrame_0028ad98 frame;
  s32 status;
  u32 *data_ptr;
  u32 *frame_ptr;
  u32 *object_ptr;
  s32 byte_position;
  s32 slot;
  object_ptr = ((void *) source_object) + 0x20;
  GT_STORE_P(source_object->f_0 , gen_tbl_004c9480);
  callee_8f236a_002aa204(frame.f_28, gen_arrs32_004f2ed8);
  if (object_ptr != frame.f_28)
  {
    callee_421647_00257ad8(object_ptr, frame.f_28[0]);
  }
  callee_3403e7_002579ec(frame.f_28);
  frame_ptr = ((void *) source_object) + 0x24;
  callee_8f236a_002aa204(&frame.f_2c, gen_arrs32_004f2ed8);
  if (frame_ptr != (&frame.f_2c))
  {
    callee_a4acde_00257ad8(frame_ptr, frame.f_2c);
  }
  callee_3403e7_002579ec(&frame.f_2c);
  data_ptr = (void *) (((u8 *) GT_LOAD_P(void, source_object->f_74)) + (-0xc));
  if ((data_ptr != gen_arru32_00570fd0) && ((status = callee_311373_0035c804((void *) (((u8 *) GT_LOAD_P(void, source_object->f_74)) + (-4)), 0xffffffff), status < 1)))
  {
    callee_0038142c(data_ptr, frame.f_2e);
  }
  callee_00426b00(((void *) source_object) + 0x6c);
  callee_00426b4c(((void *) source_object) + 0x64);
  callee_00426b4c(((void *) source_object) + 0x5c);
  callee_00426b98(((void *) source_object) + 0x54);
  callee_00426a30(source_object->f_44, source_object->f_48, &frame.f_2f);
  byte_position = source_object->f_44;
  if (byte_position != 0)
  {
    callee_8d52c2_00257c54(byte_position, ((source_object->f_4c - byte_position) >> 2) << 2, 4);
  }
  callee_00427458((void *) (((u8 *) source_object) + 60));
  callee_00427458((void *) (((u8 *) source_object) + 52));
  callee_5725f3_002579ec((void *) (((u8 *) source_object) + 48));
  callee_00426f5c((void *) (((u8 *) source_object) + 40));
  callee_3403e7_002579ec(frame_ptr);
  callee_3403e7_002579ec(object_ptr);
  callee_00426d44(source_object->f_14, source_object->f_18, &frame.f_30);
  slot = source_object->f_14;
  if (slot != 0)
  {
    callee_8d52c2_00257c54(slot, ((source_object->f_1c - slot) >> 2) << 2, 4);
  }
  callee_002740b0(source_object);
  return callee_5f5d22_00257c54(source_object, 0x7c, 4);
}
