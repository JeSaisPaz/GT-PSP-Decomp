/* GT PSP EBOOT 0x00071ad8 - leaf helper */
#include "p2r8_b01_00.h"
u32 p2r8_p2r8_b01_00_00071ad8(void *value, u32 value2)
{
  (void) value2;
  Frame_00071ad8 frame;
  s8 state;
  s32 status;
  s8 *aux_ptr;
  LocalView_p2r8_b01_00_00071ad8_tmp2 *object_ptr;
  u8 *temp_ptr;
  s32 offset;
  void *call_ptr;
  u32 word;
  u32 *data_ptr;
  s8 *work_ptr;
  FUN_002b45f0(frame.slot_85c, value2);
  frame.slot_83c[0] = '\0';
  label_1:
  work_ptr = FUN_002b4430(frame.slot_85c, 1);

  if (work_ptr != 0)
    goto label_2;
  goto label_3;
  label_2:
  FUN_003779ac(frame.slot_83c, work_ptr);

  FUN_6c6e_003779ac(frame.slot_83c, gen_arru8_0049bfb0);
  if (frame.slot_850 == ';')
  {
    label_3:
    if (frame.slot_83c[0] == '\0')
    {
      data_ptr = (void *) gen_arru32_00571298;
      word = 1;
      label_4:
      if ((((void *) (GT_LOAD_P(u8, frame.slot_85c[0]) + (-0xc))) != data_ptr) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_85c[0]) + (-4), 0xffffffff), status < 1)))
      {
        thunk_FUN_00331254(GT_LOAD_P(u8, frame.slot_85c[0]) + (-0xc), &frame.slot_860);
      }

      return word;
    }

    FUN_6c6e_002b45f0(frame.slot_84c, frame.slot_83c);
    aux_ptr = FUN_002b456c(frame.slot_84c);
    state = *aux_ptr;
    if ((state == '\0') || (state == '\n'))
    {
      status = 0;
    }
    else
    {
      status = 0;
      if (state != '#')
      {
        object_ptr = fn_str_clearallmodel_00071330(value, aux_ptr);
        status = 1;
        if (object_ptr != 0)
        {
          temp_ptr = FUN_002b4594(frame.slot_84c);
          offset = ((s32) object_ptr->u32_8) >> 1;
          if ((object_ptr->u32_8 & 1) == 0)
          {
            call_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
          }
          else
          {
            call_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (value + offset))), GT_LOAD_P(void, object_ptr->voidptr_4));
          }
          if (temp_ptr == 0)
          {
            temp_ptr = (void *) gen_arru8_004851ec;
          }
          status = 2;
          ((FnPtr_00071ad8_ptr3_0) call_ptr)(value + offset, temp_ptr);
        }
      }
    }
    data_ptr = GT_LOAD_P(void, gen_ptr_004b2054);
    temp_ptr = (void *) (((LocalView_p2r8_b01_00_00071ad8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r8_b01_00_00071ad8_tmp2, frame.slot_84c[0]) + (-0xc))));
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r8_b01_00_00071ad8_tmp2, frame.slot_84c[0]), GT_LOAD_P(void, gen_ptr_004b2054)))
    {
      thunk_FUN_00331254(temp_ptr, frame.slot_85f);
    }
    if (status == 0)
    {
      word = 1;
      goto label_4;
    }
    word = 0;
    if (status != 2)
      goto label_4;
    frame.slot_83c[0] = '\0';
  }
  goto label_1;
}
