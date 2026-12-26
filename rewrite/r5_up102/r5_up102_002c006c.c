/* GT PSP EBOOT 0x002c006c - leaf helper */
#include "r5_up102.h"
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

u32 r5_up102_002c006c(GenObj_up102_arg0_0065af *value, s32 *object2, s32 value3)
{
  s32 state;
  s32 word;
  s32 word2;
  s32 *handle;
  GenObj_up102_002c006c_ptr2 *entry;
  s32 *handle2;
  GenObj_up102_002c006c_ptr4 *entry2;
  if (0x117 < value3)
  {
    if ((*object2) != 0x53423031)
    {
      return 0;
    }
    handle2 = (void *) (((void *) value) + 0xc94);
    handle = object2;
    if ((gt_ptr_misalign(object2, 4) | gt_ptr_misalign(handle2, 4)) == 0)
    {
      do
      {
        entry2 = (void *) handle2;
        entry = (void *) handle;
        state = entry->f_4;
        word = entry->f_8;
        word2 = entry->f_c;
        entry2->f_0 = entry->f_0;
        handle = ((void *) entry) + 0x10;
        entry2->f_4 = state;
        entry2->f_8 = word;
        entry2->f_c = word2;
        handle2 = &entry2->f_10;
      }
      while (handle != ((s32 *) (((u8 *) object2) + 272)));
      state = *handle;
      entry2->f_14 = entry->f_14;
      entry2->f_10 = state;
    }
    else
    {
      do
      {
        entry2 = (void *) handle2;
        entry = (void *) handle;
        state = entry->f_4;
        word = entry->f_8;
        word2 = entry->f_c;
        entry2->f_0 = entry->f_0;
        handle = ((void *) entry) + 0x10;
        entry2->f_4 = state;
        entry2->f_8 = word;
        entry2->f_c = word2;
        handle2 = &entry2->f_10;
      }
      while (handle != ((s32 *) (((u8 *) object2) + 272)));
      state = entry->f_14;
      entry2->f_10 = *handle;
      entry2->f_14 = state;
    }
    value->f_d2b = 0;
    state = gen_callee_ace3a2_002bfddc(((void *) value) + 0x9dc, (GenObj_up102_arg0_0065af *) (((u8 *) value) + 0xcac));
    if (state != 0)
    {
      return 1;
    }
  }
  return 0;
}
