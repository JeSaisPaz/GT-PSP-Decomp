/* GT PSP EBOOT 0x00329e94 - leaf helper */
#include "gen_bulk2_2c_q.h"

s64 gen_2c_q_00329e94(GenObj_2c_q_arg0_656008 *object)
{
  GenFrame_00329e94 frame;
  frame.f_20 = object->f_0;
  frame.f_1e = (u8) object->f_2;
  frame.f_1d = (u8) object->f_4;
  frame.f_1c = (u8) object->f_6;
  frame.f_1b = (u8) object->f_8;
  frame.f_1a = (u8) object->f_a;
  frame.f_19 = 0;
  return gen_callee_00317668(&frame.f_20);
}
