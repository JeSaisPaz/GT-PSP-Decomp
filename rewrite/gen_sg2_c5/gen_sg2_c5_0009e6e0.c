/* GT PSP EBOOT 0x0009e6e0 - leaf helper */
#include "gen_sg2_c5.h"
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

GenObj_sg2_c5_0009e6e0_ptr2 *gen_sg2_c5_0009e6e0(GenObj_sg2_c5_arg0_cca186 *value, s32 value2, GenObj_sg2_c5_arg2_eb4cb4 *object3)
{
  u8 word;
  u8 state;
  s32 offset;
  s8 *handle;
  s32 offset2;
  u16 word2;
  s32 offset3;
  GenObj_sg2_c5_0009e6e0_ptr2 *entry;
  if (object3->f_0 != 0)
  {
    gen_callee_a245c5_0009e58c(gt_ptr_from_u32(value->f_3c), value2, object3->f_0);
  }
  offset = value->f_14;
  if (offset < 1)
  {
    entry = 0;
  }
  else
  {
    handle = GT_LOAD_P(void, value->f_c);
    offset3 = 0;
    offset2 = 0;
    word2 = 0;
    if ((*handle) != '\0')
    {
      do
      {
        offset3 = offset3 + 1;
        handle = (s8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 1);
        if (offset3 == offset)
          goto label_1;
      }
      while ((*handle) != '\0');
      offset2 = offset3 * 0x430;
      word2 = (u16) offset3;
    }
    offset = value->f_8;
    *handle = '\x01';
    entry = (GenObj_sg2_c5_0009e6e0_ptr2 *)(__INTPTR_TYPE__) (offset + offset2);
    *((u16 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, value->f_10)) + (value2 * 2))) = word2;
    if (entry == 0)
    {
      offset = value->f_14;
      if (offset < 1)
      {
        entry = 0;
      }
      else
      {
        label_1:
        offset2 = 1;

        do
        {
          word = offset2 != offset;
          offset2 = offset2 + 1;
        }
        while (word);
        entry = 0;
      }
    }
    else
    {
      if (object3->f_4 == 0)
      {
        offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0009e6e0_ptr2, entry->f_0);
      }
      else
      {
        gen_callee_ed666f_000a003c(entry, gt_ptr_from_u32(*((u32 *) (((u8 *) object3) + 0x4))));
        offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0009e6e0_ptr2, entry->f_0);
      }
      GT_LOAD_FN(GenVfn_0009e6e0_1, GT_LOAD_P(GenVt_0009e6e0_ptr2, entry->f_0)->f_30)(entry, 0);
      gen_callee_2adb3d_000a2068(((void *) entry) + 8, value->f_4c + (offset3 * 0x690));
      if (object3->f_9 == '\0')
      {
        gen_callee_97076f_0009f710(entry, value->f_60 + (offset3 * 0x14));
        state = value->f_18;
      }
      else
      {
        state = value->f_18;
      }
      if (state == '\0')
      {
        offset = value->f_1c;
      }
      else
      {
        gen_callee_0411cd_0009e364(value->f_3c, value2);
        offset = value->f_1c;
      }
      value->f_1c = offset + 1;
    }
  }
  return entry;
}
