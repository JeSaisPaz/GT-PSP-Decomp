/* GT PSP EBOOT 0x00333954 - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_00333954(GenObj_2c_t_arg0_d5c446 *value, GenObj_2c_t_arg1_00f73b *object2)
{
  s32 offset;
  s32 offset2;
  offset2 = object2->f_10;
  offset = gen_callee_0033372c(value, ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) GT_LOAD_P(void, value->f_4))))))))))))) + (value->f_c * 8), object2);
  GT_LOAD_P(GenObj_2c_t_GenObjNest_00333954_1, object2->f_c)->f_0 = 0xffffffff;
  GT_LOAD_P(GenObj_2c_t_GenObjNest_00333954_1, object2->f_c)->f_4 = 0xffffffff;
  if (offset != 0)
  {
    *((s32 *) GT_LOAD_P(GenObj_2c_t_GenObjNest_00333954_1, object2->f_c)) = offset2 - object2->f_0;
    *((s32 *) (((GenObj_2c_t_GenObjNest_00333954_1 *) ((void *) GT_LOAD_P(GenObj_2c_t_GenObjNest_00333954_1, object2->f_c) + 4)))) = offset - object2->f_0;
  }
  return (u8) (offset != 0);
}
