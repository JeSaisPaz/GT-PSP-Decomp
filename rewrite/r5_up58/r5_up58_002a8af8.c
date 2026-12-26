/* GT PSP EBOOT 0x002a8af8 - leaf helper */
#include "r5_up58.h"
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

GenObj_up58_002a8af8_ptr2 *r5_up58_002a8af8(GenObj_up58_arg0_85960d *source, GenObj_up58_arg1_ca5ef5 *source_object)
{
  GenFrame_002a8af8 frame;
  void *data_ptr;
  GenObj_up58_002a8af8_tmp2 *next_node;
  GenObj_up58_002a8af8_tmp2 *node;
  GenObj_up58_002a8af8_ptr2 *outcome;
  u32 byte_position;
  u32 slot;
  u32 *length_ptr;
  s32 status;
  s32 diff;

  if (*(s32 *)(GT_LOAD_P(u8, source_object->f_0) - 0xc) == 0)
  {
    return GT_LOAD_P(void, source->f_80);
  }
  callee_00381eb8(&frame.f_5c, gen_arru8_004af374, &frame.f_5d);
  slot = *(u32 *)(GT_LOAD_P(u8, source_object->f_0) - 0xc);
  frame.f_54 = slot;
  byte_position = *(u32 *)(GT_LOAD_P(u8, frame.f_5c) - 0xc);
  frame.f_58 = byte_position;
  length_ptr = &frame.f_58;
  if (slot <= byte_position)
  {
    length_ptr = &frame.f_54;
  }
  status = callee_644496_00332170(GT_LOAD_P(u8, source_object->f_0), GT_LOAD_P(u8, frame.f_5c), *length_ptr);
  diff = slot - byte_position;
  if (status != 0)
  {
    diff = status;
  }
  if (((GT_LOAD_P(u8, frame.f_5c) - 0xc) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_5c) - 4, 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_5c) - 0xc, &frame.f_5e);
  }
  if (diff == 0)
  {
    return GT_LOAD_P(void, source->f_80);
  }
  callee_a875ed_003304e0(((void *) source) + 0x84);
  callee_00384f44(&frame.f_50, source_object);
  data_ptr = ((void *) source) + 0x68;
  frame.f_4c = callee_00325e88(0, GT_LOAD_P(u8, source_object->f_0), *(u32 *)(GT_LOAD_P(u8, source_object->f_0) - 0xc));
  node = gen_callee_8af8_00430fe8(data_ptr, &frame.f_50);
  if (((void *) node) != (((void *) source) + 0x6c))
  {
    outcome = GT_LOAD_P(GenObj_up58_002a8af8_ptr2, node->f_18);
    goto done;
  }
  outcome = callee_00265520(0xc);
  outcome->f_0 = 0;
  callee_00384f44(((void *) outcome) + 4, source_object);
  outcome->f_8 = 0x1a;
  next_node = callee_00430770(data_ptr, &frame.f_50);
  if ((((void *) next_node) != ((void *) node)) && (next_node->f_14 <= frame.f_4c))
  {
    if (next_node->f_14 < frame.f_4c)
    {
      GT_STORE_P(next_node->f_18 , outcome);
      goto done;
    }
    byte_position = *(u32 *)(((u8 *) GT_LOAD_P(GenObj_up58_002a8af8_tmp2, frame.f_50)) - 0xc);
    frame.f_58 = byte_position;
    slot = *(u32 *)(GT_LOAD_P(u8, next_node->f_10) - 0xc);
    length_ptr = &frame.f_54;
    if (byte_position <= slot)
    {
      length_ptr = &frame.f_58;
    }
    frame.f_54 = slot;
    status = callee_64a4f0_00332170(GT_LOAD_P(GenObj_up58_002a8af8_tmp2, frame.f_50), GT_LOAD_P(u8, next_node->f_10), *length_ptr);
    diff = byte_position - slot;
    if (status != 0)
    {
      diff = status;
    }
    if (-1 < diff)
    {
      GT_STORE_P(next_node->f_18 , outcome);
      goto done;
    }
  }
  callee_00384f44(&frame.f_48, &frame.f_50);
  frame.f_44 = frame.f_4c;
  frame.f_40 = 0;
  node = callee_00430c58(data_ptr, next_node, &frame.f_48);
  if ((GT_LOAD_P(u8, frame.f_48) - 0xc) != gen_arru8_00570fd0)
  {
    status = callee_0035c804(GT_LOAD_P(u8, frame.f_48) - 4, 0xffffffff);
    if (0 < status)
    {
      GT_STORE_P(node->f_18 , outcome);
      goto done;
    }
    callee_0038142c(GT_LOAD_P(u8, frame.f_48) - 0xc, &frame.f_5f);
  }
  GT_STORE_P(node->f_18 , outcome);
done:
  if (((((u8 *) GT_LOAD_P(GenObj_up58_002a8af8_tmp2, frame.f_50)) - 0xc) != gen_arru8_00570fd0) && ((status = callee_0035c804(((u8 *) GT_LOAD_P(GenObj_up58_002a8af8_tmp2, frame.f_50)) - 4, 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up58_002a8af8_tmp2, frame.f_50)) - 0xc), &frame.f_60);
  }
  callee_bdf83c_0033057c(((void *) source) + 0x84);
  return outcome;
}
