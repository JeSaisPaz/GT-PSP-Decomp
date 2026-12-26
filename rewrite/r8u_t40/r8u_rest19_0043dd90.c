/* GT PSP EBOOT 0x0043dd90 - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r8u_rest19_0043dd90(u32 value, GenObj_rest19_arg1_c58012 *object2, u32 value3, GenObj_rest19_arg3_439950 *value4, GenObj_rest19_arg4_5a53ff *object5, s32 value6)
{
  GenFrame_0043dd90 frame;
  u8 word;
  u8 word2;
  u8 word3;
  u8 word4;
  u8 state;
  u16 state2;
  u32 state3;
  GenObj_rest19_0043dd90_ptr *entry;
  u32 word5;
  s32 offset;
  GenObj_rest19_0043dd90_ptr2 *entry2;
  u16 *handle;
  GenObj_rest19_0043dd90_ptr4 *entry3;
  float fvalue;
  (void) value;
  entry2 = GT_LOAD_P(GenObj_rest19_0043dd90_ptr2, object5->f_0);
  offset = value4->f_c;
  word = entry2->f_0;
  handle = (u16 *) R8U_P(R8U_P(R8U_A((void *) entry2) + 1));
  GT_STORE_P(object5->f_0_ptr5 , (void *) handle);
  switch (word)
  {
    case 0:
      word5 = 0;
      break;

    case 2:

    case 7:

    case 0x1d:

    case 0x2d:

    case 0x2e:

    case 0x2f:

    case 0x31:

    case 0x32:

    case 0x33:

    case 0x34:

    case 0x35:

    case 0x41:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr5 , (void *) (&entry2->f_3));
      break;

    case 3:
      state2 = *handle;
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr5 , (void *) (&entry2->f_2));
      object2->f_4 = (u32) ((u8) state2);
      break;

    case 4:
      state = (u8) (*handle);
      word = entry2->f_2;
      entry2 = (void *) (&entry2->f_3);
      goto label_1;

    case 5:
      state2 = *handle;
      GT_STORE_P(object5->f_0_ptr5 , (void *) (&entry2->f_3));
      state = entry2->f_3;
      GT_STORE_P(object5->f_0_ptr5 , (void *) (&entry2->f_4));
      if (((s16) state2) < 10000)
    {
      label_2:
      state3 = 0;

    }
    else
      if (state2 == 10000)
    {
      state3 = 1;
      if (gen_data_005432b0 != 1)
      {
        if (value6 == 5)
        {
          state3 = 2;
        }
        else
        {
          state3 = 0;
        }
      }
    }
    else
      if (state2 == 0x2711)
    {
      if ((value6 == 1) || (value6 == 4))
      {
        state3 = 1;
      }
      else
        if (value6 == 2)
      {
        state3 = 2;
      }
      else
      {
        state3 = 0;
      }
    }
    else
    {
      state3 = 0;
      if ((state2 == 0x2712) && ((state3 = 1, gen_data_00543268 != 0)))
      {
        if (gen_data_00543264 != 1)
          goto label_2;
        state3 = 2;
      }
    }
      if (state <= state3)
    {
      GT_STORE_P(object5->f_0_ptr5 , R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry2) + 4))) + (((u32) state) * 2)));
      return 1;
    }
      goto label_3;

    case 6:

    case 0xd:

    case 0x1a:

    case 0x22:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr5 , R8U_P(R8U_A((void *) entry2) + 2));
      break;

    case 8:
      fvalue = 0.0f;
      if (gen_u8_004dca0d != '\0')
    {
      entry = GT_LOAD_P(GenObj_rest19_0043dd90_ptr, value4->f_4);
      if (entry == 0)
      {
        state = entry2->f_4;
        label_4:
        frame.f_40 = (((((u32) state) * 0x1000000) + (((u32) ((u8) entry2->f_3)) * 0x10000)) + (((u32) ((u8) entry2->f_2)) * 0x100)) + ((u32) ((u8) (*handle)));

        frame.f_3c = (((((u32) ((u8) entry2->f_8)) * 0x1000000) + (((u32) ((u8) entry2->f_7)) * 0x10000)) + (((u32) ((u8) entry2->f_6)) * 0x100)) + ((u32) ((u8) entry2->f_5));
        frame.f_38 = (((((u32) ((u8) entry2->f_c)) * 0x1000000) + (((u32) ((u8) entry2->f_b)) * 0x10000)) + (((u32) ((u8) entry2->f_a)) * 0x100)) + ((u32) ((u8) entry2->f_9));
        entry = (void *) (&frame.f_40);
      }
      else
      {
        entry = (GenObj_rest19_0043dd90_ptr *) GT_LOAD_FN(GenVfn_0043dd90_2, GT_LOAD_P(GenVt_0043dd90_ptr, entry->f_0)->f_14)(entry, entry, value3, 0, object2, gt_ptr_from_u32(value6), 0.0f);
        if (entry == 0)
        {
          state = entry2->f_4;
          goto label_4;
        }
      }
      state = entry2->f_10;
      word2 = entry2->f_f;
      word3 = entry2->f_e;
      word4 = entry2->f_d;
      fvalue = (float) gen_callee_25a96d_0035020c(entry, gen_data_004dca08);
      handle = (void *) GT_LOAD_P(GenObj_rest19_0043dd90_ptr2, object5->f_0);
      fvalue = GenMulF(GenMulF(gt_fpu_from_bits((((((u32) state) * 0x1000000) + (((u32) word2) * 0x10000)) + (((u32) word3) * 0x100)) + ((u32) word4)), fvalue), 1000.0f);
    }
      handle = R8U_P(R8U_A((void *) handle) + 16);
      GT_STORE_P(object5->f_0_ptr5 , (void *) handle);
      if (GT_LOAD_P(GenObj_rest19_0043dd90_ptr, value4->f_4) == 0)
    {
      offset = gen_callee_c91b6c_002f426c(fvalue);
    }
    else
    {
      offset = GT_LOAD_FN(GenVfn_0043dd90_1, GT_LOAD_P(GenVt_0043dd90_obj1, ((GenObj_rest19_0043dd90_obj1 *) GT_LOAD_P(GenObj_rest19_0043dd90_ptr, value4->f_4))->f_0)->f_18)(((GenObj_rest19_0043dd90_obj1 *) GT_LOAD_P(GenObj_rest19_0043dd90_ptr, value4->f_4)));
      handle = (void *) GT_LOAD_P(GenObj_rest19_0043dd90_ptr2, object5->f_0);
    }
      if (((s32) ((u32) ((u8) (*handle)))) <= offset)
    {
      offset = ((u8) (*handle)) - 1;
    }
      entry3 = (GenObj_rest19_0043dd90_ptr4 *) R8U_P(R8U_P((((s32) R8U_A(handle)) + (offset * 2)) + 1));
      GT_STORE_P(object5->f_0_ptr5 , (void *) entry3);
      goto label_5;

    case 9:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr5 , R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry2) + ((u8) (*handle))))) + 2));
      break;

    case 10:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr5 , R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry2) + ((s16) (*handle))))) + 3));
      break;

    case 0xb:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr5 , R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry2) + (((u32) ((u8) (*handle))) * 0xc)))) + 4));
      break;

    case 0x10:

    case 0x11:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr5 , R8U_P(R8U_A((void *) entry2) + 0x41));
      break;

    case 0x12:

    case 0x13:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr5 , R8U_P(R8U_A((void *) entry2) + 0xd));
      break;

    case 0x14:

    case 0x37:

    case 0x38:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 0x11));
      break;

    case 0x15:

    case 0x16:

    case 0x17:

    case 0x2b:

    case 0x42:

    case 0x43:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 5));
      break;

    case 0x25:

    case 0x39:

    case 0x3a:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 9));
      break;

    case 0x36:
      state2 = *handle;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 3));
      state3 = *((u32 *) R8U_P(R8U_P((((u32) state2) * 4) + offset)));
      state = entry2->f_3;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 4));
      if ((((s32) ((u32) state)) <= ((s32) state3)) || (((s32) state3) < 0))
    {
      GT_STORE_P(object5->f_0_ptr1 , R8U_P((R8U_A(entry2) + 4) + (((u32) state) * 2)));
      return 1;
    }
      label_3:
    entry3 = R8U_P((R8U_A(entry2) + (state3 * 2)) + 4);

      GT_STORE_P(object5->f_0_ptr5 , (void *) entry3);
      label_5:
    word5 = 1;

      GT_STORE_P(object5->f_0_ptr2 , R8U_P((R8U_A(entry3) + entry3->f_0) + 2));
      break;

    case 0x3b:
      state2 = *handle;
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 3));
      object2->f_4 = (u32) ((u8) state2);
      break;

    case 0x3c:
      word = entry2->f_2;
      state = (u8) (*handle);
      entry2 = R8U_P(R8U_A(entry2) + 5);
      label_1:
    word5 = 1;

      GT_STORE_P(object5->f_0_ptr1 , entry2);
      object2->f_4 = (u32) ((((u32) (((u32) word) & 255)) << 8) | (((u32) state) & 255));
      break;

    case 0x3e:
      state2 = *handle;
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 3));
      object2->f_0 = (s32) ((s16) state2);
      break;

    case 0x44:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 0x19));
      break;

    case 0x45:
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 2));

    default:
      word5 = 1;
      break;

    case 0x47:
      word5 = 1;
      object2->f_0 = -1;
      break;

    case 0x48:
      word5 = 1;
      GT_STORE_P(object5->f_0_ptr1 , R8U_P(R8U_A(entry2) + 4));

  }

  return word5;
}
