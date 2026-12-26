/* GT PSP EBOOT 0x00430c58 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_00430c58_tmp2 *r8u_t31_00430c58(GenObj_t31_arg0_c8224f *value, GenObj_t31_arg1_afcb5d *value2, GenObj_t31_arg2_f1533f *object3)
{
  GenFrame_00430c58 frame;
  GenObj_t31_00430c58_tmp *entry;
  GenObj_t31_00430c58_tmp2 *entry2;
  void *handle;
  void *handle2;
  u32 *handle3;
  u32 offset;
  u32 offset2;
  u32 offset3;
  if ((R8U_A((void *) value) + 4) == R8U_A(value2))
  {
    if (value->f_14 != 0)
    {
      entry2 = (void *) GT_LOAD_P(void, value->f_10_ptr);
      if (entry2->f_14 < ((u32) object3->f_4))
      {
        label_1:
        entry2 = gen_callee2_00430990(value, 0, value->f_10, object3);

        return entry2;
      }
      if (entry2->f_14 <= ((u32) object3->f_4))
      {
        offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, entry2->f_10)) + (-0xc))));
        frame.f_60 = offset;
        offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0)) + (-0xc))));
        frame.f_5c[0] = offset2;
        handle3 = frame.f_5c;
        if (offset <= offset2)
        {
          handle3 = &frame.f_60;
        }
        entry = gen_callee4_00332170(GT_LOAD_P(GenObj_t31_00430c58_tmp, entry2->f_10), GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0), *handle3);
        entry2 = R8U_P(offset - offset2);
        if (entry != 0)
        {
          entry2 = (void *) entry;
        }
        if (((s32) R8U_A(entry2)) < 0)
          goto label_1;
      }
    }
    entry2 = gt_ptr_from_u32((u32) gen_callee_00430abc(value, object3));
    return entry2;
  }
  offset2 = object3->f_4;
  offset = value2->f_14;
  if (offset <= offset2)
  {
    if (offset2 <= offset)
    {
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0)) + (-0xc))));
      frame.f_5c[0] = offset;
      offset3 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, value2->f_10)) + (-0xc))));
      frame.f_60 = offset3;
      handle3 = frame.f_5c;
      if (offset3 < offset)
      {
        handle3 = &frame.f_60;
      }
      entry = gen_callee4_00332170(GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0), GT_LOAD_P(GenObj_t31_00430c58_tmp, value2->f_10), *handle3);
      entry2 = R8U_P(offset - offset3);
      if (entry != 0)
      {
        entry2 = (void *) entry;
      }
      if (((s32) R8U_A(entry2)) < 0)
      {
        entry2 = GT_LOAD_P(GenObj_t31_00430c58_tmp2, value->f_c);
        goto label_2;
      }
      offset = value2->f_14;
    }
    if (offset < offset2)
    {
      entry2 = (void *) GT_LOAD_P(void, value->f_10_ptr);
    }
    else
    {
      if (offset2 < offset)
      {
        return (void *) value2;
      }
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, value2->f_10)) + (-0xc))));
      frame.f_5c[0] = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0)) + (-0xc))));
      frame.f_60 = offset2;
      handle3 = frame.f_5c;
      if (offset2 < offset)
      {
        handle3 = &frame.f_60;
      }
      entry = gen_callee4_00332170(GT_LOAD_P(GenObj_t31_00430c58_tmp, value2->f_10), GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0), *handle3);
      entry2 = R8U_P(offset - offset2);
      if (entry != 0)
      {
        entry2 = (void *) entry;
      }
      if ((-1) < ((s32) R8U_A(entry2)))
      {
        return (void *) value2;
      }
      entry2 = (void *) GT_LOAD_P(void, value->f_10_ptr);
    }
    if (R8U_A(entry2) != R8U_A(value2))
    {
      entry = gen_callee_0035b100(value2);
      if (((u32) object3->f_4) < entry->f_14)
      {
        entry2 = GT_LOAD_P(GenObj_t31_00430c58_tmp2, value2->f_c);
      }
      else
      {
        if (entry->f_14 < ((u32) object3->f_4))
        {
          label_3:
          entry2 = gt_ptr_from_u32((u32) gen_callee_00430abc(value, object3));

          return entry2;
        }
        offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0)) + (-0xc))));
        frame.f_60 = offset;
        offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, entry->f_10)) + (-0xc))));
        frame.f_5c[0] = offset2;
        handle3 = frame.f_5c;
        if (offset <= offset2)
        {
          handle3 = &frame.f_60;
        }
        handle = gen_callee3_00332170(GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0), GT_LOAD_P(u8, entry->f_10), *handle3);
        entry2 = R8U_P(offset - offset2);
        if (handle != 0)
        {
          entry2 = handle;
        }
        if ((-1) < ((s32) R8U_A(entry2)))
          goto label_3;
        entry2 = GT_LOAD_P(GenObj_t31_00430c58_tmp2, value2->f_c);
      }
      if (entry2 != 0)
        goto label_4;
    }
    entry2 = gen_callee_00430990(value, 0, value2, object3);
    return entry2;
  }
  entry2 = GT_LOAD_P(GenObj_t31_00430c58_tmp2, value->f_c);
  label_2:
  entry = (void *) value2;

  if (R8U_A(value2) != R8U_A(entry2))
  {
    entry2 = gen_callee3_0035b174(value2, value2);
    if (entry2->f_14 < ((u32) object3->f_4))
    {
      handle = GT_LOAD_P(void, entry2->f_c);
    }
    else
    {
      if (((u32) object3->f_4) < entry2->f_14)
      {
        label_5:
        entry2 = gt_ptr_from_u32((u32) gen_callee_00430abc(value, object3));

        return entry2;
      }
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, entry2->f_10)) + (-0xc))));
      frame.f_60 = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0)) + (-0xc))));
      frame.f_5c[0] = offset2;
      handle3 = frame.f_5c;
      if (offset <= offset2)
      {
        handle3 = &frame.f_60;
      }
      handle2 = gen_callee4_00332170(GT_LOAD_P(GenObj_t31_00430c58_tmp, entry2->f_10), GT_LOAD_P(GenObj_t31_00430c58_tmp, object3->f_0), *handle3);
      handle = R8U_P(offset - offset2);
      if (handle2 != 0)
      {
        handle = handle2;
      }
      if ((-1) < ((s32) R8U_A(handle)))
        goto label_5;
      handle = GT_LOAD_P(void, entry2->f_c);
    }
    if (handle == 0)
    {
      entry2 = gen_callee_00430990(value, 0, entry2, object3);
      return entry2;
    }
  }
  label_4:
  entry2 = gen_callee3_00430990(value, entry, entry, object3);

  return entry2;
}
