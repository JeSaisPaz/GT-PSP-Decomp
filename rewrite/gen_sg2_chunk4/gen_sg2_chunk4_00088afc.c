/* GT PSP EBOOT 0x00088afc - leaf helper */
#include "gen_sg2_chunk4.h"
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

u64 gen_sg2_chunk4_00088afc(GenObj_sg2_chunk4_arg0_542bac *value, u32 value2, u32 value3_word, u32 value4_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  GenObj_sg2_chunk4_00088afc_tmp *entry;
  u8 *handle;
  void *handle2;
  s32 offset;
  GenObj_sg2_chunk4_00088afc_tmp5 *entry2;
  GenObj_sg2_chunk4_00088afc_tmp5 *word;
  (void) value2;
  word = (GenObj_sg2_chunk4_00088afc_tmp5 *)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_00088afc_tmp, value->f_4)->f_618;
  entry = gen_callee_0cd8fb_fix0240f3_000d6788(GT_LOAD_P(GenObj_sg2_chunk4_00088afc_tmp, value->f_4), value2);
  if (value3 == '\x01')
  {
    offset = word->f_214;
    entry2 = GT_LOAD_P(GenObj_sg2_chunk4_00088afc_tmp5, word->f_210);
    handle = (void *) GT_LOAD_P(void, entry->f_70_ptr);
  }
  else
  {
    entry2 = ((void *) word) + (entry->f_30 * 0xc);
    offset = entry2->f_14;
    handle = GT_LOAD_P(void, *((GT_PTR32(void) *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) entry) + (entry->f_30 * 4))) + 0x100)));
    entry2 = GT_LOAD_P(GenObj_sg2_chunk4_00088afc_tmp5, entry2->f_10);
  }
  handle2 = (void *)(__INTPTR_TYPE__) ((s32) (((u8 *) handle) - ((u8 *) entry2)));
  if (value4 == '\0')
  {
    offset = offset - entry->f_14;
  }
  else
  {
    handle2 = (void *) (((u8 *) entry2) - ((u8 *) handle));
    offset = entry->f_14 - offset;
  }
  return (((u64) offset) << 32) | ((u32)(__INTPTR_TYPE__) handle2);
}
