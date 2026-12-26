/* GT PSP EBOOT 0x000ac818 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000ac818_op(u8 *value, u32 value2, GenObj_rem_arg2_f5fe63 *object3)
{
  GenFrame_000ac818 frame;
  GenObj_rem_000ac818_tmp *handle;
  void *handle2;
  GenObj_rem_000ac818_ptr *entry;
  u32 *handle3;
  void *cursor;
  u32 offset;
  GenObj_rem_000ac818_ptr3 *entry2;
  u32 offset2;
  GenObj_rem_000ac818_tmp *state;
  s32 prev;
  s32 check;
  s32 cmp_res;
  s32 cmp_diff;
  gen_callee_209f0e_00330888(value + 0x20);
  if (object3->f_0 == 0)
    goto label_1;
  gen_callee_250a61_0038fcd8(&frame.f_4c, value2, frame.f_4e);
  state = gen_callee_7b9588_003aae1c(value + 8, &frame.f_4c);
  if ((GenObj_rem_000ac818_tmp *) (void *) (value + 0xc) == state)
  {
    label_2:
    gen_callee_9b789d_0039032c(frame.f_40, &frame.f_4c);

    GT_STORE_P(frame.f_40[1] , 0);
    GT_STORE_P(frame.f_38 , 0);
    state = gen_callee_38198f_003aba9c(value + 8, state, frame.f_40);
    if ((GT_LOAD_P(GenObj_rem_000ac818_obj1, frame.f_38) != 0) && ((prev = GT_LOAD_P(GenObj_rem_000ac818_obj1, frame.f_38)->f_8, GT_LOAD_P(GenObj_rem_000ac818_obj1, frame.f_38)->f_8 = prev - 1, prev == 1)))
    {
      GT_LOAD_FN(GenVfn_000ac818_1, GT_LOAD_P(GenVt_000ac818_obj1, GT_LOAD_P(GenObj_rem_000ac818_obj1, frame.f_38)->f_0)->f_c)(GT_LOAD_P(GenObj_rem_000ac818_obj1, frame.f_38));
    }
    if (((GT_LOAD_P(u8, frame.f_40[0]) + (-0xc)) != gen_arru8_00571298) && (gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_40[0]) + (-4), -1) < 1))
    {
      gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_40[0]) + (-0xc), &frame.f_4f);
    }
    entry2 = GT_LOAD_P(GenObj_rem_000ac818_ptr3, object3->f_4);
  }
  else
  {
    offset = *((u32 *) (GT_LOAD_P(u8, frame.f_4c) + (-0xc)));
    frame.f_48 = offset;
    offset2 = *((u32 *) (((void *) GT_LOAD_P(u8, state->f_10)) + (-0xc)));
    handle3 = &frame.f_44;
    if (offset <= offset2)
    {
      handle3 = &frame.f_48;
    }
    frame.f_44 = offset2;
    cmp_res = gen_callee_s_00332170(GT_LOAD_P(u8, frame.f_4c), GT_LOAD_P(u8, state->f_10), *handle3);
    cmp_diff = (s32) (offset - offset2);
    if (cmp_res != 0)
    {
      cmp_diff = cmp_res;
    }
    if (cmp_diff < 0)
      goto label_2;
    entry2 = GT_LOAD_P(GenObj_rem_000ac818_ptr3, object3->f_4);
  }
  cursor = (void *) GT_LOAD_P(void, object3->f_0_ptr);
  if (entry2 != 0)
  {
    GT_STORE_P(entry2->f_8_ptr2 , ((void *) GT_LOAD_P(GenObj_rem_000ac818_tmp, entry2->f_8)) + 1);
  }
  GT_STORE_P(state->f_14 , cursor);
  if (entry2 != 0)
  {
    GT_STORE_P(entry2->f_8_ptr2 , ((void *) GT_LOAD_P(GenObj_rem_000ac818_tmp, entry2->f_8)) + 1);
  }
  entry = (void *) GT_LOAD_P(GenObj_rem_000ac818_ptr3, state->f_18);
  if ((entry != 0) && ((cursor = GT_LOAD_P(void, entry->f_8), GT_STORE_P(entry->f_8_ptr1 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_000ac818_1, GT_LOAD_P(GenVt_000ac818_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(state->f_18 , entry2);
  if ((entry2 != 0) && ((handle = GT_LOAD_P(GenObj_rem_000ac818_tmp, entry2->f_8), GT_STORE_P(entry2->f_8_ptr2 , ((void *) handle) + (-1)), handle == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_000ac818_2, GT_LOAD_P(GenVt_000ac818_ptr3, entry2->f_0)->f_c)(entry2);
  }
  if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00571298) && ((check = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff), check < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_50);
  }
  label_1:
  gen_callee_fc257e_00330b24(value + 0x20);

  return;
}
