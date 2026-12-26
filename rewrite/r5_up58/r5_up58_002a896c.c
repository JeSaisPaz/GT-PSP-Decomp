/* GT PSP EBOOT 0x002a896c - leaf helper */
#include "r5_up58.h"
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

u32 r5_up58_002a896c(s32 source, GenObj_up58_arg1_ca5ef5 *source_object)
{
  GenFrame_002a896c frame;
  s32 status;
  s32 lock_status;
  u32 byte_position;
  u32 slot;
  u32 *data_ptr;
  u8 flags;
  flags = 0;
  if ((*((s32 *) ((void *) (((u8 *) GT_LOAD_P(u8, source_object->f_0)) + (-0xc))))) != 0)
  {
    callee_00381eb8(&frame.f_4c, gen_arru8_004af374, frame.f_4e);
    slot = *((u32 *) ((void *) (((u8 *) GT_LOAD_P(u8, source_object->f_0)) + (-0xc))));
    frame.f_48 = slot;
    byte_position = *((u32 *) (GT_LOAD_P(u8, frame.f_4c) + (-0xc)));
    flags = 1;
    frame.f_44 = byte_position;
    data_ptr = &frame.f_44;
    if (slot <= byte_position)
    {
      data_ptr = &frame.f_48;
    }
    status = callee_644496_00332170(GT_LOAD_P(u8, source_object->f_0), GT_LOAD_P(u8, frame.f_4c), *data_ptr);
    lock_status = slot - byte_position;
    if (status != 0)
    {
      lock_status = status;
    }
    if ((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00570fd0)
    {
      status = callee_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff);
      if (status < 1)
      {
        callee_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_4f);
      }
    }
    if (lock_status != 0)
    {
      callee_763173_003304e0(source + 0x84);
      callee_00384f44(&frame.f_40, source_object);
      frame.f_3c = callee_00325e88(0, GT_LOAD_P(u8, source_object->f_0), *((u32 *) ((void *) (((u8 *) GT_LOAD_P(u8, source_object->f_0)) + (-0xc)))));
      lock_status = callee_00430fe8(source + 0x68, &frame.f_40);
      if (((GT_LOAD_P(u8, frame.f_40) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_40) + (-4), 0xffffffff), status < 1)))
      {
        callee_0038142c(GT_LOAD_P(u8, frame.f_40) + (-0xc), &frame.f_50);
      }
      flags = (source + 0x6c) != lock_status;
      callee_811320_0033057c(source + 0x84);
    }
  }
  return (u8) (flags);
}
