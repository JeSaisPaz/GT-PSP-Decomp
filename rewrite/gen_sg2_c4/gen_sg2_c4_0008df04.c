/* GT PSP EBOOT 0x0008df04 - leaf helper */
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

u32 gen_sg2_c4_0008df04(GenObj_sg2_c4_arg0_464273 *object)
{
  GenFrame_0008df04 frame;
  s32 state;
  u32 result;
  u32 result2;
  GenObj_sg2_c4_0008df04_ptr *entry;
  u32 result3;
  u32 *handle;
  s32 offset;
  result2 = 0;
  if (object->f_0 != 0)
  {
    state = gen_callee_baa4c8_000f4bac(object->f_94, 0, 0);
    entry = ((void *) object) + 8;
    gen_callee_f0731d_0008b53c(entry, object->f_0, object->f_4);
    if (((s8) object->f_10) == '\0')
    {
      gen_callee_0e9784_0008bbf8(entry, object->f_8c, object->f_90, object->f_94, object->f_98, object->f_9c, state, 0xffffffff);
    }
    else
    {
      gen_callee_0e9784_0008bbf8(entry, object->f_8c, object->f_90, object->f_94, object->f_98, object->f_9c, state, 0);
    }
    offset = (s32) ((u8 *) __builtin_alloca(((state * 4) + 0x1eU) & 0xfffffff0) - (u8 *) frame.f_40);
    handle = (u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) frame.f_40) + offset);
    gen_callee_baa4c8_000f4bac(object->f_94, ((s32)(__INTPTR_TYPE__) frame.f_40) + offset, state);
    if (state < 1)
    {
      entry = (void *) GT_LOAD_P(void, object->f_94_ptr);
    }
    else
    {
      offset = 0;
      do
      {
        result3 = *handle;
        result2 = gen_callee_92466d_0008cc5c(entry, offset);
        result = gen_callee_9a7ca8_0008cb20(entry, offset);
        offset = offset + 1;
        gen_callee_daa90c_00092040(result3, result2, result);
        handle = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 4);
      }
      while (state != offset);
      entry = (void *) GT_LOAD_P(void, object->f_94_ptr);
    }
    GT_LOAD_FN(GenVfn_0008df04_1, GT_LOAD_P(GenVt_0008df04_ptr, entry->f_0)->f_1c)(entry);
    object->f_a0 = 1;
    gen_callee_616a72_0008d0b8(((void *) object) + 0x14);
    result2 = 1;
  }
  return result2;
}
