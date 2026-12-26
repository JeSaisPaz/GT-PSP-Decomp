/* GT PSP EBOOT 0x00469258 - leaf helper */
#include "r8u_t26.h"

u64 r8u_t26_00469258(u32 value, GenObj_t26_arg2_cd63f9 *object2, GenObj_t26_arg2_cd63f9 *object3, void *object4, void *object5, void *object6)
{
  GenFrame_00469258 frame;
  frame.f_38 = object3->f_0;
  frame.f_2c = object2->f_4;
  frame.f_30 = object2->f_0;
  frame.f_34 = object3->f_4;
  return gen_callee_0046856c(value, &frame.f_30, &frame.f_38, object4, object5, object6);
}
