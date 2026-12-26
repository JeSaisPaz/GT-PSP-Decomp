/* GT PSP EBOOT 0x000911fc - leaf helper */
#include "gen_sg2_c5.h"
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

u32 gen_sg2_c5_000911fc(GenObj_sg2_c5_arg0_15cac8 *object, void *value2)
{
  GenFrame_000911fc frame;
  u8 word;
  GenObj_sg2_c5_000911fc_tmp *entry;
  void *handle;
  void *handle2;
  u32 result;
  void *handle3;
  GenObj_sg2_c5_000911fc_tmp6 *entry2;
  u8 *handle4;
  void *handle5;
  gen_callee_7f729f_00127440(value2);
  if (object->f_18 != '\0')
  {
    return 0;
  }
  entry = gen_callee_58ef51_00090b60(object->f_0);
  handle = (void *) GT_LOAD_P(void, entry->f_c_ptr);
  if ((((s32) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18))) <= ((s32) object->f_8)) || ((handle = (void *) GT_LOAD_P(void, entry->f_8_ptr), ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)) <= ((u32) (object->f_2c - object->f_28)))))
  {
    gen_callee_ef6198_00090e10(object);
    result = 0;
    goto label_1;
  }
  entry2 = GT_LOAD_P(GenObj_sg2_c5_000911fc_tmp6, object->f_1c);
  gen_callee_e5ee5e_001274b0(&frame.f_40, entry2);
  handle5 = (void *)(__INTPTR_TYPE__) ((s32) entry2->f_4);
  if (((s32)(__INTPTR_TYPE__) handle5) < (-((s32)(__INTPTR_TYPE__) handle5)))
  {
    handle2 = (void *)(__INTPTR_TYPE__) (-((s32)(__INTPTR_TYPE__) handle5));
  }
  else
  {
    handle2 = handle5;
  }
  GT_STORE_P(entry2->f_40_ptr2 , (void *) handle5);
  if (0xf < ((s32)(__INTPTR_TYPE__) handle2))
  {
    handle5 = (void *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) handle5) * 2) - ((s32) entry2->f_24));
    word = 0x1000 < ((s32)(__INTPTR_TYPE__) handle5);
    if (((s32)(__INTPTR_TYPE__) handle5) < (-0x1000))
    {
      handle5 = (void *) (-0x1000);
    }
    if (word)
    {
      handle5 = (void *) 0x1000;
    }
    GT_STORE_P(entry2->f_40_ptr2 , (void *) handle5);
  }
  frame.f_3c = (u16) entry2->f_40;
  if (((s32) object->f_24) < 1)
  {
    handle5 = gen_callee_ac293e_00090c6c(object);
    handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle5) - 1);
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x800) != 0)
    {
      gen_callee_5ec683_003a7cbc(object, &frame.f_40);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x1000) != 0)
    {
      gen_callee_5ec683_003a7cbc(object, &frame.f_3f);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 8) != 0)
    {
      gen_callee_358f50_003a7cf4(object, &frame.f_3e);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 2) != 0)
    {
      gen_callee_7418e7_003a7d2c(object, &frame.f_3c);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x10) != 0)
    {
      gen_callee_358f50_003a7cf4(object, &frame.f_3a);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x20) != 0)
    {
      gen_callee_5ec683_003a7cbc(object, &frame.f_39);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 1) != 0)
    {
      gen_callee_7418e7_003a7d2c(object, frame.f_38);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 4) != 0)
    {
      gen_callee_7418e7_003a7d2c(object, frame.f_36);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x80) != 0)
    {
      gen_callee_7418e7_003a7d2c(object, frame.f_34);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x40) != 0)
    {
      gen_callee_7418e7_003a7d2c(object, frame.f_32);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x2000) != 0)
    {
      gen_callee_5ec683_003a7cbc(object, frame.f_2c);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x100) != 0)
    {
      gen_callee_7418e7_003a7d2c(object, frame.f_30);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x200) != 0)
    {
      gen_callee_358f50_003a7cf4(object, &frame.f_2e);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x400) != 0)
    {
      gen_callee_358f50_003a7cf4(object, &frame.f_2d);
    }
    if ((((u32)(__INTPTR_TYPE__) handle) & 0x4000) != 0)
    {
      handle5 = gen_callee_ac293e_00090c6c(object);
      handle3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle5) + (-1));
      entry2 = 0;
      frame.f_3d = (u8)(__INTPTR_TYPE__) handle3;
      if (0 < ((s32) (((u32)(__INTPTR_TYPE__) handle3))))
      {
        handle4 = frame.f_2a;
        do
        {
          entry2 = ((void *) entry2) + 1;
          gen_callee_358f50_003a7cf4(object, handle4);
          handle4 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + 1);
        }
        while (entry2 != handle3);
        if (9 < ((s32) (((u32)(__INTPTR_TYPE__) handle3))))
          goto label_2;
      }
      handle4 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_2a) + ((u32)(__INTPTR_TYPE__) entry2));
      do
      {
        entry2 = ((void *) entry2) + 1;
        *handle4 = 0;
        handle4 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + 1);
      }
      while (entry2 != ((void *) 10));
    }
    label_2:
    result = gen_callee_58a73c_00090c6c(object);

    object->f_24 = result;
  }
  gen_callee_f589a0_001274b0(value2, &frame.f_40);
  result = 1;
  label_1:
  handle3 = GT_LOAD_P(GenObj_sg2_c5_000911fc_tmp6, object->f_1c);

  object->f_24 = object->f_24 + (-1);
  object->f_8 = object->f_8 + 1;
  gen_callee_b18171_001274b0((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 0x20), handle3);
  gen_callee_b18171_001274b0(handle3, value2);
  handle = (void *) GT_LOAD_P(void, entry->f_c_ptr);
  if (((s32) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18))) <= ((s32) object->f_8))
  {
    gen_callee_ef6198_00090e10(object);
  }
  return result;
}
