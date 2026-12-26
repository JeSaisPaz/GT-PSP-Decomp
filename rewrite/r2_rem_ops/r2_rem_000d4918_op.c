/* GT PSP EBOOT 0x000d4918 - leaf helper */
#include "r2_rem_ops.h"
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

u32 r2_rem_000d4918_op(GenObj_rem_arg0_76de17 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s32 offset;
  u32 state;
  GenObj_rem_000d4918_ptr *entry;
  u64 result;
  if (value->f_6f8 != '\0')
  {
    return 1;
  }
  offset = gen_callee_c51dfd_000d5e58(value);
  if (offset == 0)
  {
    state = value->f_700;
  }
  else
  {
    gen_callee_c9f2d7_000d2e9c(value);
    state = value->f_700;
  }
  offset = value->f_704;
  if ((state == 0) && (offset == 0))
  {
    result = gen_callee_c18918_000d5c24(value, offset, value->f_90, *((u32 *) (((u8 *) value) + 0x94)));
    offset = (s32) (((u64) result) >> 0x20);
    value->f_700_u64 = result;
    if (value2 == '\0')
    {
      return 0;
    }
    if ((value->f_94 < offset) || ((value->f_94 == offset) && (value->f_90 < ((u32) result))))
    {
      while (offset = gen_callee_fe5f67_00316844(), offset == 0)
      {
        gen_callee_1bd57e_0032a2b8(10000);
        if ((value->f_704 <= value->f_94) && ((value->f_94 != value->f_704) || (value->f_700 <= value->f_90)))
          break;
      }

    }
  }
  else
  {
    if (value->f_94 < offset)
    {
      return 0;
    }
    if ((value->f_94 == offset) && (value->f_90 < state))
    {
      return 0;
    }
  }
  gen_callee_d47e5a_000fa6bc(GT_LOAD_P(void, value->f_14_ptr));
  value->f_6c0 = 0xffffffff;
  value->f_6c4 = 0xffffffff;
  if (value->f_6f8 == '\0')
  {
    value->f_6f8 = 1;
    gen_callee_6caae8_000fa2ec(value->f_14);
    gen_callee_1b1fb8_00324c74(((void *) value) + 0x6cc);
    gen_callee_1573db_0031799c(value->f_6c8);
    value->f_6c8 = 0;
  }
  gen_callee_718465_000fa308(GT_LOAD_P(void, value->f_14_ptr));
  gen_callee_b4a87e_0015e75c(((void *) value) + 0x6a4);
  entry = (void *) GT_LOAD_P(void, value->f_6b8_ptr);
  value->f_6b4 = 0;
  value->f_6b8 = 0;
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000d4918_1, GT_LOAD_P(GenVt_000d4918_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000d4918_1, GT_LOAD_P(GenVt_000d4918_ptr, entry->f_0)->f_c)(entry);
    }
  }
  value->f_700 = 0;
  value->f_704_u32 = 0;
  value->f_64c = 0;
  value->f_650 = 0;
  return 1;
}
