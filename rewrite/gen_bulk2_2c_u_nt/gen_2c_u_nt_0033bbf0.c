/* GT PSP EBOOT 0x0033bbf0 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

void gen_2c_u_nt_0033bbf0(GenObj_2c_u_nt_arg1_b293d0 *object, GenObj_2c_u_nt_arg1_b293d0 *object2)
{
  u32 word;
  u32 word2;
  u32 word3;
  gen_callee_0033b838(object);
  word = object2->f_4;
  word2 = object2->f_8;
  word3 = object2->f_c;
  object->f_0 = object2->f_0;
  object->f_4 = word;
  object->f_8 = word2;
  object->f_c = word3;
  return;
}
