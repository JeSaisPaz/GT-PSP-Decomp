/* GT PSP EBOOT 0x0016635c - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_0016635c(Arg0Object_7ffbfb *value, float *object2, float *object3, float *object4, float *object5)
{
  Frame_0016635c frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 state;
  state = FUN_00161bd4(value);
  if (state == 2)
  {
    if (object2 != 0)
    {
      *object2 = value->f32_70;
    }
    if (object3 != 0)
    {
      *object3 = value->f32_74;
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
      p2r9g_p2r9g_b05_00_0016635c((void *) ((__INTPTR_TYPE__) state), (void *) 0, (void *) 0, frame.slot_2c, &frame.slot_30);
      if (object2 != 0)
      {
        *object2 = GenMulF(value->f32_70, frame.slot_2c[0]);
      }
      if (object3 != 0)
      {
        *object3 = GenMulF(value->f32_74, frame.slot_30);
      }
      if (object4 != 0)
      {
        *object4 = GenMulF(value->f32_78, frame.slot_2c[0]);
      }
      if (object5 == 0)
      {
        return;
      }
      *object5 = GenMulF(value->f32_7c, frame.slot_30);
      return;
    }
    frame.slot_30 = 0.0f;
    frame.slot_2c[0] = 0.0f;
    state = FUN_00161be0(value);
    if (state != 0)
    {
      FUN_00165b98(state, &frame.slot_30, frame.slot_2c, 0, 0);
    }
    if (object2 != 0)
    {
      *object2 = GenSubF(value->f32_70, frame.slot_30);
    }
    if (object3 != 0)
    {
      *object3 = GenSubF(value->f32_74, frame.slot_2c[0]);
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
