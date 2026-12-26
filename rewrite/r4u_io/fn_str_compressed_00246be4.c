/* GT PSP EBOOT 0x00246be4 - leaf helper */
#include "r4u_io.h"

void fn_str_compressed_00246be4(u32 *object, s32 value2, R4uObj_00246be4_object3 *object3)
{
  R4uFrame_00246be4 frame;
  u32 *handle;
  s32 state;
  u32 word;
  u32 word2;
  u32 word3;
  R4uObj_00246be4_ptr2 *entry;
  R4uObj_00246be4_ptr3 *entry2;
  R4uObj_00246be4_ptr4 *entry3;
  u32 *handle2;
  if (0 < value2)
  {
    entry2 = GT_LOAD_P(R4uObj_00246be4_ptr3, object3->f_0);
    if (entry2 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R4uVt_00246be4_ptr3, entry2->f_0);
    }
    GT_LOAD_FN(R4uVfn_00246be4_1, GT_LOAD_P(R4uVt_00246be4_ptr3, entry2->f_0)->f_c)(&frame.f_b0, entry2);
    r4u_callee_0030ac60(frame.f_60, GT_LOAD_P(u8, frame.f_b0));
    handle = frame.f_a8;
    handle2 = frame.f_60;
    do
    {
      entry3 = (void *) handle2;
      entry = (void *) handle;
      word = entry3->f_4;
      word2 = entry3->f_8;
      word3 = entry3->f_c;
      entry->f_0 = entry3->f_0;
      handle2 = ((void *) entry3) + 0x10;
      entry->f_4 = word;
      entry->f_8 = word2;
      entry->f_c = word3;
      handle = &entry->f_10;
    }
    while (handle2 != (frame.f_60 + 0xc));
    word = entry3->f_18;
    word2 = *handle2;
    entry->f_14 = entry3->f_14;
    entry->f_18 = word;
    entry->f_10 = word2;
    r4u_callee_0027d3f4(frame.f_ac);
    handle = r4u_callee_00267be8(frame.f_ac, r4u_str_004aafd8);
    r4u_callee_00281b1c(&frame.f_b4, frame.f_a8[0]);
    if (handle != (&frame.f_b4))
    {
      r4u_callee_00257ad8(handle, frame.f_b4);
    }
    r4u_callee_002579ec(&frame.f_b4);
    handle = r4u_callee_00267be8(frame.f_ac, r4u_arru8_004aafe0);
    r4u_callee_00281b1c(&frame.f_b8, frame.f_a8[1]);
    if (handle != (&frame.f_b8))
    {
      r4u_callee_00257ad8(handle, frame.f_b8);
    }
    r4u_callee_002579ec(&frame.f_b8);
    handle = r4u_callee_00267be8(frame.f_ac, r4u_str_004aafe8);
    r4u_callee_00281b1c(&frame.f_bc, frame.f_a8[2]);
    if (handle != (&frame.f_bc))
    {
      r4u_callee_00257ad8(handle, frame.f_bc);
    }
    r4u_callee_002579ec(&frame.f_bc);
    handle = r4u_callee_00267be8(frame.f_ac, r4u_str_004aaff4);
    r4u_callee_00281b1c(&frame.f_c0, frame.f_a8[6]);
    if (handle != (&frame.f_c0))
    {
      r4u_callee_00257ad8(handle, frame.f_c0);
    }
    r4u_callee_002579ec(&frame.f_c0);
    handle = r4u_callee_00267be8(frame.f_ac, r4u_arru8_004ab004);
    r4u_callee_00259ee8(&frame.f_c4, 0, frame.f_a8[4], frame.f_a8[5]);
    if (handle != (&frame.f_c4))
    {
      r4u_callee_00257ad8(handle, frame.f_c4);
    }
    r4u_callee_002579ec(&frame.f_c4);
    handle = r4u_callee_00267be8(frame.f_ac, r4u_str_004ab00c);
    r4u_callee_00281b1c(&frame.f_c8, 0);
    if (handle != (&frame.f_c8))
    {
      r4u_callee_00257ad8(handle, frame.f_c8);
    }
    r4u_callee_002579ec(&frame.f_c8);
    r4u_callee_00257a78(&frame.f_cc, frame.f_ac);
    if (object != (&frame.f_cc))
    {
      r4u_callee_00257ad8(object, frame.f_cc);
    }
    r4u_callee_002579ec(&frame.f_cc);
    r4u_callee_002579ec(frame.f_ac);
    if (((GT_LOAD_P(u8, frame.f_b0) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_b0) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_b0) + (-0xc), frame.f_d0);
    }
  }
  return;
}
