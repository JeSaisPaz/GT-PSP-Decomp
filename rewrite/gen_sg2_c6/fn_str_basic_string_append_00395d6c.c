/* GT PSP EBOOT 0x00395d6c - leaf helper */
#include "gen_sg2_c6.h"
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

s32 *fn_str_basic_string_append_00395d6c(s32 *object, u32 value2, s8 value3)
{
  u32 state;
  u8 *cursor;
  u8 *cursor2;
  void *handle;
  if (value2 != 0)
  {
    cursor2 = (u8 *)(__INTPTR_TYPE__) (*object);
    cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor2 + (-0xc))));
    if (((u32) (0x3ffffffcU - ((s32)(__INTPTR_TYPE__) cursor))) < value2)
    {
      state = gen_callee_04a866_00356ddc(gen_str_0049bfb4);
    }
    else
    {
      state = *((u32 *) (cursor2 + (-8)));
    }
    handle = value2 + cursor;
    if ((state < ((u32)(__INTPTR_TYPE__) handle)) || (0 < (*((s32 *) (cursor2 + (-4))))))
    {
      gen_callee_d41583_003911fc(object, (u32)(__INTPTR_TYPE__) handle);
      cursor2 = (u8 *)(__INTPTR_TYPE__) (*object);
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor2 + (-0xc))));
    }
    else
    {
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor2 + (-0xc))));
    }
    if (value2 == 1)
    {
      *((s8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor2) + ((u32)(__INTPTR_TYPE__) cursor))) = value3;
    }
    else
    {
      gen_callee_65709b_00332018((s8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor2) + ((u32)(__INTPTR_TYPE__) cursor)), (s32) value3, value2);
    }
    cursor = (u8 *)(__INTPTR_TYPE__) (*object);
    *((u32 *) (cursor + (-4))) = 0;
    *((u32 *) (cursor + (-0xc))) = (u32)(__INTPTR_TYPE__) handle;
    *((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) + ((u32)(__INTPTR_TYPE__) handle))) = gen_u8_004bb760;
  }
  return object;
}
