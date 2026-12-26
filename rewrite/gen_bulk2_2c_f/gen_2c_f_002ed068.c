/* GT PSP EBOOT 0x002ed068 - leaf helper */
#include "gen_bulk2_2c_f.h"

u32 gen_2c_f_002ed068(GenObj_2c_f_arg0_5e4e02 *object, u32 value2, u32 value3)
{
  GenFrame_002ed068 frame;
  if ((s8) value3 == '\0')
  {
    return gen_callee_0043ab78(GT_LOAD_P(void, object->f_0), GT_LOAD_P(void, object->f_4), value2);
  }
  else
  {
    GT_STORE_P(frame.f_20 , GT_LOAD_P(void, object->f_0));
    GT_STORE_P(frame.f_1c[0] , GT_LOAD_P(void, object->f_4));
    return gen_callee_0043aacc(frame.f_1c, &frame.f_20, value2);
  }
}
