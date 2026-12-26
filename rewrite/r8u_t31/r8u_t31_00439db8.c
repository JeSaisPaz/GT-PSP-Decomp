/* GT PSP EBOOT 0x00439db8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00439db8(GenObj_t31_arg0_162a8f *object, GenObj_t31_arg1_6b9a42 *value2)
{
  s16 state;
  s16 state2;
  void *handle;
  s16 offset;
  gen_callee_00439d14(object, value2);
  state = value2->f_4;
  if ((-1) < state)
  {
    ((s16 *) (void *) object)[(state * 0x3e) + 9] = value2->f_6;
  }
  state2 = value2->f_6;
  if ((-1) < state2)
  {
    ((s16 *) (void *) object)[(state2 * 0x3e) + 8] = state;
  }
  handle = R8U_P(((s32) ((u32) ((R8U_A((void *) value2) - ((s32) (R8U_A((void *) object) + 0xc))) >> 2) * 0xbdef7bdfu)));
  if (R8U_A(handle) == object->f_0)
  {
    object->f_0 = state2;
  }
  if (R8U_A(handle) == object->f_2)
  {
    object->f_2 = value2->f_4;
  }
  value2->f_6_u16 = 0xffff;
  value2->f_4_u16 = 0xffff;
  value2->f_8 = object->f_4;
  offset = ((u16) object->f_8);
  object->f_4 = (s16) R8U_A(handle);
  object->f_8 = offset + (-1);
  if (((s16) (offset + (-1))) == 0)
  {
    gen_callee_00439aa0(object);
    return;
  }
  return;
}
