/* GT PSP EBOOT 0x00256924 - leaf helper */
#include "r4u_st.h"

void r4u_st_00256924(R4uObj_00256924_value *value, u32 *object2)
{
  R4uFrame_00256924 frame;
  u32 result;
  s32 state;
  s32 state2;
  u32 result2;
  u32 result3;
  state = value->f_38;
  if (state == 0)
  {
    r4u_callee_00257b7c(r4u_str_004abb04);
  }
  result = r4u_callee_00277db0(state);
  r4u_callee2_00381eb8(&frame.f_3c, result, frame.f_3f);
  r4u_callee_00333640(frame.f_38, r4u_arru8_004abb80, value->f_3c);
  result2 = r4u_callee_00331f60(frame.f_38);
  r4u_callee_003ead1c(&frame.f_3c, frame.f_38, result2);
  result3 = r4u_callee2_00325e00(*object2, GT_LOAD_P(u8, frame.f_3c), *((u32 *) (void *) (GT_LOAD_P(u8, frame.f_3c) + (-0xc))));
  *object2 = result3;
  if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != r4u_arru8_00570fd0) && ((state2 = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state2 < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
  }
  return;
}
