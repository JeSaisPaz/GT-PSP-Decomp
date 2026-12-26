/* GT PSP EBOOT 0x00086f70 - leaf helper */
#include "gen_sg2_c4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 gen_sg2_c4_00086f70(GenObj_sg2_c4_arg0_8884e8 *value, GenObj_sg2_c4_arg1_db81ab *value2)
{
  GenObj_sg2_c4_00086f70_tmp9 *entry;
  u32 word;
  u8 state;
  u8 *cursor;
  u32 state2;
  u32 state3;
  s32 word2;
  u32 state4;
  GenObj_sg2_c4_00086f70_ptr *entry2;
  s32 *handle;
  s8 state5;
  GenObj_sg2_c4_00086f70_tmp8 *entry3;
  GenObj_sg2_c4_00086f70_tmp9 *entry4;
  void *handle2;
  if (value2->f_12 == '\0')
  {
    label_1:
    word = 0;

  }
  else
  {
    entry4 = GT_LOAD_P(GenObj_sg2_c4_00086f70_tmp9, value->f_d70);
    if (((s32) (((u32)(__INTPTR_TYPE__) entry4))) < 1)
    {
      label_2:
      if (((s32) (((u32)(__INTPTR_TYPE__) entry4))) < 0x14)
      {
				entry3 = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32(gt_u32_from_ptr((void *) value) + (u32) (((s32)(__INTPTR_TYPE__) entry4) * 4) + 0xd20)));
        handle2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry3) << 3);
        cursor = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry3) << 5);
        GT_STORE_P(value->f_d70_ptr2 , ((void *) entry4) + 1);
      }
      else
      {
        entry3 = GT_LOAD_P(GenObj_sg2_c4_00086f70_tmp8, value->f_d6c);
        state4 = value2->f_24;
        handle2 = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry3) * 8);
        cursor = (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry3) * 0x20);
        entry4 = ((void *) value) + (((s32)(__INTPTR_TYPE__) entry3) * 0xa8);
        state2 = entry4->f_20;
        state3 = entry4->f_24;
        if ((state2 == value2->f_20) && (state3 == state4))
        {
          return 0;
        }
        state = '\0';
        if ((state4 < state3) || ((state4 == state3) && (value2->f_20 < state2)))
        {
          state = '\x01';
        }
        entry4 = (GenObj_sg2_c4_00086f70_tmp9 *) 0x13;
        if (value->f_1c35 == state)
          goto label_1;
        GT_STORE_P(value->f_d70 , (GenObj_sg2_c4_00086f70_tmp9 *) 0x14);
      }

      cursor = (u8 *)(__INTPTR_TYPE__) ((s32) (((u8 *) ((void *) cursor)) - ((u8 *) ((void *) handle2))));
      handle2 = entry4;
    }
    else
    {
      handle2 = 0;
      cursor = (void *) GT_LOAD_P(void, value->f_d20_ptr);
      entry3 = (void *) value;
      while (1)
      {
        cursor = gen_callee_787b7f_0008693c(((void *) value) + (((s32)(__INTPTR_TYPE__) cursor) * 0xa8), value2);
        if (cursor != 0)
          break;
        handle2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 1);
        if (entry4 == handle2)
          goto label_2;
        cursor = (void *) GT_LOAD_P(void, entry3->f_d24_ptr);
        entry3 = ((void *) entry3) + 4;
      }

      if (((u32)(__INTPTR_TYPE__) handle2) == (-1))
        goto label_2;
				entry3 = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32(gt_u32_from_ptr((void *) value) + (u32) (((s32)(__INTPTR_TYPE__) handle2) * 4) + 0xd20)));
      state4 = value2->f_24;
      entry4 = (GenObj_sg2_c4_00086f70_tmp9 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + (((s32)(__INTPTR_TYPE__) entry3) * 0xa8));
      state2 = entry4->f_20;
      state3 = entry4->f_24;
      if ((state2 == value2->f_20) && (state3 == state4))
      {
        return 0;
      }
      state = '\0';
      if ((state4 < state3) || ((state4 == state3) && (value2->f_20 < state2)))
      {
        state = '\x01';
      }
      if (value->f_1c35 == state)
      {
        return 0;
      }
      cursor = (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry3) * 0x18);
    }
    gen_callee_5e2981_00086878((GenObj_sg2_c4_arg0_8884e8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + (((s32)(__INTPTR_TYPE__) cursor) * 7)), value2);
    if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)
    {
      word = 1;
    }
    else
    {
      state = value->f_1c35;
      entry4 = (GenObj_sg2_c4_00086f70_tmp9 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) handle2) * 4) + 0xd1c);
      cursor = 0;
      entry2 = (GenObj_sg2_c4_00086f70_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + ((u32)(__INTPTR_TYPE__) entry4));
      do
      {
        word2 = entry2->f_0_s32;
        state4 = value2->f_24;
        entry = (GenObj_sg2_c4_00086f70_tmp9 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + (word2 * 0xa8));
        state3 = entry->f_24;
        state2 = entry->f_20;
        cursor = cursor + 1;
        handle = (void *) ((GenObj_sg2_c4_00086f70_tmp9 *)(__INTPTR_TYPE__) (((u32) ((s32) (((u8 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) handle2) * 4) + 0xd20)) - ((u8 *) ((void *) entry4))))) + ((s32)(__INTPTR_TYPE__) entry2)));
        state5 = '\0';
        if ((state2 == value2->f_20) && (state3 == state4))
        {
          return 1;
        }
        if (state4 < state3)
        {
          state5 = '\x01';
        }
        else
          if ((state4 == state3) && (value2->f_20 < state2))
        {
          state5 = '\x01';
        }
        word = 1;
        if (state == state5)
        {
          return 1;
        }
        GT_STORE_P(entry2->f_0_ptr3 , (void *) entry3);
        entry2 = (GenObj_sg2_c4_00086f70_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-4));
        *handle = word2;
      }
      while (handle2 != cursor);
    }
  }
  return word;
}
