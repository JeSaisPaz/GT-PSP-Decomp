/* GT PSP EBOOT 0x0030a5b8 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030a5b8(GenObj_2c_j_arg0_62f94e *object, GenObj_2c_j_arg1_73975a *value2)
{
  s32 state;
  s8 state2;
  gen_callee_00330888(((void *) object) + 4);
  if (object == GT_LOAD_P(void, value2->f_58))
  {
    object->f_108 = object->f_108 + 1;
    state = gen_callee_0031bbac(((void *) object) + 0xf8, ((void *) value2) + 0x5c);
    if (state != 0)
    {
      if (value2->f_ec != 0)
      {
        object->f_ec = value2->f_ec;
      }
      gen_callee_0031bc48(((void *) object) + 0xf8, ((void *) value2) + 0x5c);
      if (object->f_fc == 0)
      {
        state2 = (s8) object->f_68;
        object->f_68_u8 = 0;
        GT_LOAD_FN(GenVfn_0030a5b8_1, GT_LOAD_P(GenVt_0030a5b8_object, object->f_0)->f_24)(object);
        goto label_1;
      }
    }
  }
  state2 = '\0';
  label_1:
  gen_callee_00330b24(((void *) object) + 4);

  if (state2 == '\0')
  {
    return;
  }
  gen_callee_00309eb0(object);
  return;
}
