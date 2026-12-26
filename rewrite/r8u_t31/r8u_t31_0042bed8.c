/* GT PSP EBOOT 0x0042bed8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_0042bed8_tmp2 *r8u_t31_0042bed8(GenObj_t31_arg0_61cbb7 *value, GenObj_t31_arg1_23d48f *value2, GenObj_t31_arg2_77652d *object3)
{
  GenFrame_0042bed8 frame;
  void *handle;
  GenObj_t31_0042bed8_tmp2 *entry;
  GenObj_t31_0042bed8_tmp3 *entry2;
  u32 *handle2;
  u32 offset;
  u32 offset2;
  void *handle3;
  if ((R8U_A((void *) value) + 4) == R8U_A(value2))
  {
    if (value->f_14 != 0)
    {
      entry = GT_LOAD_P(GenObj_t31_0042bed8_tmp2, value->f_10);
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
      frame.f_60 = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0042bed8_tmp2, object3->f_0)) + (-0xc))));
      frame.f_5c[0] = offset2;
      handle2 = frame.f_5c;
      if (offset <= offset2)
      {
        handle2 = &frame.f_60;
      }
      handle = gen_callee2_00332170(GT_LOAD_P(u8, entry->f_10), GT_LOAD_P(GenObj_t31_0042bed8_tmp2, object3->f_0), *handle2);
      entry2 = R8U_P(offset - offset2);
      if (handle != 0)
      {
        entry2 = handle;
      }
      if (((s32) R8U_A(entry2)) < 0)
      {
        label_1:
        entry = gen_callee_0042bc7c(value, 0, entry, object3);

        return entry;
      }
    }
    entry = gt_ptr_from_u32((u32) gen_callee_0042bd7c(value, object3));
    return entry;
  }
  entry = GT_LOAD_P(GenObj_t31_0042bed8_tmp2, object3->f_0);
  offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12))));
  frame.f_5c[0] = offset;
  offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0042bed8_tmp3, value2->f_10)) + (-0xc))));
  frame.f_60 = offset2;
  handle2 = &frame.f_60;
  if (offset <= offset2)
  {
    handle2 = frame.f_5c;
  }
  handle3 = GT_LOAD_P(GenObj_t31_0042bed8_tmp3, value2->f_10);
  handle = gen_callee3_00332170(entry, handle3, *handle2);
  entry2 = R8U_P(offset - offset2);
  if (handle != 0)
  {
    entry2 = handle;
  }
  if (((s32) R8U_A(entry2)) < 0)
  {
    entry2 = (void *) value2;
    if (R8U_A(value2) != R8U_A(GT_LOAD_P(void, value->f_c)))
    {
      entry = gen_callee_0035b174(value2);
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
      frame.f_60 = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0042bed8_tmp2, object3->f_0)) + (-0xc))));
      frame.f_5c[0] = offset2;
      handle2 = &frame.f_60;
      if (offset2 < offset)
      {
        handle2 = frame.f_5c;
      }
      handle3 = gen_callee2_00332170(GT_LOAD_P(u8, entry->f_10), GT_LOAD_P(GenObj_t31_0042bed8_tmp2, object3->f_0), *handle2);
      handle = R8U_P(offset - offset2);
      if (handle3 != 0)
      {
        handle = handle3;
      }
      if ((-1) < ((s32) R8U_A(handle)))
      {
        entry = gt_ptr_from_u32((u32) gen_callee_0042bd7c(value, object3));
        return entry;
      }
      if (entry->f_c == 0)
        goto label_1;
    }
    label_2:
    entry = gen_callee2_0042bc7c(value, entry2, entry2, object3);

  }
  else
  {
    offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) handle3) + (-0xc))));
    frame.f_5c[0] = offset;
    offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12))));
    frame.f_60 = offset2;
    handle2 = &frame.f_60;
    if (offset <= offset2)
    {
      handle2 = frame.f_5c;
    }
    entry2 = gen_callee4_00332170(GT_LOAD_P(GenObj_t31_0042bed8_tmp3, value2->f_10), entry, *handle2);
    entry = R8U_P(offset - offset2);
    if (entry2 != 0)
    {
      entry = (void *) entry2;
    }
    if ((-1) < ((s32) R8U_A(entry)))
    {
      return (void *) value2;
    }
    if (R8U_A(GT_LOAD_P(GenObj_t31_0042bed8_tmp2, value->f_10)) != R8U_A(value2))
    {
      entry2 = gen_callee_0035b100(value2);
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0042bed8_tmp2, object3->f_0)) + (-0xc))));
      frame.f_60 = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry2->f_10)) + (-0xc))));
      frame.f_5c[0] = offset2;
      handle2 = &frame.f_60;
      if (offset2 < offset)
      {
        handle2 = frame.f_5c;
      }
      handle = gen_callee3_00332170(GT_LOAD_P(GenObj_t31_0042bed8_tmp2, object3->f_0), GT_LOAD_P(u8, entry2->f_10), *handle2);
      entry = R8U_P(offset - offset2);
      if (handle != 0)
      {
        entry = handle;
      }
      if ((-1) < ((s32) R8U_A(entry)))
      {
        entry = gt_ptr_from_u32((u32) gen_callee_0042bd7c(value, object3));
        return entry;
      }
      if (value2->f_c != 0)
        goto label_2;
    }
    entry = gen_callee_0042bc7c(value, 0, value2, object3);
  }
  return entry;
}
