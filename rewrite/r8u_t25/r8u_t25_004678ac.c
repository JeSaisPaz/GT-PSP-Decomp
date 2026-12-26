/* GT PSP EBOOT 0x004678ac - leaf helper */
#include "r8u_t25.h"

u64 r8u_t25_004678ac(u32 value, GenObj_t25_arg2_cd63f9 *object2, GenObj_t25_arg2_cd63f9 *object3, void *object4, void *object5, void *object6)
{
  GenFrame_004678ac frame;
  frame.f_38 = object3->f_0;
  frame.f_2c = object2->f_4;
  frame.f_30 = object2->f_0;
  frame.f_34 = object3->f_4;
  return gen_callee_00466c7c(value, &frame.f_30, &frame.f_38, object4, object5, object6);
}
