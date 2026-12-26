/* GT PSP EBOOT 0x000ac520 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000ac520_op(GenObj_rem_arg0_a5acdf *value)
{
  GenFrame_000ac520 frame;
  s32 state;
  GenObj_rem_000ac520_tmp2 *entry;
  GenObj_rem_000ac520_ptr *entry2;
  u8 *cursor;
  void *handle;
  gen_callee_209f0e_00330888(((void *) value) + 0x20);
  do
  {
    handle = gen_callee_e4c458_000abb3c(value);
    if (handle == (((void *) value) + 0xc))
    {
      gen_callee_fc257e_00330b24(((void *) value) + 0x20);
      return;
    }
    entry = gen_callee_5c6f0a_0035b444(handle, ((void *) value) + 0xc);
    entry2 = GT_LOAD_P(GenObj_rem_000ac520_ptr, entry->f_18);
    if (entry2 == 0)
    {
      label_1:
      cursor = (void *) GT_LOAD_P(void, entry->f_10_ptr);

    }
    else
    {
      cursor = GT_LOAD_P(void, entry2->f_8_ptr1);
      GT_STORE_P(entry2->f_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000ac520_1, GT_LOAD_P(GenVt_000ac520_ptr, entry2->f_0)->f_c)(entry2);
        goto label_1;
      }
      cursor = (void *) GT_LOAD_P(void, entry->f_10_ptr);
    }
    if (((cursor + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(cursor + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_42d816_0038f554(cursor + (-0xc), frame.f_40);
    }
    gen_callee_8db338_00331254(entry);
    value->f_1c = value->f_1c + (-1);
  }
  while (1);
}
