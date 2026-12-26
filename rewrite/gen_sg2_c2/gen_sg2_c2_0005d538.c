/* GT PSP EBOOT 0x0005d538 - leaf helper */
#include "gen_sg2_c2.h"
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

void gen_sg2_c2_0005d538(GenObj_sg2_c2_arg0_d4821d *value, GenObj_sg2_c2_arg1_90137a *value2, GenObj_sg2_c2_arg2_5986cb *value3)
{
  GenObj_sg2_c2_0005d538_ptr *entry;
  s16 offset;
  s32 offset2;
  GenObj_sg2_c2_0005d538_tmp2 *entry2;
  GenObj_sg2_c2_0005d538_ptr2 *entry3;
  GenObj_sg2_c2_0005d538_ptr3 *entry4;
  GenObj_sg2_c2_0005d538_tmp3 *entry5;
  u8 *handle;
  s32 offset3;
  void *handle2;
  if (value3->f_1c34 != '\0')
  {
    entry2 = (void *) GT_LOAD_P(void, value3->f_d70_ptr);
    value2->f_1c34 = 1;
    if (0 < ((s32) (((u32)(__INTPTR_TYPE__) entry2))))
    {
      entry5 = 0;
      entry2 = (void *) value3;
      do
      {
        entry5 = ((void *) entry5) + 1;
        gen_callee_82f1c5_00086f70(value2, ((void *) value3) + (entry2->f_d20 * 0xa8));
        entry2 = ((void *) entry2) + 4;
      }
      while (((s32) (__INTPTR_TYPE__) (((void *) entry5))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, value3->f_d70_ptr))));
    }
    handle2 = (void *) ((__INTPTR_TYPE__) 0x1560);
    handle = ((void *) value3) + 0x12b8;
    entry2 = ((void *) value3) + 0x1018;
    entry5 = ((void *) value2) + 0x1018;
    for (offset3 = 0; offset2 = gen_callee_680d0f_000d5f80(value->f_5ac), offset3 < offset2; offset3 = offset3 + 1)
    {
      if ((entry2->f_11 != '\0') && (entry5->f_11 == '\0'))
      {
        gen_callee_5e2981_00086878(entry5, entry2);
      }
      gen_callee_da31ee_00086d94(value2, offset3, handle);
      entry3 = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) handle2) + (u32) (__UINTPTR_TYPE__) value2)));
      entry4 = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) handle2) + (u32) (__UINTPTR_TYPE__) value3)));
      offset = ((u16) entry4->f_2);
      entry3->f_0 = entry3->f_0 + entry4->f_0;
      entry3->f_2 = ((u16) entry3->f_2) + offset;
      offset2 = 0;
      do
      {
        entry = (GenObj_sg2_c2_0005d538_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry4) + 0x1c);
        offset2 = offset2 + 1;
        entry4 = (GenObj_sg2_c2_0005d538_ptr3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry4) + 4);
        entry3->f_1c = entry->f_0;
        entry3 = (GenObj_sg2_c2_0005d538_ptr2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry3) + 4);
      }
      while (offset2 != 100);
      entry5 = (GenObj_sg2_c2_0005d538_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry5) + 0xa8);
      entry2 = (GenObj_sg2_c2_0005d538_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 0xa8);
      handle = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 0xa8);
      handle2 = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) handle2)) + 0x1b0));
    }

  }
  return;
}
