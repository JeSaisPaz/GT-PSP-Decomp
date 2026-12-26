/* GT PSP EBOOT 0x0037a8d8 - leaf helper */
#include "p2r3_b13_01.h"
void fn_str_fn_10_0_9_n_0037a8d8(u32 value)
{
  Frame_0037a8d8 frame;
  s8 *cursor;
  s32 offset;
  s32 state;
  u32 status;
  u32 mode;
  s8 flag;
  s32 *scan_ptr;
  u8 word;
  cursor = FUN_0037c7b8(value, gen_arru8_004b2008);
  if (cursor == 0)
  {
    FUN_0037a8c8();
    GT_STORE_P(gen_ptr_004dd23c , (GT_PTR32(void) *) gen_tbl_004b200c);
    gen_data_0056ee24 = 0;
    gen_data_0056ee28 = 0;
    GT_STORE_P(gen_ptr_004dd238 , (GT_PTR32(void) *) gen_tbl_004b200c);
    FUN_af41_0037a8d0();
    return;
  }
  FUN_0037a8c8();
  if ((GT_LOAD_P(void, gen_ptr_0056ee2c) == 0) || ((offset = FUN_192f_00331fd8(cursor, GT_LOAD_P(void, gen_ptr_0056ee2c)), offset != 0)))
  {
    FUN_1eba_00331254(GT_LOAD_P(void, gen_ptr_0056ee2c));
    offset = FUN_00331f60(cursor);
    GT_STORE_P(gen_ptr_0056ee2c , (GT_PTR32(void) *) FUN_2dd3_00331dac(value, offset + 1));
    if (GT_LOAD_P(void, gen_ptr_0056ee2c) != 0)
    {
      FUN_597e_00377b6c(GT_LOAD_P(void, gen_ptr_0056ee2c), cursor);
    }
    flag = *cursor;
    offset = FUN_003775d8((s8 *) (((u8 *) cursor) + (flag == ':')), gen_str_004b2010, gen_arru8_0056ee3c, &frame.slot_44);
    if (0 < offset)
    {
      cursor = (void *) ((((u8 *) cursor) + (flag == ':')) + frame.slot_44);
      if ((*cursor) == '-')
      {
        cursor = (void *) (((u8 *) cursor) + 1);
        offset = -1;
      }
      else
      {
        offset = 1;
        if ((*cursor) == '+')
        {
          cursor = (void *) (((u8 *) cursor) + 1);
        }
      }
      frame.slot_4e = 0;
      frame.slot_4c = 0;
      state = FUN_db26_003775d8(cursor, gen_str_004b2020, &frame.slot_50, &frame.slot_44, &frame.slot_4e, &frame.slot_44, &frame.slot_4c, &frame.slot_44);
      if (0 < state)
      {
        gen_data_004dd214 = offset * ((((u32) frame.slot_4c) + (((u32) frame.slot_50) * 0xe10)) + (((u32) frame.slot_4e) * 0x3c));
        cursor = (void *) (((u8 *) cursor) + frame.slot_44);
        GT_STORE_P(gen_ptr_004dd238 , (GT_PTR32(void) *) gen_arru8_0056ee3c);
        offset = FUN_003775d8(cursor, gen_str_004b2010, gen_arru8_0056ee30, &frame.slot_44);
        if (offset < 1)
        {
          GT_STORE_P(gen_ptr_004dd23c , GT_LOAD_P(void, gen_ptr_004dd238));
          FUN_af41_0037a8d0();
          return;
        }
        GT_STORE_P(gen_ptr_004dd23c , (GT_PTR32(void) *) gen_arru8ptr_0056ee30);
        cursor = (void *) (((u8 *) cursor) + frame.slot_44);
        if ((*cursor) == '-')
        {
          cursor = (void *) (((u8 *) cursor) + 1);
          offset = -1;
        }
        else
        {
          offset = 1;
          if ((*cursor) == '+')
          {
            cursor = (void *) (((u8 *) cursor) + 1);
          }
        }
        frame.slot_50 = 0;
        frame.slot_4e = 0;
        frame.slot_4c = 0;
        state = FUN_db26_003775d8(cursor, gen_str_004b2020, &frame.slot_50, &frame.slot_44, &frame.slot_4e, &frame.slot_44, &frame.slot_4c, &frame.slot_44);
        if (state < 1)
        {
          gen_data_004dd230 = gen_data_004dd214 + (-0xe10);
        }
        else
        {
          gen_data_004dd230 = offset * ((((u32) frame.slot_4c) + (((u32) frame.slot_50) * 0xe10)) + (((u32) frame.slot_4e) * 0x3c));
        }
        cursor = (void *) (((u8 *) cursor) + frame.slot_44);
        flag = *cursor;
        if (flag == ',')
        {
          cursor = (void *) (((u8 *) cursor) + 1);
          flag = *cursor;
        }
        scan_ptr = gen_arrs32_004dd20c;
        offset = 0;
        if (flag == 'M')
          goto label_1;
        do
        {
          word = 0x44;
          if (flag == 'J')
          {
            cursor = (void *) (((u8 *) cursor) + 1);
            frame.slot_46 = FUN_0037a4cc(cursor, frame.slot_40, 10);
            word = 0x4a;
            if (cursor == GT_LOAD_P(s8, frame.slot_40[0]))
              goto label_2;
            label_3:
            *((u8 *) (scan_ptr + (-4))) = word;

            scan_ptr[-1] = (u32) frame.slot_46;
            cursor = GT_LOAD_P(s8, frame.slot_40[0]);
          }
          else
          {
            frame.slot_46 = FUN_0037a4cc(cursor, frame.slot_40, 10);
            if (cursor != GT_LOAD_P(s8, frame.slot_40[0]))
              goto label_3;
            label_2:
            if (offset == 0)
            {
              gen_u8_004dd1fc = 0x4d;
              gen_data_004dd200 = 4;
              gen_data_004dd204 = 1;
              gen_data_004dd208 = 0;
            }
            else
            {
              gen_u8_004dd218 = 0x4d;
              gen_data_004dd21c = 10;
              gen_data_004dd220 = 5;
              gen_data_004dd224 = 0;
            }

          }
          frame.slot_50 = 2;
          frame.slot_4e = 0;
          frame.slot_4c = 0;
          if ((*cursor) == '/')
            goto label_4;
          status = 2;
          while (1)
          {
            offset = offset + 1;
            *scan_ptr = (((u32) frame.slot_4c) + (status * 0xe10)) + (((u32) frame.slot_4e) * 0x3c);
            scan_ptr = scan_ptr + 7;
            if (offset == 2)
            {
              FUN_0037c990(gen_data_0056ee20);
              gen_data_0056ee28 = (u32) (gen_data_004dd214 != gen_data_004dd230);
              gen_data_0056ee24 = gen_data_004dd214;
              goto label_5;
            }
            flag = *cursor;
            if (flag != 'M')
              break;
            label_1:
            state = FUN_db26_003775d8(cursor, gen_str_004b2034, &frame.slot_4a, &frame.slot_44, &frame.slot_48, &frame.slot_44, &frame.slot_46, &frame.slot_44);

            status = (u32) frame.slot_4a;
            if ((((state != 3) || (status == 0)) || ((mode = (u32) frame.slot_48, 0xc < status))) || (((mode == 0) || (5 < mode)) || (6 < frame.slot_46)))
              goto label_5;
            *((s8 *) (scan_ptr + (-4))) = flag;
            frame.slot_4e = 0;
            cursor = cursor + frame.slot_44;
            frame.slot_50 = 2;
            scan_ptr[-3] = status;
            scan_ptr[-2] = mode;
            scan_ptr[-1] = (u32) frame.slot_46;
            frame.slot_4c = 0;
            if ((*cursor) == '/')
            {
              label_4:
              frame.slot_4c = 0;

              frame.slot_4e = 0;
              frame.slot_50 = 2;
              FUN_4339_003775d8(cursor, gen_str_004b2020, &frame.slot_50, &frame.slot_44, &frame.slot_4e, &frame.slot_44, &frame.slot_4c, &frame.slot_44);
              status = (u32) frame.slot_50;
            }
            else
            {
              status = 2;
            }
          }

        }
        while (1);
      }
    }
  }
  label_5:
  FUN_0037a8d0();

  return;
}
