/* GT PSP EBOOT 0x0029ff44 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_0029ff44(Arg0Object_2111a3 *value, Arg1Object_9eba0d *object2)
{
  Frame_0029ff44 frame;
  s8 state;
  void *aux_ptr;
  void *temp_ptr;
  s8 *call_ptr;
  s8 *cursor;
  u32 offset;
  u8 *data_ptr;
  void *work_ptr;
  s32 status;
  call_ptr = GT_LOAD_P(void, object2->voidptr_0);
  state = *call_ptr;
  cursor = (void *) (((u8 *) call_ptr) + (*((s32 *) (((u8 *) call_ptr) + (-0xc)))));
  if ((((((state == '\f') || (state == ' ')) || (state == '\n')) || (state == '\r')) || (state == '\t')) || (state == '\v'))
  {
    do
    {
      if (call_ptr == cursor)
        break;
      call_ptr = (void *) (((u8 *) call_ptr) + 1);
      state = *call_ptr;
    }
    while ((state == '\v') || ((state == '\t') || ((state == '\r') || (((state == '\f') || (state == ' ')) || (state == '\n')))));
  }
  if (cursor != call_ptr)
  {
    aux_ptr = 0;
    temp_ptr = (void *) (((u8 *) cursor) - ((u8 *) call_ptr));
    while (1)
    {
      state = cursor[-1];
      aux_ptr = ((u8 *) aux_ptr) + 1;
      if (((state != '\v') && ((state != '\t') && ((state != '\r') && ((state != '\n') && ((state != ' ') && (state != '\f')))))) || (temp_ptr == aux_ptr))
        break;
      cursor = (void *) (((u8 *) cursor) + (-1));
    }

  }
  FUN_0042c9b4(frame.slot_2c, call_ptr, cursor, &frame.slot_2f);
  work_ptr = GT_LOAD_P(u8, frame.slot_2c[0]);
  if (((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-4))))) && ((FUN_73c9_00384ff8(frame.slot_2c), work_ptr = GT_LOAD_P(u8, frame.slot_2c[0]), (-1) < (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-4)))))))
  {
    FUN_00384ff8(frame.slot_2c);
  }
  frame.slot_2d = 0x5c;
  frame.slot_2e = 0x2f;
  FUN_0042c980(work_ptr, GT_LOAD_P(u8, frame.slot_2c[0]) + (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)))), &frame.slot_2d, &frame.slot_2e);
  status = *((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)));
  if (1 < status)
  {
    if ((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-4)))))
    {
      FUN_00384ff8(frame.slot_2c);
    }
    if ((*((s8 *) ((((u32) status) + GT_LOAD_P(u8, frame.slot_2c[0])) + (-1)))) != '/')
    {
      offset = (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)))) + 1;
      if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-8)))) < offset) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-4))))))
      {
        FUN_70d5_003824ec(frame.slot_2c, offset);
        status = *((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)));
      }
      else
      {
        status = *((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)));
      }
      *(((u32) status) + GT_LOAD_P(u8, frame.slot_2c[0])) = 0x2f;
      *((u32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-4))) = 0;
      *((u32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc))) = offset;
      *(GT_LOAD_P(u8, frame.slot_2c[0]) + offset) = 0;
    }
  }
  fn_str_basic_string_erase_00382674(&value->voidptr_4, *((u32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc))), 0);
  aux_ptr = GT_LOAD_P(u8, frame.slot_2c[0]);
  if (((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-4))))) && ((FUN_73c9_00384ff8(frame.slot_2c), aux_ptr = GT_LOAD_P(u8, frame.slot_2c[0]), (-1) < (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-4)))))))
  {
    FUN_00384ff8(frame.slot_2c);
  }
  temp_ptr = GT_LOAD_P(void, value->voidptr_4);
  data_ptr = GT_LOAD_P(u8, frame.slot_2c[0]) + (*((s32 *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc))));
  if ((-1) < (*((s32 *) (((u8 *) temp_ptr) + (-4)))))
  {
    FUN_00384ff8(&value->voidptr_4);
    temp_ptr = GT_LOAD_P(void, value->voidptr_4);
  }
  FUN_00375bac(temp_ptr, aux_ptr, data_ptr - ((u8 *) aux_ptr));
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_2c[0]), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_30);
  }
  return;
}
