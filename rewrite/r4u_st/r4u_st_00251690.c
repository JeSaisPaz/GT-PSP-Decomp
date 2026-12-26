/* GT PSP EBOOT 0x00251690 - leaf helper */
#include "r4u_st.h"

void *r4u_st_00251690(void *value, R4uObj_00251690_value2 *value2, R4uObj_00251690_value3 *value3)
{
  R4uFrame_00251690 frame;
  u8 *handle;
  s32 state;
  if (value2->f_38 == 0)
  {
    handle = r4u_arru8_0048a9c8;
  }
  else
  {
    handle = GT_LOAD_P(void, value3->f_1c);
    if (GT_LOAD_P(void, value3->f_1c) == 0)
    {
      if (GT_LOAD_P(R4uObjNest_00251690_1, value3->f_18) == 0)
      {
        r4u_callee_00257b7c(r4u_str_004ab634);
        handle = 0;
      }
      else
      {
        handle = GT_LOAD_P(void, GT_LOAD_P(R4uObjNest_00251690_1, value3->f_18)->f_c);
      }
    }
  }
  r4u_callee_00381eb8(&frame.f_1c, handle, frame.f_1f);
  r4u_callee_002692d4(frame.f_18, &frame.f_1c);
  r4u_callee_00257a78(value, frame.f_18);
  r4u_callee_002579ec(frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
  }
  return value;
}
