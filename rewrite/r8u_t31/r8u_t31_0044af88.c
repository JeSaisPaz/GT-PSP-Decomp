/* GT PSP EBOOT 0x0044af88 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_0044af88(GenObj_t31_arg0_909492 *value, GenObj_t31_arg1_9eba0d *object2)
{
  GenFrame_0044af88 frame;
  u32 *handle;
  void *handle2;
  void *handle3;
  u32 offset;
  u32 offset2;
  GenObj_t31_0044af88_tmp5 *entry;
  void *handle4;
  void *handle5;
  handle5 = R8U_P(R8U_A((void *) value) + 4);
  if (GT_LOAD_P(GenObj_t31_0044af88_tmp5, value->f_8) != 0)
  {
    handle4 = GT_LOAD_P(void, object2->f_0);
    entry = GT_LOAD_P(GenObj_t31_0044af88_tmp5, value->f_8);
    do
    {
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
      frame.f_30 = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (-0xc))));
      frame.f_2c[0] = offset2;
      handle = frame.f_2c;
      if (offset <= offset2)
      {
        handle = &frame.f_30;
      }
      handle2 = gen_callee_00332170(GT_LOAD_P(u8, entry->f_10), handle4, *handle);
      handle3 = R8U_P(offset - offset2);
      if (handle2 != 0)
      {
        handle3 = handle2;
      }
      if (((s32) R8U_A(handle3)) < 0)
      {
        handle3 = GT_LOAD_P(void, entry->f_c);
      }
      else
      {
        handle3 = GT_LOAD_P(void, entry->f_8);
        handle5 = entry;
      }
      entry = handle3;
    }
    while (handle3 != 0);
  }
  return handle5;
}
