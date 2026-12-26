/* GT PSP EBOOT 0x0029ccac - leaf helper */
#include "r5u_core.h"

void r5u_core_0029ccac(u32 value, s32 value2, R5uObj_0029ccac_object3 *object3)
{
  u32 result;
  s32 word;
  R5uObj_0029ccac_ptr *entry;
  (void) value;
  if (value2 == 0)
  {
    r5u_callee_00373d5c(0);
  }
  if (value2 == 1)
  {
    entry = GT_LOAD_P(R5uObj_0029ccac_ptr, object3->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae8d0);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(R5uVfn_0029ccac_1, GT_LOAD_P(R5uVt_0029ccac_ptr, entry->f_0)->f_3c)(entry);
    r5u_callee_00373d5c(result);
  }
  return;
}
