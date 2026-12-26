/* GT PSP EBOOT 0x00462dac - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00462dac(u32 value, GenObj_t31_arg1_35ab50 *object2, GenObj_t31_arg2_0e7f65 *value3, s8 value4, void *value5)
{
  GenFrame_00462dac frame;
  void *handle;
  GenObj_t31_00462dac_ptr *entry;
  u8 word;
  u32 state;
  u8 *cursor;
  u8 *handle2;
  GenObj_t31_00462dac_ptr4 *entry2;
  GenObj_t31_00462dac_tmp3 *entry3;
  u32 result;
  GenObj_t31_00462dac_ptr5 *entry4;
  u8 *handle3;
  frame.f_58 = (s32) value4;
  entry4 = GT_LOAD_P(GenObj_t31_00462dac_ptr5, object2->f_0);
  frame.f_60 = (u32) object2->f_4;
  frame.f_5c = value;
  handle = gen_callee2_003582b0(gen_arrs32_00573484);
  frame.f_50 = 0;
  entry2 = (GenObj_t31_00462dac_ptr4 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_00462dac_ptr4, value3->f_6c)->f_c + (R8U_A(handle) * 4)));
  entry3 = GT_LOAD_P(GenObj_t31_00462dac_tmp3, entry2->f_0);
  frame.f_4c = 0;
  if (entry3 == 0)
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
    gen_callee2_003582f8(GT_LOAD_P(GenObj_t31_00462dac_ptr4, value3->f_6c), entry, handle);
    entry3 = GT_LOAD_P(GenObj_t31_00462dac_tmp3, entry2->f_0);
  }
  result = value3->f_c;
  handle3 = frame.f_a0;
  if (R8U_A(value5) < (-R8U_A(value5)))
  {
    handle = R8U_P(-R8U_A(value5));
  }
  else
  {
    handle = value5;
  }
  GT_STORE_P(frame.f_70[0] , R8U_P(gen_callee_00457784(frame.f_8c, handle, &entry3->f_26, result, 0)));
  cursor = R8U_P(R8U_A((void *) frame.f_8c) + (-R8U_A(GT_LOAD_P(void, frame.f_70[0]))));
  if (entry3->f_10 != '\0')
  {
    handle = R8U_P((R8U_A(__builtin_alloca(((R8U_A(GT_LOAD_P(void, frame.f_70[0])) * 2) + 0x20U) & 0xfffffff0)) - R8U_A(frame.f_a0)));
    handle3 = R8U_P(R8U_A(frame.f_a0) + R8U_A(handle));
    cursor = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A(frame.f_a0) + R8U_A(handle)))) + 2);
    gen_callee_00455e34(frame.f_5c, entry3->f_8, entry3->f_c, (s32) entry3->f_25, value3, cursor, R8U_P(R8U_A((void *) frame.f_8c) + (-R8U_A(GT_LOAD_P(void, frame.f_70[0])))), frame.f_70);
  }
  state = result & 0x4a;
  handle = GT_LOAD_P(void, frame.f_70[0]);
  if ((state == 0x40) || (state == 8))
  {
    if (state == 0x40)
    {
      if ((result & 0x200) != 0)
      {
        if (value5 == 0)
        {
          entry3 = (void *) GT_LOAD_P(void, value3->f_8_ptr);
          goto label_1;
        }
        cursor = R8U_P(R8U_A((void *) cursor) + (-1));
        handle = R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 1);
        *cursor = entry3->f_2a;
        GT_STORE_P(frame.f_70[0] , handle);
      }
      goto label_2;
    }
    if ((result & 0x200) == 0)
      goto label_2;
    if (value5 != 0)
    {
      cursor[-1] = *((u8 *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) (&entry3->f_26)) - (((s32) (result << 0x11)) >> 0x1f)))) + 2)));
      handle = R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 2);
      cursor = R8U_P(R8U_A((void *) cursor) + (-2));
      GT_STORE_P(frame.f_70[0] , handle);
      *cursor = entry3->f_2a;
      goto label_2;
    }
    entry3 = (void *) GT_LOAD_P(void, value3->f_8_ptr);
    label_1:
    handle2 = cursor;

    if (R8U_A(handle) < R8U_A(entry3))
    {
      label_3:
      handle = R8U_P((R8U_A(__builtin_alloca((R8U_A((void *) entry3) + 0x1e) & 0xfffffff0)) - R8U_A(handle3)));

      cursor = R8U_P(R8U_A(handle3) + R8U_A(handle));
      gen_callee_0045b858(frame.f_5c, frame.f_58, entry3, value3, R8U_P(R8U_A((void *) handle) + ((s32) R8U_A(handle3))), handle2, frame.f_70);
      handle = GT_LOAD_P(void, frame.f_70[0]);
    }
  }
  else
  {
    if (R8U_A(value5) < 1)
    {
      if (value5 != 0)
      {
        cursor = R8U_P(R8U_A((void *) cursor) + (-1));
        *cursor = entry3->f_26;
        handle = R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 1);
        GT_STORE_P(frame.f_70[0] , R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 1));
      }
      label_2:
      entry3 = (void *) GT_LOAD_P(void, value3->f_8_ptr);

      goto label_1;
    }
    if ((result & 0x800) == 0)
    {
      goto label_2;
    }
    cursor = R8U_P(R8U_A((void *) cursor) + (-1));
    *cursor = entry3->f_27;
    GT_STORE_P(frame.f_70[0] , R8U_P(R8U_A(GT_LOAD_P(void, frame.f_70[0])) + 1));
    entry3 = (void *) GT_LOAD_P(void, value3->f_8_ptr);
    handle2 = cursor;
    handle = GT_LOAD_P(void, frame.f_70[0]);
    if (R8U_A(GT_LOAD_P(void, frame.f_70[0])) < R8U_A(entry3))
      goto label_3;
  }
  value3->f_8 = 0;
  if (frame.f_60 == 0)
  {
    entry3 = R8U_P(GT_LOAD_FN(GenVfn_00462dac_1, GT_LOAD_P(GenVt_00462dac_ptr5, entry4->f_0)->f_30)(entry4, cursor, handle));
    word = 1;
    if (R8U_A(handle) != R8U_A(entry3))
      goto label_4;
  }
  word = (u8) frame.f_60;
  label_4:
  frame.f_68 = (((u32) (((u32) ((((u32) frame.f_68) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);

  return (((u64) frame.f_68) << 32) | ((u32) R8U_A(entry4));
}
