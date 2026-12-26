/* GT PSP EBOOT 0x0042fae8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_0042fae8(GenObj_t31_arg0_2a7954 *value, GenObj_t31_arg1_ca5ef5 *object2)
{
  GenFrame_0042fae8 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  u32 *handle;
  void *handle2;
  GenObj_t31_0042fae8_tmp2 *entry;
  u32 offset;
  void *handle3;
  u32 offset2;
  void *handle4;
  handle4 = R8U_P(R8U_A((void *) value) + 4);
  if (GT_LOAD_P(GenObj_t31_0042fae8_tmp2, value->f_8) == 0)
  {
    label_1:
    if (R8U_A(handle4) != R8U_A(GT_LOAD_P(void, value->f_c)))
    {
      entry = gen_callee2_0035b174(handle4);
      goto label_2;
    }

  }
  else
  {
    handle4 = GT_LOAD_P(u8, object2->f_0);
    entry = GT_LOAD_P(GenObj_t31_0042fae8_tmp2, value->f_8);
    while (1)
    {
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (-0xc))));
      frame.f_3c[0] = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
      frame.f_40 = offset2;
      handle = frame.f_3c;
      if (offset2 < offset)
      {
        handle = &frame.f_40;
      }
      handle2 = gen_callee_00332170(handle4, GT_LOAD_P(u8, entry->f_10), *handle);
      handle3 = R8U_P(offset - offset2);
      if (handle2 != 0)
      {
        handle3 = handle2;
      }
      if (((s32) R8U_A(handle3)) < 0)
      {
        handle2 = GT_LOAD_P(void, entry->f_8);
      }
      else
      {
        handle2 = GT_LOAD_P(void, entry->f_c);
      }
      if (handle2 == 0)
        break;
      entry = handle2;
    }

    handle4 = entry;
    if (((s32) R8U_A(handle3)) < 0)
      goto label_1;
    label_2:
    offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));

    frame.f_40 = offset;
    offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object2->f_0)) + (-0xc))));
    frame.f_3c[0] = offset2;
    handle = frame.f_3c;
    if (offset <= offset2)
    {
      handle = &frame.f_40;
    }
    handle2 = gen_callee_00332170(GT_LOAD_P(u8, entry->f_10), GT_LOAD_P(u8, object2->f_0), *handle);
    handle3 = R8U_P(offset - offset2);
    if (handle2 != 0)
    {
      handle3 = handle2;
    }
    word = 0;
    if ((-1) < ((s32) R8U_A(handle3)))
      goto label_3;
  }
  entry = gen_callee_0042f9e8(value, 0, handle4, object2);
  word = 1;
  label_3:
  frame.f_34 = (((u32) (((u32) ((((u32) frame.f_34) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);

  return (((u64) frame.f_34) << 32) | ((u32) R8U_A(entry));
}
