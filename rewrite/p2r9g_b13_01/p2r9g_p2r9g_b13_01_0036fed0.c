/* GT PSP EBOOT 0x0036fed0 - leaf helper */
#include "p2r9g_b13_01.h"
void *p2r9g_p2r9g_b13_01_0036fed0(u16 *object, u16 *object2, s32 value3, void *value4)
{
  Frame_0036fed0 frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 state;
  u16 word;
  void *aux_ptr;
  void *cursor;
  u16 *temp_ptr;
  void *call_ptr;
  LocalView_p2r9g_b13_01_0036fed0_ptr2 *object_ptr;
  u8 *data_ptr;
  void *work_ptr;
  void *scan_ptr;
  cursor = 0;
  GT_STORE_P(frame.slot_12c[0] , (void *) value4);
  if (object2 <= object)
  {
    label_1:
    return GT_LOAD_P(u8, frame.slot_12c[(__UINTPTR_TYPE__) cursor]);

  }
  work_ptr = (void *) ((__INTPTR_TYPE__) 1);
  state = (u8) (*object);
  do
  {
    data_ptr = (u8 *) ((__INTPTR_TYPE__) ((u32) state));
    object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 1);
    scan_ptr = work_ptr;
    switch ((u32) ((__UINTPTR_TYPE__) data_ptr))
    {
      case 3:

      case 0xc:

      case 0xd:
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 5);
        break;

      case 6:

      case 0x19:

      case 0x1f:

      case 0x20:

      case 0x23:

      case 0x94:
        scan_ptr = ((u8 *) work_ptr) - 1;
        if (((s32) ((__INTPTR_TYPE__) scan_ptr)) < 0)
        goto label_2;
        GT_STORE_P(frame.slot_140 , (void *) GT_LOAD_P(u8, frame.slot_12c[(__UINTPTR_TYPE__) scan_ptr]));
        if (data_ptr == ((void *) ((__INTPTR_TYPE__) 0x1f)))
      {
        label_3:
        temp_ptr = (u16 *) ((__INTPTR_TYPE__) (-((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140)))));

      }
      else
        if (((u32) ((__UINTPTR_TYPE__) data_ptr)) < 0x20)
      {
        if (data_ptr == ((void *) ((__INTPTR_TYPE__) 6)))
        {
          label_4:
          temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140)->voidptr_0);

        }
        else
        {
          if (data_ptr != ((void *) ((__INTPTR_TYPE__) 0x19)))
            goto label_2;
          temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140);
          if (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140))) < 0)
            goto label_3;
        }
      }
      else
        if (data_ptr == ((void *) ((__INTPTR_TYPE__) 0x23)))
      {
        object_ptr = (void *) FUN_0036e7a4(object_ptr, &frame.slot_138);
        temp_ptr = (void *) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140))) + (u8 *) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_138));
      }
      else
        if (data_ptr == ((void *) ((__INTPTR_TYPE__) 0x94)))
      {
        state = object_ptr->u8_0;
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 2);
        if (state == 2)
        {
          temp_ptr = (u16 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140)->voidptr_0);
        }
        else
          if (state < 3)
        {
          if (state != 1)
            goto label_2;
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((u32) ((u8) ((__UINTPTR_TYPE__) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140)->voidptr_0)))));
        }
        else
        {
          if (state == 4)
            goto label_4;
          if (state != 8)
            goto label_2;
          temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140)->voidptr_0);
        }
      }
      else
      {
        temp_ptr = (u16 *) ((__INTPTR_TYPE__) (~((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140)))));
        if (data_ptr != ((void *) ((__INTPTR_TYPE__) 0x20)))
          goto label_2;
      }
        break;

      case 8:
        state = object_ptr->u8_0;
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 2);
        temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((u32) state));
        break;

      case 9:
        state = object_ptr->u8_0;
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 2);
        temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((s32) ((s8) state)));
        break;

      case 10:
        word = object_ptr->u16_0;
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 3);
        temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((u32) word));
        break;

      case 0xb:
        word = object_ptr->u16_0;
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 3);
        temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((s32) ((s16) word)));
        break;

      case 0xe:

      case 0xf:
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 9);
        break;

      case 0x10:
        object_ptr = (void *) FUN_0036e7a4(object_ptr, &frame.slot_140);
        temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140);
        break;

      case 0x11:
        object_ptr = (void *) FUN_cbb1_0036e7d8(object_ptr, &frame.slot_130);
        GT_STORE_P(frame.slot_140 , (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_130));
        temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140);
        break;

      case 0x12:
        if (((s32) ((__INTPTR_TYPE__) work_ptr)) < 1)
        goto label_2;
        temp_ptr = (void *) GT_LOAD_P(u8, frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 1]);
        break;

      case 0x13:
        work_ptr = ((u8 *) work_ptr) - 1;
        object = (void *) object_ptr;
        if (((s32) ((__INTPTR_TYPE__) work_ptr)) < 0)
      {
        FUN_00373b04();
      }
        goto label_5;

      case 0x14:
        if (((s32) ((__INTPTR_TYPE__) work_ptr)) < 2)
        goto label_2;
        temp_ptr = (void *) GT_LOAD_P(u8, frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 2]);
        break;

      case 0x15:
        GT_STORE_P(frame.slot_134 , (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) ((__INTPTR_TYPE__) ((u32) object_ptr->u8_0)));
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 2);
        if ((((s32) ((__INTPTR_TYPE__) work_ptr)) - 1) <= ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_134))))
        goto label_2;
        temp_ptr = (void *) GT_LOAD_P(u8, frame.slot_12c[(((u8 *) work_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_134))) + (-1)]);
        break;

      case 0x17:
        if (2 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
      {
        data_ptr = (void *) GT_LOAD_P(u8, frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 1]);
        scan_ptr = (void *) GT_LOAD_P(u8, frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 3]);
        GT_STORE_P(frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 1] , (void *) GT_LOAD_P(u8, frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 2]));
        GT_STORE_P(frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 2] , (void *) scan_ptr);
        GT_STORE_P(frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 3] , (void *) data_ptr);
        goto label_6;
      }

      default:
        label_2:
      FUN_00373b04();


      case 0x1a:

      case 0x1b:

      case 0x1c:

      case 0x1d:

      case 0x1e:

      case 0x21:

      case 0x22:

      case 0x24:

      case 0x25:

      case 0x26:

      case 0x27:

      case 0x29:

      case 0x2a:

      case 0x2b:

      case 0x2c:

      case 0x2d:

      case 0x2e:
        scan_ptr = ((u8 *) work_ptr) - 2;
        if (((s32) ((__INTPTR_TYPE__) scan_ptr)) < 0)
        goto label_2;
        call_ptr = (void *) GT_LOAD_P(u8, frame.slot_12c[(__UINTPTR_TYPE__) scan_ptr]);
        work_ptr = (void *) GT_LOAD_P(u8, frame.slot_12c[((s32) ((__INTPTR_TYPE__) work_ptr)) - 1]);
        switch ((u32) ((__UINTPTR_TYPE__) data_ptr))
      {
        case 0x1a:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) & ((u32) ((__UINTPTR_TYPE__) work_ptr))));
          break;

        case 0x1b:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) call_ptr)) / ((s32) ((__INTPTR_TYPE__) work_ptr))));
          if (work_ptr == 0)
        {
          GenTrap();
        }
          break;

        case 0x1c:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - ((u8 *) work_ptr)));
          break;

        case 0x1d:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) GenSrem((s32) ((__INTPTR_TYPE__) call_ptr), (s32) ((__INTPTR_TYPE__) work_ptr)));
          if (work_ptr == 0)
        {
          GenTrap();
        }
          break;

        case 0x1e:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) call_ptr)) * ((s32) ((__INTPTR_TYPE__) work_ptr))));
          break;

        default:
          goto label_2;

        case 0x21:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) | ((u32) ((__UINTPTR_TYPE__) work_ptr))));
          break;

        case 0x22:
          temp_ptr = (u16 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) work_ptr)));
          break;

        case 0x24:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) << (((u32) ((__UINTPTR_TYPE__) work_ptr)) & 0x1f)));
          break;

        case 0x25:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> (((u32) ((__UINTPTR_TYPE__) work_ptr)) & 0x1f)));
          break;

        case 0x26:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) call_ptr)) >> (((u32) ((__UINTPTR_TYPE__) work_ptr)) & 0x1f)));
          break;

        case 0x27:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) ^ ((u32) ((__UINTPTR_TYPE__) work_ptr))));
          break;

        case 0x29:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((u32) (call_ptr == work_ptr)));
          break;

        case 0x2a:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((((s32) (__INTPTR_TYPE__) work_ptr) < ((s32) (__INTPTR_TYPE__) call_ptr)) ^ 1));
          break;

        case 0x2b:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((u32) (((s32) (__INTPTR_TYPE__) call_ptr) < ((s32) (__INTPTR_TYPE__) work_ptr))));
          break;

        case 0x2c:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((((s32) (__INTPTR_TYPE__) call_ptr) < ((s32) (__INTPTR_TYPE__) work_ptr)) ^ 1));
          break;

        case 0x2d:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((u32) (((s32) (__INTPTR_TYPE__) work_ptr) < ((s32) (__INTPTR_TYPE__) call_ptr))));
          break;

        case 0x2e:
          temp_ptr = (u16 *) ((__INTPTR_TYPE__) ((u32) (call_ptr != work_ptr)));

      }

        break;

      case 0x28:
        work_ptr = ((u8 *) work_ptr) - 1;
        if ((-1) < ((s32) ((__INTPTR_TYPE__) work_ptr)))
      {
        word = object_ptr->u16_0;
        GT_STORE_P(frame.slot_134 , (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) ((__INTPTR_TYPE__) ((s32) ((s16) word))));
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object) + 3);
        if (GT_LOAD_P(u8, frame.slot_12c[(__UINTPTR_TYPE__) work_ptr]) != 0)
        {
          object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) (((u8 *) object_ptr) + ((s32) ((s16) word)));
        }
        goto label_6;
      }
        goto label_2;

      case 0x2f:
        word = object_ptr->u16_0;
        object_ptr = (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) ((((u8 *) object) + ((s32) ((s16) word))) + 3U);
        GT_STORE_P(frame.slot_134 , (LocalView_p2r9g_b13_01_0036fed0_ptr2 *) ((__INTPTR_TYPE__) ((s32) ((s16) word))));
        goto label_6;

      case 0x30:

      case 0x31:

      case 0x32:

      case 0x33:

      case 0x34:

      case 0x35:

      case 0x36:

      case 0x37:

      case 0x38:

      case 0x39:

      case 0x3a:

      case 0x3b:

      case 0x3c:

      case 0x3d:

      case 0x3e:

      case 0x3f:

      case 0x40:

      case 0x41:

      case 0x42:

      case 0x43:

      case 0x44:

      case 0x45:

      case 0x46:

      case 0x47:

      case 0x48:

      case 0x49:

      case 0x4a:

      case 0x4b:

      case 0x4c:

      case 0x4d:

      case 0x4e:

      case 0x4f:
        temp_ptr = (void *) (data_ptr - 0x30);
        break;

      case 0x50:

      case 0x51:

      case 0x52:

      case 0x53:

      case 0x54:

      case 0x55:

      case 0x56:

      case 0x57:

      case 0x58:

      case 0x59:

      case 0x5a:

      case 0x5b:

      case 0x5c:

      case 0x5d:

      case 0x5e:

      case 0x5f:

      case 0x60:

      case 0x61:

      case 0x62:

      case 99:

      case 100:

      case 0x65:

      case 0x66:

      case 0x67:

      case 0x68:

      case 0x69:

      case 0x6a:

      case 0x6b:

      case 0x6c:

      case 0x6d:

      case 0x6e:

      case 0x6f:
        cursor = data_ptr - 0x50;
        if (0x132 < ((u32) ((__UINTPTR_TYPE__) cursor)))
      {
        FUN_00373b04();
      }
        goto label_7;

      case 0x70:

      case 0x71:

      case 0x72:

      case 0x73:

      case 0x74:

      case 0x75:

      case 0x76:

      case 0x77:

      case 0x78:

      case 0x79:

      case 0x7a:

      case 0x7b:

      case 0x7c:

      case 0x7d:

      case 0x7e:

      case 0x7f:

      case 0x80:

      case 0x81:

      case 0x82:

      case 0x83:

      case 0x84:

      case 0x85:

      case 0x86:

      case 0x87:

      case 0x88:

      case 0x89:

      case 0x8a:

      case 0x8b:

      case 0x8c:

      case 0x8d:

      case 0x8e:

      case 0x8f:
        object_ptr = (void *) FUN_cbb1_0036e7d8(object_ptr, &frame.slot_134);
        cursor = data_ptr - 0x70;
        if (0x132 < ((u32) ((__UINTPTR_TYPE__) cursor)))
      {
        FUN_00373b04();
      }
        goto label_8;

      case 0x90:
        object_ptr = (void *) FUN_0036e7a4(object_ptr, &frame.slot_13c);
        cursor = (void *) ((__INTPTR_TYPE__) frame.slot_13c);
        if (0x132 < frame.slot_13c)
        goto label_2;
        label_7:
      if (gen_arru8_0056ebb4[(__UINTPTR_TYPE__) cursor] != '\x04')
        goto label_2;

        temp_ptr = (u16 *) ((__INTPTR_TYPE__) (*(GT_LOAD_P(u32, *((GT_PTR32(u32) *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) cursor)) * 4) + value3)))))));
        break;

      case 0x92:
        aux_ptr = (void *) FUN_0036e7a4(object_ptr, &frame.slot_13c);
        object_ptr = (void *) FUN_0036e7d8(aux_ptr, &frame.slot_134);
        cursor = (void *) ((__INTPTR_TYPE__) frame.slot_13c);
        if (0x132 < frame.slot_13c)
        goto label_2;
        label_8:
      if (gen_arru8_0056ebb4[(__UINTPTR_TYPE__) cursor] != '\x04')
        goto label_2;

        temp_ptr = (void *) (GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_134) + (*(GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) cursor)) * 4) + value3)))))));
        break;

      case 0x96:
        goto label_6;

    }

    GT_STORE_P(frame.slot_140 , (void *) temp_ptr);
    if (0x3f < ((u32) ((__UINTPTR_TYPE__) scan_ptr)))
      goto label_2;
    GT_STORE_P(frame.slot_12c[(__UINTPTR_TYPE__) scan_ptr] , (u8 *) GT_LOAD_P(LocalView_p2r9g_b13_01_0036fed0_ptr2, frame.slot_140));
    work_ptr = scan_ptr + 1;
    label_6:
    object = (void *) object_ptr;

    label_5:
    if (object2 <= object)
    {
      cursor = ((u8 *) work_ptr) - 1;
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) cursor)))
        goto label_1;
      goto label_2;
    }

    state = (u8) (*object);
  }
  while (1);
}
/* gt-local-literal: compiler-generated switch jump table */
