/* GT PSP EBOOT 0x00389028 - leaf helper */
#include "gen_sg2_chunk6.h"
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

void fn_str_vector_m_insert_aux_00389028(GenObj_sg2_chunk6_arg0_63d55d *object, GenObj_sg2_chunk6_arg2_1cc627 *object2, GenObj_sg2_chunk6_arg2_1cc627 *object3)
{
  GenFrame_00389028 frame;
  u8 word;
  u8 word2;
  void *handle;
  u32 state;
  u32 word3;
  GenObj_sg2_chunk6_arg2_1cc627 *entry;
  u32 state2;
  GenObj_sg2_chunk6_arg2_1cc627 *entry2;
  u8 *cursor;
  u32 alloc_bytes;
  u8 *new_buf;
  s32 offset;
  s32 loop_i;
  entry2 = GT_LOAD_P(GenObj_sg2_chunk6_arg2_1cc627, object->f_4);
  if ((void *) entry2 != GT_LOAD_P(void, object->f_8_ptr1))
  {
    cursor = 0;
    if (entry2 != 0)
    {
      entry2->f_0 = ((u8 *) entry2)[-2];
      entry2->f_1 = ((u8 *) entry2)[-1];
      cursor = (u8 *) GT_LOAD_P(GenObj_sg2_chunk6_arg2_1cc627, object->f_4);
    }
    entry = (GenObj_sg2_chunk6_arg2_1cc627 *) (cursor - 2);
    GT_STORE_P(object->f_4_ptr2 , (void *) (cursor + 2));
    offset = ((s32) (((u8 *) entry) - ((u8 *) object2))) >> 1;
    word = object3->f_0;
    word2 = object3->f_1;
    loop_i = 0;
    entry2 = entry;
    if (offset < 1)
    {
      object2->f_0 = word;
    }
    else
    {
      while (1)
      {
        loop_i = loop_i + 1;
        entry->f_0 = ((u8 *) entry2)[-2];
        entry->f_1 = ((u8 *) entry2)[-1];
        if (offset == loop_i)
          break;
        entry = (GenObj_sg2_chunk6_arg2_1cc627 *) (((u8 *) entry) - 2);
        entry2 = (GenObj_sg2_chunk6_arg2_1cc627 *) (((u8 *) entry2) - 2);
      }

      object2->f_0 = word;
    }
    object2->f_1 = word2;
    return;
  }
  state = (u32) (((s32) (((u8 *) entry2) - GT_LOAD_P(u8, object->f_0_ptr))) >> 1);
  if (state == 0x7fffffff)
  {
    gen_callee_43cf43_00356ddc(gen_str_00497a58);
    state = 0x7fffffff;
  }
  state2 = 1;
  if (state == 0)
  {
    label_1:
    alloc_bytes = state2 << 1;
  }
  else
  {
    state2 = state << 1;
    alloc_bytes = (u32) (-2);
    if (state <= state2)
    {
      new_buf = 0;
      alloc_bytes = 0;
      if (state2 == 0)
        goto label_2;
      goto label_1;
    }
  }
  new_buf = (u8 *) gen_callee_p_00331da0(alloc_bytes);
  label_2:
  entry2 = (GenObj_sg2_chunk6_arg2_1cc627 *) gen_callee_bfdb2f_00388ff0((u8 *) GT_LOAD_P(u8, object->f_0_ptr), (u8 *) object2, new_buf);

  if (entry2 != 0)
  {
    entry2->f_0 = object3->f_0;
    entry2->f_1 = object3->f_1;
  }
  handle = gen_callee_0377f1_00388ff0(object2, GT_LOAD_P(GenObj_sg2_chunk6_arg2_1cc627, object->f_4), ((u8 *) entry2) + 2, frame.f_2f);
  gen_callee_p_00388fe0(GT_LOAD_P(u8, object->f_0_ptr), GT_LOAD_P(GenObj_sg2_chunk6_arg2_1cc627, object->f_4), &frame.f_30);
  if (GT_LOAD_P(u8, object->f_0_ptr) != 0)
  {
    gen_callee_p_00331254(GT_LOAD_P(u8, object->f_0_ptr));
  }
  GT_STORE_P(object->f_8 , new_buf + (s32) alloc_bytes);
  GT_STORE_P(object->f_4_ptr2 , handle);
  GT_STORE_P(object->f_0_ptr , new_buf);
  return;
}
