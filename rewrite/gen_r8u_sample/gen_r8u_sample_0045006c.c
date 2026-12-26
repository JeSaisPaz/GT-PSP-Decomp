/* GT PSP EBOOT 0x0045006c - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_0045006c(GenVtObj_r8u_sample_004d6f38 *object, u32 value2, u32 value3, u32 value4)
{
  s32 state;
  u32 word;
  gen_callee_00473004(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d6f38);
  gen_callee_0035d540(((void *) object) + 0x24, value2, value3);
  state = gen_callee_0035d534(((void *) object) + 0x24);
  if (state == 0)
  {
    return;
  }
  object->f_2c = value3;
  object->f_7c = value4;
  gen_callee_00472aa4(object);
  word = object->f_78;
  object->f_18 = 0;
  object->f_c = word;
  object->f_81 = 0;
  object->f_82 = 0;
  object->f_4 = word;
  object->f_8 = word;
  object->f_14 = 0;
  object->f_10 = 0;
  return;
}
