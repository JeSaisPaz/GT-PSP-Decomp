/* GT PSP EBOOT 0x0005c890 - leaf helper */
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

void gen_sg2_c2_0005c890(GenObj_sg2_c2_arg0_ca8a3a *value)
{
  GenFrame_0005c890 frame;
  s32 state;
  u32 result;
  u32 result2;
  u8 *handle;
  GenObj_sg2_c2_0005c890_tmp4 *entry;
  s32 *handle2;
  GenObj_sg2_c2_0005c890_tmp5 *entry2;
  s32 offset;
  GenObj_sg2_c2_0005c890_tmp7 *entry3;
  s32 offset2;
  u8 *cursor;
  if (GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005c890_1, value->f_3f50) != 0)
  {
    offset = 0;
    entry = ((void *) value) + 0x4120;
    entry2 = (void *) value;
    entry3 = (void *) value;
    do
    {
      if (entry->f_18 == '\0')
      {
        cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005c890_1, value->f_3f50)->f_0_ptr) + (entry->f_1e * 0x188);
        if (entry->f_1a != '\0')
        {
          offset2 = 0;
          handle2 = (void *) (cursor + 0x44);
          do
          {
            if ((((*handle2) != (-1)) && ((*handle2) != offset)) && ((state = gen_callee_e733a7_000d890c(value->f_5ac, *handle2), state == 3)))
            {
              if (entry->f_24 == offset2)
              {
                gen_callee_44a5bc_0005c740(value, offset, 0);
              }
              gen_callee_5c6cbf_000599c8(cursor, offset2);
              gen_callee_282950_000a39ac(frame.f_d0, 0);
              handle = frame.f_90;
              do
              {
                gen_callee_03ee26_00093b8c(handle);
                handle = (u8 *) (((u8 *) handle) + 0x30);
              }
              while (((u8 *) (((u8 *) frame.f_60) + 0x30)) != handle);
              gen_callee_d16528_00062510(entry->f_44, entry->f_48, frame.f_c8, frame.f_d0, frame.f_90);
              result = entry->f_44;
              result2 = entry->f_48;
              frame.f_a8[offset2] = 0xff;
              gen_callee_dc7019_000621b8(result, result2, frame.f_c8, frame.f_d0, (s32) frame.f_be, frame.f_90);
              for (handle = frame.f_60; gen_callee_93cdcb_000938b4(handle), handle != frame.f_90; handle = (u8 *) (((u8 *) handle) + (-0x30)))
              {
              }

              gen_callee_7ab1f8_000a3548(frame.f_d0);
            }
            offset2 = offset2 + 1;
            handle2 = (s32 *) (((u8 *) handle2) + 4);
          }
          while (offset2 != 2);
        }
        if (entry2->f_3e84 != (-1))
        {
          gen_callee_e28897_000d29d0(value->f_5ac, offset, (s32) entry2->f_3e84, 1);
          entry2->f_3e84_u16 = 0xffff;
        }
        if (entry3->f_3e8c != '\0')
        {
          gen_callee_a21c43_000d6550(value->f_5ac, offset, *((u32 *) (((entry->f_24 * 4) + cursor) + 0x44)), entry->f_24);
          entry3->f_3e8c_u8 = 0;
        }
      }
      else
      {
        cursor = gen_callee_27c151_000f4a14(value->f_5b4, offset);
        if ((((s32) (__INTPTR_TYPE__) cursor != -1)) && (((void *) cursor) != GT_LOAD_P(void, entry->f_24_ptr)))
        {
          gen_callee_d5dc4d_0005c664(value, offset, (s32) gt_u32_from_ptr(cursor));
        }
      }
      offset = offset + 1;
      entry = ((void *) entry) + 0x50;
      entry3 = ((void *) entry3) + 1;
      entry2 = ((void *) entry2) + 2;
    }
    while (offset != 4);
  }
  return;
}
