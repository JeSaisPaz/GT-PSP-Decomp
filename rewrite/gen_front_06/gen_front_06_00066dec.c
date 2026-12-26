/* GT PSP EBOOT 0x00066dec - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00066dec(GenObj_front_06_arg0_33a4ce *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s32 word;
  u32 result;
  GenFp_00066dec_ptr word2;
  s32 offset;
  (void) word;
  offset = 0;
  while (1)
  {
    word2 = GT_LOAD_FN(GenFp_00066dec_ptr, GT_LOAD_P(GenVt_00066dec_object, object->f_0)->f_8);
    result = gen_callee_cd8a63_00066f70(object->f_1c, offset);
    (*word2)(object, offset, result);
    if ((offset + 1) == 3)
      break;
    (void) word;
    offset = offset + 1;
  }

  gen_callee_f9dcf9_00067d48(object->f_1c, ((void *) object) + 4);
  result = gen_callee_6d20d7_00067438(object->f_1c);
  gen_callee_07af95_0007933c(result, ((void *) object) + 0x64);
  object->f_20 = value2;
  return;
}
