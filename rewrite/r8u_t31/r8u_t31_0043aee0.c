/* GT PSP EBOOT 0x0043aee0 - leaf helper */
#include "r8u_t31.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043aee0(GenObj_t31_arg0_c70445 *object, void *value2, s32 value3)
{
  GenFrame_0043aee0 frame;
  GenObj_t31_0043aee0_ptr *entry;
  void *handle;
  GenObj_t31_0043aee0_ptr2 *entry2;
  void *handle2;
  s32 offset;
  s32 offset2;
  float fvalue;
  float fvalue2;
  handle = R8U_P((R8U_A((void *) value2) - ((s32) R8U_A(object))) >> 3);
  if (R8U_A(handle) < 0x11)
  {
    return;
  }
  offset = 0;
  handle2 = value2;
  offset2 = value3;
  if (value3 != 0)
  {
    do
    {
      entry = R8U_P(R8U_A((void *) object) + (((R8U_A(handle) / 2) * 2) * 4));
      fvalue = (float) object->f_4;
      fvalue2 = (float) entry->f_4;
      entry2 = (GenObj_t31_0043aee0_ptr2 *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-8)));
      offset2 = offset2 + (-1);
      if (fvalue < fvalue2)
      {
        if ((*((float *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-4))))) <= fvalue2)
        {
          if ((*((float *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-4))))) <= fvalue)
          {
            frame.f_2c = object->f_4;
            entry2 = (void *) object;
            goto label_1;
          }
        }
        else
        {
          entry2 = (void *) entry;
        }
        label_2:
        frame.f_2c = gt_fpu_from_bits(entry2->f_4);

      }
      else
      {
        if ((*((float *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-4))))) <= fvalue)
        {
          if ((*((float *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-4))))) <= fvalue2)
          {
            entry2 = (void *) entry;
          }
          else
          {
          }
          goto label_2;
        }
        frame.f_2c = object->f_4;
        entry2 = (void *) object;
      }
      label_1:
      frame.f_30 = entry2->f_0;

      offset = offset + 1;
      value2 = gen_callee_0043aa44(object, handle2, &frame.f_30);
      r8u_t31_0043aee0((void *) value2, handle2, offset2);
      handle = R8U_P((R8U_A((void *) value2) - ((s32) R8U_A(object))) >> 3);
      if (R8U_A(handle) < 0x11)
      {
        return;
      }
      handle2 = value2;
    }
    while (value3 != offset);
  }
  gen_callee_0043ae20(object, value2, value2);
  return;
}
