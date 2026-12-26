/* GT PSP EBOOT 0x0033bcd0 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

void gen_2c_u_nt_0033bcd0(GenObj_2c_u_nt_arg1_57365e *object, GenObj_2c_u_nt_arg1_57365e *object2)
{
  u16 word;
  u16 word2;
  u16 word3;
  u16 word4;
  u16 word5;
  u16 word6;
  u16 word7;
  gen_callee_0033b838(object);
  word = object2->f_0;
  word2 = object2->f_2;
  word3 = object2->f_4;
  word4 = object2->f_6;
  word5 = object2->f_8;
  word6 = object2->f_a;
  word7 = object2->f_c;
  object->f_e = object2->f_e;
  object->f_0 = word;
  object->f_2 = word2;
  object->f_4 = word3;
  object->f_6 = word4;
  object->f_8 = word5;
  object->f_a = word6;
  object->f_c = word7;
  return;
}
