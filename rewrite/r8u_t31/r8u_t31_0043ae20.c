/* GT PSP EBOOT 0x0043ae20 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043ae20(GenObj_t31_arg0_aa8212 *object, u32 *object2, u32 *object3)
{
  GenFrame_0043ae20 frame;
  float fvalue;
  GenObj_t31_0043ae20_ptr *entry;
  float fvalue2;
  gen_callee_0043a840(gt_u32_from_ptr(object), gt_u32_from_ptr(object2));
  if (R8U_A(object2) < R8U_A(object3))
  {
    entry = (void *) object2;
    do
    {
      fvalue2 = (float) entry->f_4;
      if (fvalue2 < ((float) object->f_4))
      {
        frame.f_30 = entry->f_0;
        fvalue = object->f_4;
        entry->f_0 = object->f_0;
        entry->f_4 = fvalue;
        frame.f_2c = fvalue2;
        gen_callee2_0043a6f0(object, 0, (((s32) R8U_A(object2)) - ((s32) R8U_A(object))) >> 3, &frame.f_30);
      }
      entry = R8U_P(R8U_A((void *) entry) + 8);
    }
    while (R8U_A(entry) < R8U_A(object3));
  }
  gen_callee_0043ad78(object, object2);
  return;
}
