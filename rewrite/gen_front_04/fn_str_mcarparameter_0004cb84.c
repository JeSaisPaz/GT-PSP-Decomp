/* GT PSP EBOOT 0x0004cb84 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_0004cb84(u8 *object, u32 value2)
{
  GenFrame_0004cb84 frame;
  s32 *handle;
  s32 *handle2;
  void *handle3;
  GenObj_front_04_0004cb84_ptr3 *entry;
  s32 *handle4;
  s32 offset;
  handle2 = gen_callee_11d721_003275e0(0x804);
  gen_callee_9be2f7_000507c4(&frame.f_42c, value2);
  if (frame.f_42c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  handle3 = gen_callee_c5c541_00050678(frame.f_42c);
  gen_callee_5725f3_002579ec(&frame.f_42c);
  gen_callee_7b4c33_000a1b3c(handle3, &frame.f_428);
  *handle2 = frame.f_428;
  if (0 < frame.f_428)
  {
    offset = 0;
    handle4 = frame.f_424;
    entry = (void *) handle2;
    do
    {
      offset = offset + 1;
      entry->f_4 = *handle4;
      handle = ((void *) handle4) + 4;
      handle4 = ((void *) handle4) + 8;
      entry->f_8 = *handle;
      entry = (void *) (&entry->f_8);
    }
    while (frame.f_428 != offset);
  }
  gen_callee_ffb4f8_00240d9c(&frame.f_430, handle2, 0x804, 1);
  if (((void *) object) != (&frame.f_430))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_430);
  }
  return gen_callee_3403e7_002579ec(&frame.f_430);
}
