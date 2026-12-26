/* GT PSP EBOOT 0x00318c6c - leaf helper */
#include "gen_bulk2_2c_m.h"

void *gen_2c_m_00318c6c(GenObj_2c_m_arg0_f56df3 *object, void *value2, u32 value3)
{
  gen_callee_00378830(GT_LOAD_P(void, object->f_0), value2, object->f_4);
  if (value3 < ((u32) object->f_4))
  {
    *((u8 *) (GT_LOAD_P(void, object->f_0) + value3)) = 0;
  }
  return gen_callee_00318b80(object);
}
