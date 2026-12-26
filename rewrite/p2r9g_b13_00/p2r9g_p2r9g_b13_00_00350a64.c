/* GT PSP EBOOT 0x00350a64 - leaf helper */
#include "p2r9g_b13_00.h"
s32 p2r9g_p2r9g_b13_00_00350a64(Arg0Object_c6d155 *value, u32 value2)
{
  LocalView_p2r9g_b13_00_00350a64_ptr *object_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b13_00_00350a64_tmp2 *item_ptr;
  void *cursor;
  void *scan_ptr;
  void *temp_ptr;
  s32 state;
  LocalView_p2r9g_b13_00_00350a64_tmp7 *node_ptr;
  void *call_ptr;
  LocalView_p2r9g_b13_00_00350a64_tmp9 *record_ptr;
  s32 offset;
  LocalView_p2r9g_b13_00_00350a64_ptr2 *owner_ptr;
  s32 delta;
  GT_PTR32(struct LocalView_p2r9g_b13_00_NestedView_00350a64_2) buffer[513];
  owner_ptr = (LocalView_p2r9g_b13_00_00350a64_ptr2 *) (void *) (buffer + 1);
  delta = 0;
  state = value->s32_10;
  if (0 < state)
  {
    record_ptr = 0;
    node_ptr = (void *) (&value->s32_10);
    do
    {
      record_ptr = ((void *) record_ptr) + 1;
      if ((GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_00350a64_1, node_ptr->ptr_c) != 0) && (value2 <= ((u32) (value->s32_8 - node_ptr->s32_18))))
      {
        GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_00350a64_1, node_ptr->ptr_c)->u32_10 = 0;
        FUN_00350940(value, &node_ptr->ptr_c);
        delta = delta + 1;
        state = value->s32_10;
      }
      node_ptr = ((void *) node_ptr) + 0x1c;
    }
    while (((u32) ((__UINTPTR_TYPE__) record_ptr)) < ((u32) state));
    node_ptr = 0;
    if (0 < state)
    {
      offset = 0;
      record_ptr = (void *) (&value->s32_10);
      do
      {
        call_ptr = ((void *) record_ptr) + 0xc;
        if (record_ptr->s32_24 != 0)
        {
          if (node_ptr == 0)
          {
            GT_STORE_P(owner_ptr->ptr_0 , (void *) call_ptr);
          }
          else
          {
            item_ptr = (LocalView_p2r9g_b13_00_00350a64_tmp2 *) (((u8 *) node_ptr) + (-1));
            cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
            if (((s32) (((u32) ((__UINTPTR_TYPE__) item_ptr)))) < 1)
            {
              scan_ptr = 0;
            }
            else
            {
              scan_ptr = 0;
              temp_ptr = item_ptr;
              do
              {
                aux_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) item_ptr)) / 2));
                if (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_00350a64_2, buffer[(__UINTPTR_TYPE__) ((void *) (((u8 *) aux_ptr) + 1))])->voidptr_4) < cursor)
                {
                  scan_ptr = ((u8 *) aux_ptr) + 1;
                  aux_ptr = temp_ptr;
                }
                item_ptr = ((u32) ((__UINTPTR_TYPE__) aux_ptr)) + scan_ptr;
                temp_ptr = aux_ptr;
              }
              while (((s32) (__INTPTR_TYPE__) (scan_ptr)) < ((s32) (__INTPTR_TYPE__) (aux_ptr)));
            }
            scan_ptr = ((u32) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_00350a64_2, buffer[(__UINTPTR_TYPE__) (scan_ptr + 1)])->voidptr_4) < cursor)) + scan_ptr;
            if (scan_ptr != 0)
            {
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_00350a64_2, buffer[(__UINTPTR_TYPE__) scan_ptr]);
              if (cursor != (GT_LOAD_P(u8, item_ptr->ptr_8) + item_ptr->s32_4))
                goto label_1;
              GT_STORE_P(item_ptr->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, item_ptr->ptr_8)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, record_ptr->ptr_14))))));
              label_2:
              FUN_003508e4(value, call_ptr);

              FUN_00350858(value, call_ptr);
              state = value->s32_10;
              goto label_3;
            }
            label_1:
            if (((s32) (__INTPTR_TYPE__) (scan_ptr)) < ((s32) (__INTPTR_TYPE__) (((void *) node_ptr))))
            {
              object_ptr = (LocalView_p2r9g_b13_00_00350a64_ptr *) (void *) gt_ptr_from_u32(gt_u32_from_ptr(buffer) + (u32) gt_u32_from_ptr(scan_ptr) * 4 + 4);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_00350a64_tmp2, object_ptr->ptr_0);
              temp_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_14);
              if ((((u32) ((__UINTPTR_TYPE__) temp_ptr)) + cursor) == GT_LOAD_P(void, item_ptr->voidptr_4))
              {
                GT_STORE_P(item_ptr->ptr_4 , (void *) cursor);
                GT_STORE_P(item_ptr->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, item_ptr->ptr_8)) + (u32) (__UINTPTR_TYPE__) temp_ptr))));
                goto label_2;
              }
              item_ptr = 0;
              do
              {
                temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_00350a64_tmp2, object_ptr->ptr_0);
                item_ptr = (LocalView_p2r9g_b13_00_00350a64_tmp2 *) (((u8 *) item_ptr) + 1);
                GT_STORE_P(object_ptr->ptr_0 , (void *) call_ptr);
                object_ptr = (LocalView_p2r9g_b13_00_00350a64_ptr *) (((u8 *) object_ptr) + 4);
                call_ptr = temp_ptr;
              }
              while (((void *) ((__INTPTR_TYPE__) (((u8 *) node_ptr) - ((u8 *) scan_ptr)))) != ((void *) ((u8 *) item_ptr)));
              GT_STORE_P(owner_ptr->ptr_0 , (void *) temp_ptr);
            }
            else
            {
              GT_STORE_P(owner_ptr->ptr_0 , (void *) call_ptr);
            }

          }
          node_ptr = (void *) (((u8 *) node_ptr) + 1);
          owner_ptr = owner_ptr + 1;
        }
        label_3:
        offset = offset + 1;

        record_ptr = ((void *) record_ptr) + 0x1c;
      }
      while (offset < state);
    }
  }
  return delta;
}
