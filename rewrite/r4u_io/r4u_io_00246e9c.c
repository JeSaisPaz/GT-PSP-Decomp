/* GT PSP EBOOT 0x00246e9c - leaf helper */
#include "r4u_io.h"

void r4u_io_00246e9c(u32 *object, s32 value2, R4uObj_00246e9c_object3 *object3)
{
  R4uFrame_00246e9c frame;
  s32 state;
  s32 word;
  s32 word2;
  R4uObj_00246e9c_ptr *entry;
  R4uObj_00246e9c_ptr2 *entry2;
  R4uObj_00246e9c_ptr3 *entry3;
  s32 *handle;
  if (0 < value2)
  {
    entry2 = GT_LOAD_P(R4uObj_00246e9c_ptr2, object3->f_0);
    if (entry2 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(R4uVfn_00246e9c_1, GT_LOAD_P(R4uVt_00246e9c_ptr2, entry2->f_0)->f_c)(frame.f_98, entry2);
    r4u_callee2_0030ac60(frame.f_50, GT_LOAD_P(u8, frame.f_98[0]));
    entry2 = (void *) frame.f_90;
    handle = frame.f_50;
    do
    {
      entry3 = (void *) handle;
      entry = (void *) entry2;
      state = entry3->f_4;
      word = entry3->f_8;
      word2 = entry3->f_c;
      entry->f_0 = entry3->f_0;
      handle = ((void *) entry3) + 0x10;
      entry->f_4 = state;
      entry->f_8 = word;
      entry->f_c = word2;
      entry2 = (void *) (&entry->f_10);
    }
    while (handle != (frame.f_50 + 0xc));
    state = entry3->f_18;
    word = *handle;
    entry->f_14 = entry3->f_14;
    entry->f_18 = state;
    entry->f_10 = word;
    r4u_callee_00281b1c(&frame.f_9c, frame.f_90[0] == 0);
    if (object != (&frame.f_9c))
    {
      r4u_callee_00257ad8(object, frame.f_9c);
    }
    r4u_callee_002579ec(&frame.f_9c);
    if (((GT_LOAD_P(u8, frame.f_98[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_98[0]) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_98[0]) + (-0xc), frame.f_a0);
    }
  }
  return;
}
