/* GT PSP EBOOT 0x00394400 - leaf helper */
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

void gen_sg2_c6_00394400(GenObj_sg2_c6_arg0_a31912 *object)
{
  GenFrame_00394400 frame;
  s32 offset;
  GenObj_sg2_c6_00394400_ptr *entry;
  u32 *cursor;
  u32 *handle;
  u32 *handle2;
  handle2 = ((void *) object) + 0x14;
  GT_STORE_P(object->f_0 , gen_tbl_004bbc50);
  cursor = ((void *) object) + 0x24;
  if (handle2 != 0)
  {
    while (handle = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) + (-8)), cursor != handle2)
    {
      entry = (GenObj_sg2_c6_00394400_ptr *)(__INTPTR_TYPE__) cursor[-1];
      cursor = handle;
      if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(GenVfn_00394400_1, GT_LOAD_P(GenVt_00394400_ptr, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_00394400_1, GT_LOAD_P(GenVt_00394400_ptr, entry->f_0)->f_c)(entry);
        }
      }
    }

  }
  if (((void *) object) != ((u32 *) 0xfffffff4))
  {
    while (handle2 != (((void *) object) + 0xc))
    {
      entry = (GenObj_sg2_c6_00394400_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + (-4));
      handle2 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + (-4));
      cursor = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, entry->f_0_ptr1)) + (-0xc));
      if ((cursor != gen_arru32_00571298) && ((offset = gen_callee_311373_0035c804((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, entry->f_0_ptr1)) + (-4)), 0xffffffff), offset < 1)))
      {
        gen_callee_42d816_0038f554(cursor, frame.f_30);
      }
    }

  }
  GT_STORE_P(object->f_0 , gen_tbl_004bbb70);
  gen_callee_b738e8_00360654(object);
  return;
}
