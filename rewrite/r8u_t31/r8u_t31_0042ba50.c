/* GT PSP EBOOT 0x0042ba50 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_0042ba50_tmp7 *r8u_t31_0042ba50(GenObj_t31_arg0_50885a *value, GenObj_t31_arg1_ca5ef5 *object2)
{
  GenFrame_0042ba50 frame;
  void *handle;
  void *handle2;
  u32 *handle3;
  u32 offset;
  GenObj_t31_0042ba50_tmp4 *entry;
  u32 offset2;
  void *handle4;
  GenObj_t31_0042ba50_tmp7 *entry2;
  void *handle5;
  handle5 = R8U_P(R8U_A((void *) value) + 4);
  entry2 = handle5;
  if (GT_LOAD_P(GenObj_t31_0042ba50_tmp4, value->f_8) != 0)
  {
    handle4 = GT_LOAD_P(u8, object2->f_0);
    entry = GT_LOAD_P(GenObj_t31_0042ba50_tmp4, value->f_8);
    do
    {
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
      frame.f_2c[0] = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (-0xc))));
      frame.f_30 = offset2;
      handle3 = frame.f_2c;
      if (offset2 < offset)
      {
        handle3 = &frame.f_30;
      }
      handle = gen_callee_00332170(GT_LOAD_P(u8, entry->f_10), handle4, *handle3);
      handle2 = R8U_P(offset - offset2);
      if (handle != 0)
      {
        handle2 = handle;
      }
      if (((s32) R8U_A(handle2)) < 0)
      {
        handle2 = GT_LOAD_P(void, entry->f_c);
      }
      else
      {
        handle2 = GT_LOAD_P(void, entry->f_8);
        entry2 = (void *) entry;
      }
      entry = handle2;
    }
    while (handle2 != 0);
  }
  if (R8U_A(entry2) != R8U_A(handle5))
  {
    offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object2->f_0)) + (-0xc))));
    frame.f_30 = offset;
    offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry2->f_10)) + (-0xc))));
    frame.f_2c[0] = offset2;
    handle3 = frame.f_2c;
    if (offset <= offset2)
    {
      handle3 = &frame.f_30;
    }
    handle4 = gen_callee_00332170(GT_LOAD_P(u8, object2->f_0), GT_LOAD_P(u8, entry2->f_10), *handle3);
    entry = R8U_P(offset - offset2);
    if (handle4 != 0)
    {
      entry = handle4;
    }
    if ((-1) < ((s32) R8U_A(entry)))
    {
      return entry2;
    }
  }
  return handle5;
}
