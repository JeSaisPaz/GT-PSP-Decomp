/* GT PSP EBOOT 0x0030a190 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030a190(GenObj_2c_j_arg0_e0e34a *object)
{
  u8 word;
  word = 0;
  gen_callee_00330888(((void *) object) + 4);
  if (object->f_a4 == 0)
  {
    if (object->f_38 == 0)
    {
      object->f_a8 = 4;
      word = 1;
    }
    else
    {
      gen_callee_0030cdc4(object->f_38, object);
    }
  }
  gen_callee_00330b24(((void *) object) + 4);
  if (word)
  {
    GT_LOAD_FN(GenVfn_0030a190_1, GT_LOAD_P(GenVt_0030a190_object, object->f_0)->f_24)(object);
    return;
  }
  return;
}
