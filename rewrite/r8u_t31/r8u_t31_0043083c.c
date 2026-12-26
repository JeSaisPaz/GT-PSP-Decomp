/* GT PSP EBOOT 0x0043083c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_0043083c(GenObj_t31_arg0_98aecb *value, GenObj_t31_arg1_65e6e1 *object2)
{
  GenFrame_0043083c frame;
  void *handle;
  u32 *handle2;
  void *handle3;
  u32 offset;
  u32 offset2;
  GenObj_t31_0043083c_tmp5 *entry;
  u32 state;
  void *handle4;
  handle4 = R8U_P(R8U_A((void *) value) + 4);
  if (GT_LOAD_P(GenObj_t31_0043083c_tmp5, value->f_8) != 0)
  {
    state = object2->f_4;
    entry = GT_LOAD_P(GenObj_t31_0043083c_tmp5, value->f_8);
    do
    {
      if (state < entry->f_14)
      {
        handle = GT_LOAD_P(void, entry->f_8);
        label_1:
        handle4 = entry;

      }
      else
        if (entry->f_14 < state)
      {
        handle = GT_LOAD_P(void, entry->f_c);
      }
      else
      {
        offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object2->f_0)) + (-0xc))));
        frame.f_30 = offset;
        offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
        frame.f_2c[0] = offset2;
        handle2 = frame.f_2c;
        if (offset <= offset2)
        {
          handle2 = &frame.f_30;
        }
        handle3 = gen_callee_00332170(GT_LOAD_P(u8, object2->f_0), GT_LOAD_P(u8, entry->f_10), *handle2);
        handle = R8U_P(offset - offset2);
        if (handle3 != 0)
        {
          handle = handle3;
        }
        if (((s32) R8U_A(handle)) < 0)
        {
          handle = GT_LOAD_P(void, entry->f_8);
          goto label_1;
        }
        handle = GT_LOAD_P(void, entry->f_c);
      }
      entry = handle;
    }
    while (handle != 0);
  }
  return handle4;
}
