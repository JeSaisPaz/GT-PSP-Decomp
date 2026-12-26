/* GT PSP EBOOT 0x004637d4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_004637d4(u32 value, GenObj_t31_arg1_34de2e *object2, GenObj_t31_arg2_0171f3 *value3, s8 value4, void *value5, s32 value6)
{
  GenFrame_004637d4 frame;
  void *handle;
  GenObj_t31_004637d4_ptr *entry;
  u8 word;
  u32 state;
  s32 result;
  u8 *cursor;
  GenObj_t31_004637d4_tmp4 *entry2;
  GenObj_t31_004637d4_ptr3 *entry3;
  u32 result2;
  u8 *cursor2;
  u8 *handle2;
  frame.f_54 = (s32) value4;
  GT_STORE_P(frame.f_5c , GT_LOAD_P(void, object2->f_0));
  frame.f_60 = (u32) object2->f_4;
  frame.f_58 = value;
  handle = gen_callee2_003582b0(gen_arrs32_00573484);
  frame.f_50 = 0;
  entry3 = (GenObj_t31_004637d4_ptr3 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_004637d4_ptr3, value3->f_6c)->f_c + (R8U_A(handle) * 4)));
  entry2 = GT_LOAD_P(GenObj_t31_004637d4_tmp4, entry3->f_0);
  frame.f_4c = 0;
  if (entry2 == 0)
  {
    entry = gen_callee_0035e344(0x68);
    GT_STORE_P(entry->f_0 , gen_tbl_004d7ad8);
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry->f_c = 0;
    entry->f_10 = 0;
    entry->f_14 = 0;
    entry->f_18 = 0;
    entry->f_1c = 0;
    entry->f_20 = 0;
    entry->f_24 = 0;
    entry->f_25 = 0;
    entry->f_64 = 0;
    gen_callee_004621c4(entry, &value3->f_6c);
    gen_callee2_003582f8(GT_LOAD_P(GenObj_t31_004637d4_ptr3, value3->f_6c), entry, handle);
    entry2 = GT_LOAD_P(GenObj_t31_004637d4_tmp4, entry3->f_0);
  }
  handle2 = frame.f_b0;
  cursor2 = (u8 *) R8U_P(R8U_P(R8U_A((void *) entry2) + 0x26));
  result2 = value3->f_c;
  handle = value5;
  result = value6;
  if (value6 < 0)
  {
    handle = R8U_P(-R8U_A(value5));
    result = (-((u32) (handle != 0))) - value6;
  }
  GT_STORE_P(frame.f_70[0] , R8U_P(gen_callee_00457850(frame.f_88, frame.f_88, handle, result, cursor2, result2, 0)));
  cursor = R8U_P(R8U_A((void *) frame.f_88) + (-R8U_A(GT_LOAD_P(void, frame.f_70[0]))));
  if (entry2->f_10 != '\0')
  {
    handle = R8U_P((R8U_A(__builtin_alloca(((R8U_A(GT_LOAD_P(void, frame.f_70[0])) * 2) + 0x20U) & 0xfffffff0)) - R8U_A(frame.f_b0)));
    handle2 = R8U_P(R8U_A(frame.f_b0) + R8U_A(handle));
    cursor = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A(frame.f_b0) + R8U_A(handle)))) + 2);
    gen_callee_00455e34(frame.f_58, entry2->f_8, entry2->f_c, (s32) entry2->f_25, value3, cursor, R8U_P(R8U_A((void *) frame.f_88) + (-R8U_A(GT_LOAD_P(void, frame.f_70[0])))), frame.f_70);
  }
  state = result2 & 0x4a;
  handle = GT_LOAD_P(void, frame.f_70[0]);
  if ((state == 0x40) || (state == 8))
  {
    if (state == 0x40)
    {
      if ((result2 & 0x200) != 0)
      {
        if ((value5 == 0) && (value6 == 0))
        {
          entry2 = (void *) GT_LOAD_P(void, value3->f_8_ptr);
          goto label_1;
        }
        cursor = R8U_P(R8U_A((void *) cursor) + (-1));
        handle = R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 1);
        *cursor = entry2->f_2a;
        GT_STORE_P(frame.f_70[0] , handle);
      }
      goto label_2;
    }
    if ((result2 & 0x200) == 0)
      goto label_2;
    if ((value5 != 0) || (value6 != 0))
    {
      cursor[-1] = cursor2[2 - (((s32) (result2 << 0x11)) >> 0x1f)];
      handle = R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 2);
      cursor = R8U_P(R8U_A((void *) cursor) + (-2));
      GT_STORE_P(frame.f_70[0] , handle);
      *cursor = entry2->f_2a;
      goto label_2;
    }
    entry2 = (void *) GT_LOAD_P(void, value3->f_8_ptr);
    label_1:
    cursor2 = cursor;

    if (R8U_A(handle) < R8U_A(entry2))
    {
      label_3:
      handle = R8U_P((R8U_A(__builtin_alloca((R8U_A((void *) entry2) + 0x1e) & 0xfffffff0)) - R8U_A(handle2)));

      cursor = R8U_P(R8U_A(handle2) + R8U_A(handle));
      gen_callee_0045b858(frame.f_58, frame.f_54, entry2, value3, R8U_P(R8U_A((void *) handle) + ((s32) R8U_A(handle2))), cursor2, frame.f_70);
      handle = GT_LOAD_P(void, frame.f_70[0]);
    }
  }
  else
  {
    if ((value6 < 1) && ((value6 != 0) || (value5 == 0)))
    {
      if ((value5 != 0) || (value6 != 0))
      {
        cursor = R8U_P(R8U_A((void *) cursor) + (-1));
        *cursor = *cursor2;
        handle = R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 1);
        GT_STORE_P(frame.f_70[0] , R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 1));
      }
      label_2:
      entry2 = (void *) GT_LOAD_P(void, value3->f_8_ptr);

      goto label_1;
    }
    if ((result2 & 0x800) == 0)
    {
      goto label_2;
    }
    cursor = R8U_P(R8U_A((void *) cursor) + (-1));
    *cursor = entry2->f_27;
    GT_STORE_P(frame.f_70[0] , R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 1));
    entry2 = (void *) GT_LOAD_P(void, value3->f_8_ptr);
    cursor2 = cursor;
    handle = GT_LOAD_P(void, frame.f_70[0]);
    if (R8U_A(GT_LOAD_P(void, frame.f_70[0])) < R8U_A(entry2))
      goto label_3;
  }
  value3->f_8 = 0;
  if (frame.f_60 == 0)
  {
    entry2 = R8U_P(GT_LOAD_FN(R8U_Fp, GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_004637d4_tmp4, frame.f_5c)->f_0)->f_30)(GT_LOAD_P(GenObj_t31_004637d4_tmp4, frame.f_5c), cursor, handle));
    word = 1;
    if (R8U_A(handle) != R8U_A(entry2))
      goto label_4;
  }
  word = (u8) frame.f_60;
  label_4:
  frame.f_68 = (((u32) (((u32) ((((u32) frame.f_68) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);

  return (((u64) frame.f_68) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_t31_004637d4_tmp4, frame.f_5c)));
}
