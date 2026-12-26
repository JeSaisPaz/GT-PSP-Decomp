/* GT PSP EBOOT 0x00303fb4 - leaf helper */
#include "p2r5_b12_00.h"
u32 fn_str_hbinaryreader_00303fb4(VtableObject_p2r5_b12_00_000a7d7c *value, void *value2)
{
  u32 word;
  u32 data_word;
  VtableObject_p2r5_b12_00_000a7d7c *object_ptr;
  VtableObject_p2r5_b12_00_000a7d7c *item_ptr;
  void *cursor;
  void *scan_ptr;
  float value_f;
  float scale_f;
  u32 result;
  float ratio_f;
  s64 log_value;
  FUN_003336b4(gen_str_004b0b14, 0, 0, 0, 0, 0, 0, 0);
  if (value2 != 0)
  {
    scan_ptr = 0;
    item_ptr = (void *) value;
    do
    {
      FUN_003336b4(gen_arru8_004b0b1c, 0, 0, 0, 0, 0, 0, 0);
      cursor = 0;
      data_word = value->u32_6c;
      object_ptr = (void *) value;
      while (1)
      {
        word = item_ptr->u32_6c;
        cursor = cursor + 1;
        ratio_f = 0.0f;
        if ((word & 0x3ff000) == (data_word & 0x3ff000))
        {
          value_f = (float) thunk_FUN_3e18_003b7ec4(((void *) item_ptr) + 0x30, object_ptr);
          scale_f = (float) thunk_FUN_3e18_003b7ec4(((void *) item_ptr) + 0x3c, ((void *) object_ptr) + 0xc);
          data_word = object_ptr->u32_6c;
          word = item_ptr->u32_6c;
          ratio_f = GenAddF(GenAddF(value_f, scale_f), ratio_f);
        }
        if (((word & 0x3fffff) >> 0xc) == (data_word >> 0x16))
        {
          value_f = (float) thunk_FUN_3e18_003b7ec4(((void *) item_ptr) + 0x30, ((void *) object_ptr) + 0x18);
          scale_f = (float) thunk_FUN_3e18_003b7ec4(((void *) item_ptr) + 0x3c, (VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) object_ptr) + 0x24));
          data_word = object_ptr->u32_6c;
          word = item_ptr->u32_6c;
          ratio_f = GenAddF(ratio_f, GenAddF(value_f, scale_f));
        }
        if ((word >> 0x16) == ((data_word & 0x3fffff) >> 0xc))
        {
          value_f = (float) thunk_FUN_3e18_003b7ec4((VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) item_ptr) + 0x48), object_ptr);
          scale_f = (float) thunk_FUN_3e18_003b7ec4((VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) item_ptr) + 0x54), (VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) object_ptr) + 0xc));
          ratio_f = GenAddF(ratio_f, GenAddF(value_f, scale_f));
        }
        if ((item_ptr->u32_6c & 0xffc00000) == (object_ptr->u32_6c & 0xffc00000))
        {
          value_f = (float) thunk_FUN_3e18_003b7ec4((VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) item_ptr) + 0x48), (VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) object_ptr) + 0x18));
          scale_f = (float) thunk_FUN_3e18_003b7ec4((VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) item_ptr) + 0x54), (VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) object_ptr) + 0x24));
          ratio_f = GenAddF(ratio_f, GenAddF(value_f, scale_f));
        }
        log_value = FUN_f684_0036cf28(ratio_f);
        FUN_003336b4(gen_arru8_004b0b20, 0, (u32) log_value, (u32) (((u64) log_value) >> 32), 0, 0, 0, 0);
        if (value2 == cursor)
          break;
        data_word = object_ptr->u32_dc;
        object_ptr = (VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) object_ptr) + 0x70);
      }

      scan_ptr = scan_ptr + 1;
      FUN_003336b4(gen_arru8_004b0b28, 0, 0, 0, 0, 0, 0, 0);
      item_ptr = (VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) item_ptr) + 0x70);
    }
    while (value2 != scan_ptr);
  }
  FUN_003336b4(gen_arru8_004b0b2c, 0, 0, 0, 0, 0, 0, 0);
  if (value2 != 0)
  {
    item_ptr = 0;
    result = value->u32_64;
    while (1)
    {
      item_ptr = (VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) item_ptr) + 1);
      log_value = FUN_5ca4_0036cf28(GenBitsF32(result));
      FUN_003336b4(gen_arru8_004b0b20, 0, (u32) log_value, (u32) (((u64) log_value) >> 32), 0, 0, 0, 0);
      if (value2 == item_ptr)
        break;
      result = value->u32_d4;
      value = (VtableObject_p2r5_b12_00_000a7d7c *) (((u8 *) value) + 0x70);
    }

  }
  return FUN_003336b4(gen_tbl_004b0b34, 0, 0, 0, 0, 0, 0, 0);
}
