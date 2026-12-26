/* GT PSP EBOOT 0x00165b98 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_00165b98(Arg0Object_7ffbfb *value, float *object2, float *object3, float *object4, float *object5)
{
  Frame_00165b98 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 state;
  state = FUN_00161bd4(value);
  if (state == 2)
  {
    frame.slot_28 = 0.0f;
    frame.slot_24 = 0.0f;
    state = FUN_00161be0(value);
    if (state != 0)
    {
      p2r9g_p2r9g_b05_00_00165b98((void *) ((__INTPTR_TYPE__) state), &frame.slot_28, &frame.slot_24, (void *) 0, (void *) 0);
    }
    if (object2 != 0)
    {
      *object2 = GenAddF(value->f32_70, frame.slot_28);
    }
    if (object3 != 0)
    {
      *object3 = GenAddF(value->f32_74, frame.slot_24);
    }
  }
  else
  {
    if (state != 3)
    {
      if (state != 1)
      {
        return;
      }
      state = FUN_00161be0(value);
      if (state == 0)
      {
        return;
      }
      p2r9g_p2r9g_b05_00_00165b98((void *) ((__INTPTR_TYPE__) state), &frame.slot_30, &frame.slot_2c, &frame.slot_24, &frame.slot_28);
      if (object2 != 0)
      {
        *object2 = GenAddF(GenMulF(value->f32_70, frame.slot_24), frame.slot_30);
      }
      if (object3 != 0)
      {
        *object3 = GenAddF(GenMulF(value->f32_74, frame.slot_28), frame.slot_2c);
      }
      if (object4 != 0)
      {
        *object4 = GenMulF(value->f32_78, frame.slot_24);
      }
      if (object5 == 0)
      {
        return;
      }
      *object5 = GenMulF(value->f32_7c, frame.slot_28);
      return;
    }
    if (object2 != 0)
    {
      *object2 = value->f32_70;
    }
    if (object3 != 0)
    {
      *object3 = value->f32_74;
    }
  }
  if (object4 != 0)
  {
    *object4 = value->f32_78;
  }
  if (object5 != 0)
  {
    *object5 = value->f32_7c;
  }
  return;
}
