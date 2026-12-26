/* GT PSP EBOOT 0x00463154 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00463154(u32 value, GenObj_t31_arg1_e245f9 *object2, GenObj_t31_arg2_d0e262 *value3, s8 value4, s8 value5)
{
  GenFrame_00463154 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s8 word;
  u32 result;
  u64 pair;
  void *handle;
  GenObj_t31_00463154_ptr *entry;
  u8 word2;
  s8 word3;
  GenObj_t31_00463154_tmp3 *entry2;
  u8 *handle2;
  GenObj_t31_00463154_ptr3 *entry3;
  frame.f_70 = object2->f_4;
  GT_STORE_P(frame.f_74 , GT_LOAD_P(void, object2->f_0));
  frame.f_48 = value;
  if ((value3->f_c & 1) == 0)
  {
    pair = gen_callee2_00462dac(value, &frame.f_74, value3, (s32) value4, value5);
    result = (u32) pair;
    word2 = (u8) (pair >> 0x20);
    frame.f_88 = (((u32) (((u32) ((((u32) frame.f_88) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word2) & 255);
    return (((u64) frame.f_88) << 32) | ((u32) result);
  }
  handle = gen_callee2_003582b0(gen_arrs32_00573484);
  GT_STORE_P(frame.f_4c , (void *) (&value3->f_6c));
  entry3 = (GenObj_t31_00463154_ptr3 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_00463154_ptr3, value3->f_6c)->f_c + (R8U_A(handle) * 4)));
  entry2 = GT_LOAD_P(GenObj_t31_00463154_tmp3, entry3->f_0);
  if (entry2 == 0)
  {
    GT_STORE_P(frame.f_50 , 0);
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
    GT_STORE_P(frame.f_50 , entry);
    gen_callee_004621c4(entry, GT_LOAD_P(GenObj_t31_00463154_ptr3, frame.f_4c));
    gen_callee3_003582f8(GT_LOAD_P(GenObj_t31_00463154_tmp3, GT_LOAD_P(GenObj_t31_00463154_ptr3, frame.f_4c)->f_0), entry, handle);
    entry2 = GT_LOAD_P(GenObj_t31_00463154_tmp3, entry3->f_0);
  }
  if (value5 == '\0')
  {
    frame.f_90[0] = entry2->f_20;
    handle = (void *) GT_LOAD_P(void, value3->f_8_ptr);
    handle2 = GT_LOAD_P(void, entry2->f_1c);
    if (frame.f_90[0] < R8U_A(handle))
      goto label_1;
  }
  else
  {
    frame.f_90[0] = entry2->f_18;
    handle = (void *) GT_LOAD_P(void, value3->f_8_ptr);
    handle2 = GT_LOAD_P(void, entry2->f_14);
    if (frame.f_90[0] < R8U_A(handle))
    {
      label_1:
      entry2 = R8U_P(((u8 *) __builtin_alloca((R8U_A((void *) handle) + 0x1eU) & 0xfffffff0) - (u8 *) frame.f_90));

      gen_callee2_0045b858(frame.f_48, (s32) value4, handle, value3, R8U_P(R8U_A((void *) entry2) + ((s32) R8U_A(frame.f_90))), handle2, frame.f_90);
      handle2 = (u8 *) R8U_P(R8U_P(R8U_A((void *) entry2) + ((s32) R8U_A(frame.f_90))));
    }
  }
  word = frame.f_70;
  entry3 = (void *) GT_LOAD_P(GenObj_t31_00463154_tmp3, frame.f_74);
  handle = R8U_P(frame.f_90[0]);
  value3->f_8 = 0;
  if (frame.f_70 == '\0')
  {
    entry2 = R8U_P(GT_LOAD_FN(R8U_Fp, GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_00463154_tmp3, frame.f_74)->f_0)->f_30)(GT_LOAD_P(GenObj_t31_00463154_tmp3, frame.f_74), handle2, frame.f_90[0]));
    word3 = '\x01';
    if (R8U_A(handle) != R8U_A(entry2))
      goto label_2;
  }
  word3 = word;
  label_2:
  frame.f_88 = (((u32) (((u32) ((((u32) frame.f_88) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word3) & 255);

  return (((u64) frame.f_88) << 32) | ((u32) R8U_A(entry3));
}
