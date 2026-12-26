/* GT PSP EBOOT 0x002a2e38 - decode one binary-reader element and append it to an array */
#include "r5u_b7.h"

void r5u_b7_002a2e38(s8 is_signed, s32 format, R5uB7Cursor_002a2e38 *cursor_slot, R5uB7ArraySlot_002a2e38 *array_slot)
{
  s32 size;
  s32 little;
  s32 shift_index;
  u32 value32;
  u64 value64;
  u8 *cursor;
  u32 index;
  void *slot GT_SLOT_INIT;
  void *temp GT_SLOT_INIT;
  R5uB7Array_002a2e38 *array;

  size = 0;
  little = 0;
  value32 = 0;
  value64 = 0;
  switch (format - 0x42)
  {
    case 0:
    case 0x20:
      little = 1;
      size = 1;
      break;
    case 2:
    case 0x22:
      little = format == 100;
      size = 8;
      break;
    case 4:
    case 0x24:
      little = format == 0x66;
      size = 4;
      break;
    case 7:
    case 0x27:
      little = format == 0x69;
      size = 4;
      break;
    case 10:
    case 0x2a:
      little = format == 0x6c;
      size = 8;
      break;
    case 0x11:
    case 0x31:
      little = format == 0x73;
      size = 2;
      break;
    default:
      goto init;
  }
  cursor = GT_LOAD_P(u8, cursor_slot->f_0);
  for (index = 0; index < (u32)size; index++)
  {
    u8 byte = *cursor;
    cursor++;
    shift_index = little ? (s32)index : size - 1 - (s32)index;
    value64 |= (u64)byte << (shift_index * 8);
    GT_STORE_P(cursor_slot->f_0 , cursor);
  }
  value32 = (u32)value64;
init:
  slot = 0;
  r5u_callee_00272aa0(&slot);
  switch (format - 0x42)
  {
    case 0:
    case 0x20:
      temp = 0;
      if (is_signed == 0)
      {
        r5u_callee_002920c0(&temp, (s32)(s8)value32);
        r5u_callee_00257ad8(&slot, temp);
      }
      else
      {
        r5u_callee_002ad9b0(&temp, value32 & 0xffu);
        r5u_callee_00257ad8(&slot, temp);
      }
      break;
    case 2:
    case 0x22:
      temp = 0;
      r5u_callee_00287098(&temp, 0, (u32) value64, (u32) (value64 >> 32));
      r5u_callee_00257ad8(&slot, temp);
      r5u_callee_002579ec(&temp);
      goto append;
    case 4:
    case 0x24:
      temp = 0;
      r5u_callee_00283eec(&temp, r5u_b7_u32_as_float(value32));
      r5u_callee_00257ad8(&slot, temp);
      r5u_callee_002579ec(&temp);
      goto append;
    case 7:
    case 0x27:
      temp = 0;
      if (is_signed == 0)
      {
        r5u_callee_00281b1c(&temp, (s32)value32);
        r5u_callee_00257ad8(&slot, temp);
      }
      else
      {
        r5u_callee_0025ba8c(&temp, value32);
        r5u_callee_00257ad8(&slot, temp);
      }
      break;
    case 10:
    case 0x2a:
      temp = 0;
      if (is_signed == 0)
      {
        r5u_callee_0027f160(&temp, value64);
        r5u_callee_00257ad8(&slot, temp);
      }
      else
      {
        r5u_callee_00259ee8(&temp, gt_ptr_from_u32(0), (u32) value64, (u32) (value64 >> 32));
        r5u_callee_00257ad8(&slot, temp);
      }
      break;
    case 0x11:
    case 0x31:
      temp = 0;
      if (is_signed == 0)
      {
        r5u_callee_0026f34c(&temp, (s32)(s16)value32);
        r5u_callee_00257ad8(&slot, temp);
      }
      else
      {
        r5u_callee_002ac22c(&temp, value32 & 0xffffu);
        r5u_callee_00257ad8(&slot, temp);
      }
      break;
    default:
      goto append;
  }
  r5u_callee_002579ec(&temp);
append:
  array = GT_LOAD_P(R5uB7Array_002a2e38, array_slot->f_0);
  if (array == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aef98);
  }
  if (GT_LOAD_P(GT_PTR32(void), array->f_18) == GT_LOAD_P(GT_PTR32(void), array->f_1c))
  {
    r5u_callee_0038603c(&array->f_14, GT_LOAD_P(GT_PTR32(void), array->f_18), &slot);
  }
  else
  {
    if (GT_LOAD_P(GT_PTR32(void), array->f_18) != 0)
    {
      r5u_callee_00257a78(GT_LOAD_P(GT_PTR32(void), array->f_18), &slot);
      GT_STORE_P(array->f_18 , GT_LOAD_P(GT_PTR32(void), array->f_18) + 1);
    }
    else
    {
      GT_STORE_P(array->f_18 , GT_LOAD_P(GT_PTR32(void), array->f_18) + 1);
    }
  }
  r5u_callee_002579ec(&slot);
}
