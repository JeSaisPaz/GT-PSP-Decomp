/* GT PSP EBOOT 0x00246fb4 - leaf helper */
#include "r4u_io.h"

void fn_str_compressed_00246fb4(u32 *object, s32 value2, R4uObj_00246fb4_object3 *object3)
{
  R4uFrame_00246fb4 frame;
  u32 *handle;
  void *handle2;
  s32 ref_result;
  s32 word;
  s32 word2;
  R4uObj_00246fb4_ptr2 *entry;
  R4uObj_00246fb4_ptr3 *entry2;
  R4uObj_00246fb4_ptr4 *entry3;
  s32 *handle3;
  if (0 < value2)
  {
    entry3 = GT_LOAD_P(R4uObj_00246fb4_ptr4, object3->f_0);
    if (entry3 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      handle2 = 0;
    }
    else
    {
      (void) handle2;
    }
    GT_LOAD_FN(R4uVfn_00246fb4_1, GT_LOAD_P(R4uVt_00246fb4_ptr4, entry3->f_0)->f_c)(&frame.f_f4, entry3);
    handle2 = GT_LOAD_P(u8, frame.f_f4);
    r4u_callee_00308e58(frame.f_a0);
    r4u_callee_0030c204(frame.f_60, handle2, 1);
    entry3 = (void *) frame.f_e0;
    handle3 = frame.f_60;
    do
    {
      entry2 = (void *) handle3;
      entry = (void *) entry3;
      handle2 = GT_LOAD_P(void, entry2->f_4);
      word = entry2->f_8;
      word2 = entry2->f_c;
      entry->f_0 = entry2->f_0;
      handle3 = (void *) (&entry2->f_10);
      GT_STORE_P(entry->f_4 , handle2);
      entry->f_8 = word;
      entry->f_c = word2;
      entry3 = (void *) (&entry->f_10);
    }
    while (handle3 != (frame.f_60 + 0xc));
    handle2 = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) handle3));
    word = entry2->f_14;
    entry->f_18 = entry2->f_18;
    GT_STORE_P(entry->f_10 , handle2);
    entry->f_14 = word;
    entry3 = (void *) frame.f_e0;
    handle3 = frame.f_a0;
    do
    {
      entry2 = (void *) handle3;
      entry = (void *) entry3;
      handle2 = GT_LOAD_P(void, entry->f_4);
      word = entry->f_8;
      word2 = entry->f_c;
      entry2->f_0 = entry->f_0;
      entry3 = (void *) (&entry->f_10);
      GT_STORE_P(entry2->f_4 , handle2);
      entry2->f_8 = word;
      entry2->f_c = word2;
      handle3 = (void *) (&entry2->f_10);
    }
    while (((void *) entry3) != (frame.f_e0 + 0xc));
    handle2 = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) handle3));
    word = entry->f_14;
    entry2->f_18 = entry->f_18;
    GT_STORE_P(entry2->f_10 , handle2);
    entry2->f_14 = word;
    r4u_callee_00257ab8(&frame.f_f0, r4u_arrs32_004f2ed8);
    if (frame.f_a0[0] == 0)
    {
      r4u_callee_00240d9c(frame.f_e8, frame.f_a0[8], frame.f_a0[4], 1);
      if ((&frame.f_f0) != frame.f_e8)
      {
        r4u_callee_00257ad8(&frame.f_f0, frame.f_e8[0]);
      }
      r4u_callee_002579ec(frame.f_e8);
    }
    r4u_callee_0027d3f4(frame.f_ec);
    handle = r4u_callee_00267be8(frame.f_ec, r4u_str_004aafd8);
    r4u_callee_00281b1c(&frame.f_f8, frame.f_a0[0]);
    if (handle != (&frame.f_f8))
    {
      r4u_callee_00257ad8(handle, frame.f_f8);
    }
    r4u_callee_002579ec(&frame.f_f8);
    handle = r4u_callee_00267be8(frame.f_ec, r4u_arru8_004aafe0);
    r4u_callee_00281b1c(&frame.f_fc, frame.f_a0[1]);
    if (handle != (&frame.f_fc))
    {
      r4u_callee_00257ad8(handle, frame.f_fc);
    }
    r4u_callee_002579ec(&frame.f_fc);
    handle = r4u_callee_00267be8(frame.f_ec, r4u_str_004aafe8);
    r4u_callee_00281b1c(&frame.f_100, frame.f_a0[2]);
    if (handle != (&frame.f_100))
    {
      r4u_callee_00257ad8(handle, frame.f_100);
    }
    r4u_callee_002579ec(&frame.f_100);
    handle = r4u_callee_00267be8(frame.f_ec, r4u_str_004aaff4);
    r4u_callee_00281b1c(&frame.f_104, frame.f_a0[6]);
    if (handle != (&frame.f_104))
    {
      r4u_callee_00257ad8(handle, frame.f_104);
    }
    r4u_callee_002579ec(&frame.f_104);
    handle = r4u_callee_00267be8(frame.f_ec, r4u_str_004ab014);
    if (handle != (&frame.f_f0))
    {
      r4u_callee_00257ad8(handle, frame.f_f0);
    }
    handle = r4u_callee_00267be8(frame.f_ec, r4u_str_004ab00c);
    r4u_callee_00281b1c(&frame.f_108, 0);
    if (handle != (&frame.f_108))
    {
      r4u_callee_00257ad8(handle, frame.f_108);
    }
    r4u_callee_002579ec(&frame.f_108);
    r4u_callee_00257a78(&frame.f_10c, frame.f_ec);
    if (object != (&frame.f_10c))
    {
      r4u_callee_00257ad8(object, frame.f_10c);
    }
    r4u_callee_002579ec(&frame.f_10c);
    r4u_callee_002579ec(frame.f_ec);
    r4u_callee_002579ec(&frame.f_f0);
    if (((GT_LOAD_P(u8, frame.f_f4) + (-0xc)) != r4u_arru8_00570fd0) && ((ref_result = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_f4) + (-4), 0xffffffff), ref_result < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_f4) + (-0xc), frame.f_110);
    }
  }
  return;
}
