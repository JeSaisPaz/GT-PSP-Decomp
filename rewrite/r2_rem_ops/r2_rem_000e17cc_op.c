/* GT PSP EBOOT 0x000e17cc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e17cc_op(GenObj_rem_arg0_eb713a *object)
{
  void *handle;
  s32 word;
  GenObj_rem_000e17cc_ptr *entry;
  s32 offset;
  offset = 2;
  gen_callee_0032a2b8(10000);
  entry = GT_LOAD_P(GenObj_rem_000e17cc_ptr, object->f_4);
  do
  {
    if ((entry != 0) && (entry->f_521 != '\0'))
    {
      entry->f_50c = 0;
      if (entry->f_508 == 1)
      {
        do
        {
          gen_callee_0032a2b8(500);
        }
        while (entry->f_508 == 1);
        (void) word;
      }
      else
      {
        (void) word;
      }
      GT_LOAD_FN(GenVfn_000e17cc_1, GT_LOAD_P(GenVt_000e17cc_ptr, entry->f_0)->f_c)(entry);
      handle = gen_callee_000eaeb0(GT_LOAD_P(u32, entry->f_118));
      gen_callee_000e8b14(entry, handle);
      gen_callee_000e96f4(entry, 0);
      entry->f_530 = 0;
      entry->f_525 = 0;
      gen_callee_00304d54(GT_LOAD_P(s32, entry->f_a8));
      gen_callee_00304d84(GT_LOAD_P(s32, entry->f_a8), 0);
      gen_callee_00305040(GT_LOAD_P(s32, entry->f_a8), 0);
      entry->f_521_u8 = 0;
    }
    offset = offset + (-1);
    entry = GT_LOAD_P(GenObj_rem_000e17cc_ptr, object->f_0);
  }
  while (offset != 0);
  handle = gen_callee_0030579c();
  gen_callee_00305918(handle);
  return;
}
