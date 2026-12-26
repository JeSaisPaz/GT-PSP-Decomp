/* GT PSP EBOOT 0x000acaa0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_rem_arg0_8c0040 *r2_rem_000acaa0_op(GenObj_rem_arg0_8c0040 *object, s32 value2)
{
  GenFrame_000acaa0 frame;
  s32 index;
  s8 state;
  s8 *cursor;
  GT_STORE_P(object->f_0 , gen_arru8_005712a4);
  if (value2 == 0)
  {
    return object;
  }
  gen_callee_000ac4f4(frame.f_1c, value2);
  gen_callee_003917d8(object, frame.f_1c);
  if ((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) == gen_arru8_00571298)
  {
    cursor = GT_LOAD_P(void, object->f_0_ptr1);
  }
  else
  {
    index = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff);
    if (index < 1)
    {
      gen_callee_0038f554(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
      cursor = GT_LOAD_P(void, object->f_0_ptr1);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->f_0_ptr1);
    }
  }
  if ((*((s32 *) (((void *) cursor) + (-4)))) < 0)
  {
    state = *cursor;
  }
  else
  {
    gen_callee_003abf30(object);
    cursor = GT_LOAD_P(void, object->f_0_ptr1);
    state = *cursor;
  }
  if (state == '/')
  {
    index = *((s32 *) (((void *) cursor) + (-0xc)));
  }
  else
  {
    if ((*((s32 *) (((void *) cursor) + (-4)))) < 0)
    {
      state = *cursor;
    }
    else
    {
      gen_callee_003abf30(object);
      cursor = GT_LOAD_P(void, object->f_0_ptr1);
      state = *cursor;
    }
    if (state != '~')
    {
      gen_callee_003abd74(object, 0, gen_str_0049ca24, 10);
      cursor = GT_LOAD_P(void, object->f_0_ptr1);
    }
    index = *((s32 *) (((void *) cursor) + (-0xc)));
  }
  index = index + (-1);
  if ((-1) < (*((s32 *) (((void *) cursor) + (-4)))))
  {
    gen_callee_003abf30(object);
    cursor = GT_LOAD_P(void, object->f_0_ptr1);
  }
  do
  {
    if (cursor[index] == '/')
    {
      index = *((s32 *) (((void *) cursor) + (-0xc)));
    }
    else
    {
      if (cursor[index] != ' ')
      {
        return object;
      }
      index = *((s32 *) (((void *) cursor) + (-0xc)));
    }
    gen_callee_00395e48(object, index + (-1), 0);
    cursor = GT_LOAD_P(void, object->f_0_ptr1);
    index = (*((s32 *) (((void *) cursor) + (-0xc)))) + (-1);
    if ((-1) < (*((s32 *) (((void *) cursor) + (-4)))))
    {
      gen_callee_003abf30(object);
      cursor = GT_LOAD_P(void, object->f_0_ptr1);
    }
  }
  while (1);
}
