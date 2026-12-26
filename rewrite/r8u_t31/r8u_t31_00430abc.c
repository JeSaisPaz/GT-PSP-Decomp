/* GT PSP EBOOT 0x00430abc - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00430abc(GenObj_t31_arg0_8577d7 *value, GenObj_t31_arg1_65e6e1 *object2)
{
  GenFrame_00430abc frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  u32 *handle;
  void *handle2;
  GenObj_t31_00430abc_tmp2 *entry;
  void *handle3;
  void *handle4;
  u32 offset;
  u32 offset2;
  u32 offset3;
  handle2 = R8U_P(R8U_A((void *) value) + 4);
  if (GT_LOAD_P(GenObj_t31_00430abc_tmp2, value->f_8) != 0)
  {
    offset3 = object2->f_4;
    entry = GT_LOAD_P(GenObj_t31_00430abc_tmp2, value->f_8);
    do
    {
      handle4 = R8U_P(1);
      if (offset3 < entry->f_14)
      {
        label_1:
        handle2 = GT_LOAD_P(void, entry->f_8);

      }
      else
      {
        handle4 = 0;
        if (entry->f_14 < offset3)
        {
          handle2 = GT_LOAD_P(void, entry->f_c);
        }
        else
        {
          offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object2->f_0)) + (-0xc))));
          frame.f_3c[0] = offset;
          offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
          frame.f_40 = offset2;
          handle = frame.f_3c;
          if (offset2 < offset)
          {
            handle = &frame.f_40;
          }
          handle4 = gen_callee_00332170(GT_LOAD_P(u8, object2->f_0), GT_LOAD_P(u8, entry->f_10), *handle);
          handle2 = R8U_P(offset - offset2);
          if (handle4 != 0)
          {
            handle2 = handle4;
          }
          handle4 = R8U_P(-(R8U_A(handle2) >> 0x1f));
          if (handle4 != 0)
            goto label_1;
          handle2 = GT_LOAD_P(void, entry->f_c);
        }
      }
      if (handle2 == 0)
        goto label_2;
      entry = handle2;
    }
    while (1);
  }
  label_3:
  if (R8U_A(handle2) != R8U_A(GT_LOAD_P(void, value->f_c)))
  {
    entry = gen_callee2_0035b174(handle2);
    goto label_4;
  }

  label_5:
  entry = gen_callee_00430990(value, 0, handle2, object2);

  word = 1;
  label_6:
  frame.f_34 = (((u32) (((u32) ((((u32) frame.f_34) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);

  return (((u64) frame.f_34) << 32) | ((u32) R8U_A(entry));
  label_2:
  handle2 = entry;

  if (handle4 != 0)
    goto label_3;
  label_4:
  if (((u32) object2->f_4) <= entry->f_14)
  {
    word = 0;
    if (((u32) object2->f_4) < entry->f_14)
      goto label_6;
    offset3 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
    frame.f_40 = offset3;
    offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object2->f_0)) + (-0xc))));
    frame.f_3c[0] = offset;
    handle = frame.f_3c;
    if (offset3 <= offset)
    {
      handle = &frame.f_40;
    }
    handle3 = gen_callee_00332170(GT_LOAD_P(u8, entry->f_10), GT_LOAD_P(u8, object2->f_0), *handle);
    handle4 = R8U_P(offset3 - offset);
    if (handle3 != 0)
    {
      handle4 = handle3;
    }
    if ((-1) < ((s32) R8U_A(handle4)))
    {
      word = 0;
      goto label_6;
    }
  }

  goto label_5;
}
