/* GT PSP EBOOT 0x003727d0 - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_003727d0(s32 *object, GenObj_33_i_arg1_4191a2 *object2, u32 value3, u32 value4)
{
  if ((object == 0) || ((*object) == 0))
  {
    return;
  }
  GT_STORE_P(object2->f_c , object);
  object2->f_10 = 0x7f8;
  object2->f_0 = 0xffffffff;
  object2->f_4 = value3;
  object2->f_8 = value4;
  gen_data_0056ecec = gen_callee_00476888();
  GT_STORE_P(object2->f_14 , GT_LOAD_P(void, gen_ptr_0056ecf8));
  GT_STORE_P(gen_ptr_0056ecf8 , object2);
  gen_callee_004768a8(gen_data_0056ecec);
  return;
}
