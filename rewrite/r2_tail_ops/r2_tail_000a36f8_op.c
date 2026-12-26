/* GT PSP EBOOT 0x000a36f8 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

u32 r2_tail_000a36f8_op(GenObj_tail_arg0_c1d1a8 *arg, GenObj_tail_arg0_c1d1a8 *arg_b)
{
  u32 slot;
  s32 status;
  u32 slot_b;
  void *ref;
  s32 index;
  u8 *cursor;
  u8 *cursor2;
  slot_b = arg->f_4;
  slot = arg_b->f_4;
  if (((((slot_b << 0x18) | (((slot_b >> 8) & 0xff) << 0x10)) | (((slot_b >> 0x10) & 0xff) << 8)) | (slot_b >> 0x18)) == ((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18)))
  {
    if (arg->f_8 != arg_b->f_8)
    {
      return 0;
    }
    if (arg->f_9 != arg_b->f_9)
    {
      return 0;
    }
    if (arg->f_a != arg_b->f_a)
    {
      return 0;
    }
    if (arg->f_b != arg_b->f_b)
    {
      return 0;
    }
    index = 0;
    cursor = (((void *)( arg_b))) + 0x38;
    cursor2 = (((void *)( arg))) + 0x38;
    do
    {
      status = r2_fn_0012e494(cursor2, cursor);
      index = index + 1;
      cursor2 = cursor2 + 0x180;
      cursor = cursor + 0x180;
      if (status == 0)
      {
        return 0;
      }
    }
    while (index != 3);
    ref = r2_fn_0015432c((((void *)( arg))) + 0xc, (((void *)( arg_b))) + 0xc);
    if (ref == 0)
    {
      return 0;
    }
    if (arg->f_2c != arg_b->f_2c)
    {
      return 0;
    }
    if (arg->f_2d != arg_b->f_2d)
    {
      return 0;
    }
    if (arg->f_2e != arg_b->f_2e)
    {
      return 0;
    }
    if (arg->f_2f != arg_b->f_2f)
    {
      return 0;
    }
    slot = arg_b->f_30;
    slot_b = arg->f_30;
    if (((((slot_b << 0x18) | (((slot_b >> 8) & 0xff) << 0x10)) | (((slot_b >> 0x10) & 0xff) << 8)) | (slot_b >> 0x18)) != ((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18)))
    {
      return 0;
    }
    if ((((u16)( ((arg->f_4b8 << 8) | (arg->f_4b8 >> 8))))) != (((u16)( ((arg_b->f_4b8 << 8) | (arg_b->f_4b8 >> 8))))))
    {
      return 0;
    }
    if ((((u16)( ((arg->f_4ba << 8) | (arg->f_4ba >> 8))))) != (((u16)( ((arg_b->f_4ba << 8) | (arg_b->f_4ba >> 8))))))
    {
      return 0;
    }
    if ((((u16)( ((arg->f_4bc << 8) | (arg->f_4bc >> 8))))) != (((u16)( ((arg_b->f_4bc << 8) | (arg_b->f_4bc >> 8))))))
    {
      return 0;
    }
    if ((((u16)( ((arg->f_4be << 8) | (arg->f_4be >> 8))))) != (((u16)( ((arg_b->f_4be << 8) | (arg_b->f_4be >> 8))))))
    {
      return 0;
    }
    if (arg->f_4d0 == arg_b->f_4d0)
    {
      return 1;
    }
  }
  return 0;
}
