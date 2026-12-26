/* GT PSP EBOOT 0x00246960 - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00246960(s32 *object)
{
  R4uFrame_00246960 frame;
  s32 state;
  u32 *cursor;
  s32 state2;
  u32 *handle;
  s32 offset;
  GT_STORE_P(frame.f_40 , object);
  state = r4u_callee_00332278();
  cursor = r4u_callee_00332284();
  r4u_callee_00294c1c(&frame.f_44, state);
  if (0 < state)
  {
    offset = 0;
    do
    {
      handle = (u32 *) (void *) ((offset * 4) + GT_LOAD_P(u8, GT_LOAD_P(R4uObjNest_00246960_1, frame.f_44)->f_14));
      r4u_callee_00381eb8(&frame.f_4c, *cursor, frame.f_4f);
      r4u_callee_002692d4(&frame.f_48, &frame.f_4c);
      offset = offset + 1;
      cursor = cursor + 1;
      if (handle != (&frame.f_48))
      {
        r4u_callee_00257ad8(handle, frame.f_48);
      }
      r4u_callee_002579ec(&frame.f_48);
      handle = (void *) (GT_LOAD_P(u8, frame.f_4c) + (-0xc));
      if ((handle != r4u_arru32_00570fd0) && ((state2 = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff), state2 < 1)))
      {
        r4u_callee_0038142c(handle, &frame.f_50);
      }
    }
    while (state != offset);
  }
  if (GT_LOAD_P(void, frame.f_40) != (&frame.f_44))
  {
    r4u_callee2_00257ad8(GT_LOAD_P(void, frame.f_40), GT_LOAD_P(R4uObjNest_00246960_1, frame.f_44));
  }
  return r4u_callee_002579ec(&frame.f_44);
}
