/* GT PSP EBOOT 0x000770dc - leaf helper */
#include "gen_sg2_b4.h"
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

void gen_sg2_b4_000770dc(GenObj_sg2_b4_arg0_24116f *object)
{
  s32 offset;
  GenObj_sg2_b4_000770dc_ptr *entry;
  u32 *handle;
  if (((void *) GT_LOAD_P(void, object->f_4_ptr)) == 0)
  {
    entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
  }
  else
  {
    GT_LOAD_FN(GenVfn_000770dc_1, GT_LOAD_P(GenVt_000770dc_obj1, ((GenObj_sg2_b4_000770dc_obj1 *) ((void *) GT_LOAD_P(void, object->f_4_ptr)))->f_0)->f_18)(((GenObj_sg2_b4_000770dc_obj1 *) ((void *) GT_LOAD_P(void, object->f_4_ptr))));
    if (((void *) GT_LOAD_P(void, object->f_4_ptr)) == 0)
    {
      object->f_4 = 0;
    }
    else
    {
      GT_LOAD_FN(GenVfn_000770dc_1, GT_LOAD_P(GenVt_000770dc_obj1, ((GenObj_sg2_b4_000770dc_obj1 *) ((void *) GT_LOAD_P(void, object->f_4_ptr)))->f_0)->f_4)(((GenObj_sg2_b4_000770dc_obj1 *) ((void *) GT_LOAD_P(void, object->f_4_ptr))));
      object->f_4 = 0;
    }
    entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
  }
  if (entry == 0)
  {
    offset = object->f_24;
  }
  else
  {
    GT_LOAD_FN(GenVfn_000770dc_1, GT_LOAD_P(GenVt_000770dc_ptr, entry->f_0)->f_6c)(entry);
    if (((void *) GT_LOAD_P(void, object->f_0_ptr)) == 0)
    {
      object->f_0 = 0;
    }
    else
    {
      GT_LOAD_FN(GenVfn_000770dc_1, GT_LOAD_P(GenVt_000770dc_obj2, ((GenObj_sg2_b4_000770dc_obj2 *) ((void *) GT_LOAD_P(void, object->f_0_ptr)))->f_0)->f_4)(((GenObj_sg2_b4_000770dc_obj2 *) ((void *) GT_LOAD_P(void, object->f_0_ptr))));
      object->f_0 = 0;
    }
    offset = object->f_24;
  }
  if ((offset << 1) < 0)
  {
    if (0 < ((s32) object->f_c))
    {
      offset = 0;
      handle = ((void *) object) + 0x2c;
      do
      {
        gen_callee_5b3c71_00077060(handle);
        offset = offset + 1;
        handle = (u32 *) (((u8 *) handle) + 56);
      }
      while (offset < ((s32) object->f_c));
    }
    object->f_14 = 0;
    object->f_10 = 0;
    object->f_c = 0;
    object->f_24 = object->f_24 & 0xbfffffff;
  }
  return;
}
