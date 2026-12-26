/* GT PSP EBOOT 0x000835cc - leaf helper */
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

void gen_sg2_b4_000835cc(GenObj_sg2_b4_arg0_bf6d76 *object)
{
  s32 offset;
  GenObj_sg2_b4_000835cc_ptr *entry;
  if (((void *) GT_LOAD_P(void, object->f_0)) == 0)
  {
    entry = GT_LOAD_P(GenObj_sg2_b4_000835cc_ptr, object->f_4);
  }
  else
  {
    GT_LOAD_FN(GenVfn_000835cc_1, GT_LOAD_P(GenVt_000835cc_obj1, ((GenObj_sg2_b4_000835cc_obj1 *) ((void *) GT_LOAD_P(void, object->f_0)))->f_0)->f_8)(((GenObj_sg2_b4_000835cc_obj1 *) ((void *) GT_LOAD_P(void, object->f_0))));
    entry = GT_LOAD_P(GenObj_sg2_b4_000835cc_ptr, object->f_4);
  }
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000835cc_2, GT_LOAD_P(GenVt_000835cc_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000835cc_2, GT_LOAD_P(GenVt_000835cc_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }
  return;
}
