/* GT PSP EBOOT 0x00320678 - leaf helper */
#include "gen_bulk2_2c_p.h"

GenObj_2c_p_arg0_31e67e *gen_2c_p_00320678(GenObj_2c_p_arg0_31e67e *object, GenObj_2c_p_arg1_7810af *value2)
{
  s32 word;
  s32 result;
  s32 word2;
  s32 offset;
  gen_callee_003304e0(((u8 *) value2) + 0x1c);
  offset = value2->f_10;
  word2 = value2->f_4;
  word = value2->f_14;
  result = gen_callee_00320cf0(value2);
  object->f_4 = result;
  object->f_0 = offset + (word2 * word);
  gen_callee_0033057c(((void *) value2) + 0x1c);
  return object;
}
