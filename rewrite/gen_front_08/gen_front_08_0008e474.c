/* GT PSP EBOOT 0x0008e474 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008e474(GenObj_front_08_arg0_0e0459 *object)
{
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  state = gen_callee_53f024_0008d488(object);
  if ((-1) < state)
  {
    gen_callee_cfb639_000f4a84(object->f_c, object->f_20, 0);
    result = gen_callee_1ef8bc_000944d4(object->f_c, object->f_20);
    gen_callee_c15b0d_0008c288(GT_LOAD_P(u32, object->f_4c), object->f_34, object->f_40);
    result2 = gen_callee_92466d_0008cc5c(GT_LOAD_P(u32, object->f_4c), 0);
    result3 = gen_callee_9a7ca8_0008cb20(GT_LOAD_P(u32, object->f_4c), 0);
    gen_callee_d55263_00092070(result, result2, result3);
    result3 = object->f_0;
    result2 = gen_callee_3929ae_0008b548(GT_LOAD_P(u32, object->f_4c));
    gen_callee_bcb5eb_0008e468(result3, result2, 0, 2, object->f_4, object->f_c);
    gen_callee_9e9932_000923c4(result);
  }
  return (u8) ((-1) < state);
}
