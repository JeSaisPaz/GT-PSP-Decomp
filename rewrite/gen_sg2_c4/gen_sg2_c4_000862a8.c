/* GT PSP EBOOT 0x000862a8 - leaf helper */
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

void gen_sg2_c4_000862a8(GenObj_sg2_c4_arg0_c97881 *value, GenObj_sg2_c4_arg1_e4d088 *object2)
{
  GenFrame_000862a8 frame;
  GenObj_sg2_c4_000862a8_ptr *entry;
  u32 offset;
  void *handle;
  u32 result;
  void *cursor;
  void *handle2;
  void *handle3;
  void *handle4;
  if (object2 == 0)
  {
    GT_STORE_P(frame.f_30 , gen_tbl_004bf528);
    frame.f_2c = 0;
    if ((((s32) ((u32) ((value->f_44 - value->f_40) >> 2) * 0x2fa0be83u))) == 0)
    {
      gen_callee_9e3c52_003a70a0(&value->f_40, value->f_44, 0, frame.f_d4);
    }
    else
    {
      gen_callee_7b226a_fix4a91e8_003a6d9c(value, value->f_40, value->f_44);
    }
    GT_STORE_P(frame.f_30 , gen_tbl_004bdaa8);
  }
  gen_callee_457719_000c973c(value, object2);
  offset = GT_LOAD_FN(GenVfn_000862a8_1, GT_LOAD_P(GenVt_000862a8_object2, object2->f_0)->f_8)(object2);
  entry = (void *) (&value->f_40);
  handle2 = (void *) GT_LOAD_P(void, value->f_44_ptr);
  cursor = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) - entry->f_0))) >> 2);
  GT_STORE_P(frame.f_dc , gen_tbl_004bf528);
  frame.f_d8 = 0;
  if (offset < ((u32) (((s32)(__INTPTR_TYPE__) cursor) * 0x2fa0be83)))
  {
    gen_callee_7c77b3_003a6d9c(entry, (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, entry->f_0_ptr)) + (offset * 0xac)), handle2);
  }
  else
  {
    gen_callee_84ca84_003a70a0(entry, handle2, offset + (((s32)(__INTPTR_TYPE__) cursor) * (-0x2fa0be83)), frame.f_180);
  }
  handle2 = 0;
  GT_STORE_P(frame.f_dc , gen_tbl_004bdaa8);
  cursor = 0;
  while (1)
  {
    handle4 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + ((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, entry->f_0_ptr)));
    handle2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 0xac);
    handle3 = cursor + 1;
    if ((((s32) ((u32) ((value->f_44 - entry->f_0) >> 2) * 0x2fa0be83u))) <= ((u32)(__INTPTR_TYPE__) cursor))
      break;
    handle = (void *) GT_LOAD_FN(GenVfn_000862a8_2, GT_LOAD_P(GenVt_000862a8_object2, object2->f_0)->f_18)(object2, cursor);
    cursor = handle3;
    if (handle != 0)
    {
      result = GT_LOAD_FN(GenVfn_000862a8_1, GT_LOAD_P(GenVt_000862a8_object2, object2->f_0)->f_3c)(object2);
      gen_callee_4f03e4_000c99c8(handle4, handle, result);
    }
  }

  return;
}
