/* GT PSP EBOOT 0x00395974 - leaf helper */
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

void gen_sg2_c6_00395974(GenObj_sg2_c6_arg0_c3ebb4 *object)
{
  GenFrame_00395974 frame;
  s32 offset;
  u32 *handle;
  GenObj_sg2_c6_00395974_ptr2 *entry;
  u32 *cursor;
  u32 *handle2;
  handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, object->f_30)) + (-0xc));
  GT_STORE_P(object->f_0 , gen_tbl_004bbcf8);
  if ((handle != gen_arru32_00571298) && ((offset = gen_callee_311373_0035c804((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, object->f_30)) + (-4)), 0xffffffff), offset < 1)))
  {
    gen_callee_42d816_0038f554(handle, frame.f_2f);
  }
  handle = ((void *) object) + 0x14;
  GT_STORE_P(object->f_0 , gen_tbl_004bbd38);
  cursor = ((void *) object) + 0x24;
  if (handle != 0)
  {
    while (handle2 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) + (-8)), cursor != handle)
    {
      entry = (GenObj_sg2_c6_00395974_ptr2 *)(__INTPTR_TYPE__) cursor[-1];
      cursor = handle2;
      if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(GenVfn_00395974_1, GT_LOAD_P(GenVt_00395974_ptr2, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_00395974_1, GT_LOAD_P(GenVt_00395974_ptr2, entry->f_0)->f_c)(entry);
        }
      }
    }

  }
  if (((void *) object) != ((u32 *) 0xfffffff4))
  {
    while (handle != (((void *) object) + 0xc))
    {
      entry = (GenObj_sg2_c6_00395974_ptr2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + (-4));
      handle = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + (-4));
      cursor = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, entry->f_0_ptr1)) + (-0xc));
      if ((cursor != gen_arru32_00571298) && ((offset = gen_callee_311373_0035c804((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, entry->f_0_ptr1)) + (-4)), 0xffffffff), offset < 1)))
      {
        gen_callee_42d816_0038f554(cursor, &frame.f_30);
      }
    }

  }
  GT_STORE_P(object->f_0 , gen_tbl_004bbb70);
  gen_callee_b738e8_00360654(object);
  return;
}
