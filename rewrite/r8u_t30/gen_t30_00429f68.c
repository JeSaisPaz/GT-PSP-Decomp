/* GT PSP EBOOT 0x00429f68 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_t30_00429f68(u32 value, GenObj_t30_arg1_bc4632 *object2, GenObj_t30_arg1_bc4632 *object3)
{
  GenFrame_00429f68 frame;
  u32 state;
  u8 *cursor;
  s32 state2;
  s32 count;
  u32 *handle;
  GenObj_t30_00429f68_ptr2 *entry;
  u32 offset;
  u32 offset2;
  (void) value;
  entry = GT_LOAD_P(GenObj_t30_00429f68_ptr2, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae328);
  }
  GT_LOAD_FN(GenVfn_00429f68_1, GT_LOAD_P(GenVt_00429f68_ptr2, entry->f_0)->f_c)(&frame.f_38, entry);
  entry = GT_LOAD_P(GenObj_t30_00429f68_ptr2, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae328);
    cursor = 0;
  }
  else
  {
    (void) cursor;
  }
  GT_LOAD_FN(GenVfn_00429f68_1, GT_LOAD_P(GenVt_00429f68_ptr2, entry->f_0)->f_c)(&frame.f_3c, entry);
  cursor = GT_LOAD_P(u8, frame.f_38);
  offset = r8u_u32_at(GT_LOAD_P(u8, frame.f_38) - 0xc);
  frame.f_34 = offset;
  offset2 = r8u_u32_at(GT_LOAD_P(u8, frame.f_3c) - 0xc);
  handle = frame.f_30;
  if (offset <= offset2)
  {
    handle = &frame.f_34;
  }
  frame.f_30[0] = offset2;
  state = gen_callee_00332170(GT_LOAD_P(u8, frame.f_38), GT_LOAD_P(u8, frame.f_3c), *handle);
  offset = offset - offset2;
  if (state != 0)
  {
    offset = state;
  }
  if ((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0)
  {
    count = gen_callee3_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff);
    if (count < 1)
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), frame.f_3f);
      cursor = GT_LOAD_P(u8, frame.f_38);
    }
    else
    {
      cursor = GT_LOAD_P(u8, frame.f_38);
    }
  }
  if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee3_0035c804(cursor + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_0038142c(cursor + (-0xc), &frame.f_40);
  }
  return offset >> 0x1f;
}
