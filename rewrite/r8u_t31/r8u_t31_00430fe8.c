/* GT PSP EBOOT 0x00430fe8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_00430fe8(GenObj_t31_arg0_56f83e *value, GenObj_t31_arg1_65e6e1 *object2)
{
  GenFrame_00430fe8 frame;
  void *handle;
  void *handle2;
  u32 *handle3;
  GenObj_t31_00430fe8_tmp3 *entry;
  u32 offset;
  u32 offset2;
  u32 offset3;
  GenObj_t31_00430fe8_tmp7 *entry2;
  void *handle4;
  handle4 = R8U_P(R8U_A((void *) value) + 4);
  entry2 = handle4;
  if (GT_LOAD_P(GenObj_t31_00430fe8_tmp3, value->f_8) != 0)
  {
    offset3 = object2->f_4;
    entry = GT_LOAD_P(GenObj_t31_00430fe8_tmp3, value->f_8);
    do
    {
      if (entry->f_14 < offset3)
      {
        handle = GT_LOAD_P(void, entry->f_c);
      }
      else
      {
        if (offset3 < entry->f_14)
        {
          handle = GT_LOAD_P(void, entry->f_8);
        }
        else
        {
          offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
          frame.f_2c[0] = offset2;
          offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object2->f_0)) + (-0xc))));
          frame.f_30 = offset;
          handle3 = frame.f_2c;
          if (offset < offset2)
          {
            handle3 = &frame.f_30;
          }
          handle2 = gen_callee_00332170(GT_LOAD_P(u8, entry->f_10), GT_LOAD_P(u8, object2->f_0), *handle3);
          handle = R8U_P(offset2 - offset);
          if (handle2 != 0)
          {
            handle = handle2;
          }
          if (((s32) R8U_A(handle)) < 0)
          {
            handle = GT_LOAD_P(void, entry->f_c);
            goto label_1;
          }
          handle = GT_LOAD_P(void, entry->f_8);
        }
        entry2 = (void *) entry;
      }
      label_1:
      entry = handle;

    }
    while (handle != 0);
  }
  if (R8U_A(entry2) != R8U_A(handle4))
  {
    if (((u32) object2->f_4) < entry2->f_14)
    {
      return handle4;
    }
    if (entry2->f_14 < ((u32) object2->f_4))
    {
      handle4 = entry2;
    }
    else
    {
      offset3 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object2->f_0)) + (-0xc))));
      frame.f_30 = offset3;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry2->f_10)) + (-0xc))));
      frame.f_2c[0] = offset2;
      handle3 = frame.f_2c;
      if (offset3 <= offset2)
      {
        handle3 = &frame.f_30;
      }
      handle = gen_callee_00332170(GT_LOAD_P(u8, object2->f_0), GT_LOAD_P(u8, entry2->f_10), *handle3);
      entry = R8U_P(offset3 - offset2);
      if (handle != 0)
      {
        entry = handle;
      }
      if (((s32) R8U_A(entry)) < 0)
      {
        return handle4;
      }
      handle4 = entry2;
    }
  }
  return handle4;
}
