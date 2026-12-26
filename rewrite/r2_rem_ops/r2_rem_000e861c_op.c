/* GT PSP EBOOT 0x000e861c - leaf helper */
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

void r2_rem_000e861c_op(u32 value, u32 value2, GenObj_rem_arg2_db634d *value3)
{
  s8 *handle;
  u32 *handle2;
  GenObj_rem_000e861c_tmp *entry;
  s32 offset;
  s32 *handle3;
  (void) value;
  handle3 = ((void *) value3) + 0x4e8;
  while ((*handle3) != 0)
  {
    if (value3->f_4e8 == 4)
      goto label_1;
    gen_callee_1bd57e_0032a2b8(500);
  }

  *handle3 = 2;
  label_1:
  handle = (void *) GT_LOAD_FN(GenVfn_000e861c_1, GT_LOAD_P(GenVt_000e861c_obj1, ((GenObj_rem_000e861c_obj1 *) GT_LOAD_P(void, value3->f_538))->f_0)->f_74)(GT_LOAD_P(void, value3->f_538), value2);

  offset = value3->f_4ec;
  if (offset != value3->f_4f0)
  {
    entry = ((void *) value3) + ((offset * 0x28));
    if (((void *) handle) == GT_LOAD_P(void, entry->f_4_ptr))
    {
      entry->f_4 = 0;
    }
    else
    {
      do
      {
        offset = GenSrem(offset + 1, 4);
        entry = ((void *) value3) + ((offset * 0x28));
        if (value3->f_4f0 == offset)
          goto label_2;
      }
      while (((void *) handle) != GT_LOAD_P(void, entry->f_4_ptr));
      entry->f_4 = 0;
    }
  }
  label_2:
  if (handle != 0)
  {
    offset = (s32) (*handle);
    if (((-1) < offset) && (offset < 4))
    {
      if (GT_LOAD_FN(GenVfn_000e861c_2, value3->f_b8) != 0)
      {
        GT_LOAD_FN(GenVfn_000e861c_2, value3->f_b8)(offset, value3->f_bc);
      }
      gen_callee_a875ed_003304e0(((void *) value3) + 0xc4);
      *((u16 *) (((GenObj_rem_GenObjNest_000e861c_1 *)(void *)(((u8 *)(GT_LOAD_P(GenObj_rem_GenObjNest_000e861c_1, value3->f_11c))) + ((((*handle) * 2) * 4)))))) = 0xffff;
      GT_LOAD_P(GenObj_rem_GenObjNest_000e861c_1, value3->f_11c)->f_1a = 0;
      gen_callee_bdf83c_0033057c(((void *) value3) + 0xc4);
      handle2 = gen_callee_636d41_000eae98(value3->f_118, (s32) (*handle));
      *handle2 = 0;
    }
  }

  if ((*handle3) == 2)
  {
    *handle3 = 0;
  }
  return;
}
