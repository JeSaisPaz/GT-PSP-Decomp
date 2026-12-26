/* GT PSP EBOOT 0x00329c78 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00329c78(GenObj_2c_q_arg0_fa9b31 *object, u32 value2, u32 value3)
{
  GT_STORE_P(object->f_4 , object);
  GT_STORE_P(object->f_0 , GT_LOAD_P(void, gen_ptr_005733f8));
  GT_STORE_P(gen_ptr_005733f8 , object);
  object->f_c = value3;
  object->f_8 = value2;
  return;
}
