/* GT PSP EBOOT 0x0010f570 - leaf helper */
#include "p2r6_b04_00.h"
void p2r6_p2r6_b04_00_0010f570(Arg0Object_cc580c *value)
{
  u8 *value_bytes = (u8 *) value;
  u8 *cursor;
  LocalView_p2r6_b04_00_0010f570_ptr *object_ptr;
  void *scan_ptr;
  u8 *walk_ptr;
  FUN_0010f52c(value);
  cursor = ((void *) value) + 0x900;
  if (value == ((void *) ((__INTPTR_TYPE__) (-0x800))))
  {
    object_ptr = 0;
  }
  else
  {
    while (walk_ptr = cursor + (-0x40), cursor != (((void *) value) + 0x800))
    {
      object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0xc)))));
      if (object_ptr == 0)
      {
        label_1:
        object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x14)))));

      }
      else
      {
        scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
        GT_STORE_P(object_ptr->ptr_4 , scan_ptr + (-1));
        if (scan_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
          GT_STORE_P(object_ptr->ptr_8 , scan_ptr + (-1));
          if (scan_ptr == ((void *) 1))
          {
            GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            goto label_1;
          }
          object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x14)))));
        }
        else
        {
          object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x14)))));
        }
      }
      if (object_ptr == 0)
      {
        label_2:
        object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x24)))));

      }
      else
      {
        scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
        GT_STORE_P(object_ptr->ptr_4 , scan_ptr + (-1));
        if (scan_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
          GT_STORE_P(object_ptr->ptr_8 , scan_ptr + (-1));
          if (scan_ptr == ((void *) 1))
          {
            GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            goto label_2;
          }
          object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x24)))));
        }
        else
        {
          object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x24)))));
        }
      }
      if (object_ptr == 0)
      {
        label_3:
        object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x34)))));

      }
      else
      {
        scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
        GT_STORE_P(object_ptr->ptr_4 , scan_ptr + (-1));
        if (scan_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
          GT_STORE_P(object_ptr->ptr_8 , scan_ptr + (-1));
          if (scan_ptr == ((void *) 1))
          {
            GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            goto label_3;
          }
          object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x34)))));
        }
        else
        {
          object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-0x34)))));
        }
      }
      cursor = walk_ptr;
      if ((object_ptr != 0) && ((walk_ptr = GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , walk_ptr + (-1)), walk_ptr == ((void *) 1))))
      {
        GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        walk_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , walk_ptr + (-1));
        if (walk_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
    }

    object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_110);
  }
  if (object_ptr == 0)
  {
    label_4:
    object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_108);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_4;
      }
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_108);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_108);
    }
  }
  if (object_ptr == 0)
  {
    label_5:
    object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_100);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_5;
      }
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_100);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_100);
    }
  }
  if (object_ptr == 0)
  {
    label_6:
    object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_f8);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_6;
      }
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_f8);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_f8);
    }
  }
  if (object_ptr == 0)
  {
    label_7:
    object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_f0);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_7;
      }
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_f0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_f0);
    }
  }
  if ((object_ptr != 0) && ((cursor = GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  cursor = ((void *) value) + 0xe4;
  walk_ptr = ((void *) value) + 0xec;
  if (cursor != 0)
  {
    while (scan_ptr = walk_ptr + (-8), walk_ptr != cursor)
    {
      object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (walk_ptr + (-4)))));
      walk_ptr = scan_ptr;
      if ((object_ptr != 0) && ((scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , scan_ptr + (-1)), scan_ptr == ((void *) 1))))
      {
        GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , scan_ptr + (-1));
        if (scan_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
    }

  }
  if (value != ((void *) ((__INTPTR_TYPE__) (-0xdc))))
  {
    while (walk_ptr = cursor + (-8), cursor != (((void *) value) + 0xdc))
    {
      object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-4)))));
      cursor = walk_ptr;
      if ((object_ptr != 0) && ((walk_ptr = GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , walk_ptr + (-1)), walk_ptr == ((void *) 1))))
      {
        GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        walk_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , walk_ptr + (-1));
        if (walk_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
    }

  }
  object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_d8);
  if ((object_ptr != 0) && ((cursor = GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  FUN_002b5194(((void *) value) + 0xb0);
  FUN_002b5194((Arg0Object_cc580c *) (value_bytes + 0x8c));
  FUN_002b5194((Arg0Object_cc580c *) (value_bytes + 0x68));
  FUN_002b5194((Arg0Object_cc580c *) (value_bytes + 0x44));
  object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_40);
  if (object_ptr != 0)
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_38);
      goto label_8;
    }
    GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_38);
      goto label_8;
    }
    GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  object_ptr = GT_LOAD_P(LocalView_p2r6_b04_00_0010f570_ptr, value->ptr_38);
  label_8:
  if ((object_ptr != 0) && ((cursor = GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0010f570_1, GT_LOAD_P(Vtable_0010f570_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }

  sceKernelDeleteLwMutex_00324dc4(value);
  return;
}
