/* GT PSP EBOOT 0x0001cdf8 - leaf helper */
#include "gen_sg2_t2.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void fn_str_onappeared_0001cdf8(GenObj_sg2_t2_arg0_69836d *object)
{
  GenFrame_0001cdf8 frame;
  s32 state;
  void *handle;
  u32 *handle2;
  GenObj_sg2_t2_0001cdf8_ptr2 *entry;
  state = gen_callee_52595e_0001cb14();
  if (state == 0)
  {
    return;
  }
  state = gen_callee_4c931f_0001cac0();
  if (state == 0)
  {
    return;
  }
  gen_callee_0f94bd_00294c1c(&frame.f_38, 8);
  switch (object->f_0)
  {
    case 2:
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_38)->f_14_ptr1);
      gen_callee_58c36d_00281b1c(&frame.f_3c, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, object->f_14)->f_0);
      if (((void *) entry) != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(entry, frame.f_3c);
    }
      gen_callee_4d4779_002579ec(&frame.f_3c);
      gen_callee_ab1b32_0001cd1c(gen_str_00495418, &frame.f_38);
      break;

    case 3:
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_38)->f_14_ptr1);
      gen_callee_d3fae7_00229ce0(&frame.f_40, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, object->f_14));
      if (((void *) entry) != (&frame.f_40))
    {
      gen_callee_a4acde_00257ad8(entry, frame.f_40);
    }
      gen_callee_4d4779_002579ec(&frame.f_40);
      gen_callee_ab1b32_0001cd1c(gen_str_0049542c, &frame.f_38);
      break;

    case 4:
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_38)->f_14_ptr1);
      gen_callee_7cab50_00381eb8(&frame.f_50, object->f_4, frame.f_5c);
      gen_callee_90caa8_002692d4(&frame.f_4c, &frame.f_50);
      if (((void *) entry) != (&frame.f_4c))
    {
      gen_callee_a4acde_00257ad8(entry, frame.f_4c);
    }
      gen_callee_4d4779_002579ec(&frame.f_4c);
      if (((GT_LOAD_P(u8, frame.f_50) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_50) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_50) + (-0xc), &frame.f_5f);
    }
      gen_callee_ab1b32_0001cd1c(gen_str_00495558, &frame.f_38);
      break;

    case 5:
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_38)->f_14_ptr1);
      gen_callee_7cab50_00381eb8(&frame.f_58, object->f_4, &frame.f_5d);
      gen_callee_90caa8_002692d4(&frame.f_54, &frame.f_58);
      if (((void *) entry) != (&frame.f_54))
    {
      gen_callee_a4acde_00257ad8(entry, frame.f_54);
    }
      gen_callee_4d4779_002579ec(&frame.f_54);
      if (((GT_LOAD_P(u8, frame.f_58) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_58) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_58) + (-0xc), &frame.f_60);
    }
      gen_callee_ab1b32_0001cd1c(gen_str_00495564, &frame.f_38);
      break;

    case 0x20:
      entry = GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, object->f_14);
      GT_STORE_P(frame.f_34 , (void *) gen_arru8_00570fdc);
      switch (entry->f_0)
    {
      default:
        goto label_1;

      case 1:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_0049543c, 0x14);
        break;

      case 2:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_00495454, 0x16);
        break;

      case 3:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_0049546c, 0x14);
        break;

      case 4:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_00495484, 0x13);
        break;

      case 5:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_00495498, 0x15);
        break;

      case 6:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_004954b0, 0x15);
        break;

      case 7:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_004954c8, 0x1a);
        break;

      case 8:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_004954e4, 0x16);
        break;

      case 10:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_004954fc, 0x12);
        break;

      case 0xb:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_00495510, 0x13);
        break;

      case 0xd:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_00495524, 0x1a);
        break;

      case 0xe:
        gen_callee_557814_003864c0(&frame.f_34, gen_str_00495540, 0x14);

    }

      handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_38)->f_14_ptr1);
      gen_callee_3c7537_00259ee8(&frame.f_44, 0, ((u32 *) entry)[2], ((u32 *) entry)[3]);
      if (handle2 != (&frame.f_44))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_44);
    }
      gen_callee_4d4779_002579ec(&frame.f_44);
      if (0 < ((s32) entry->f_10))
    {
      handle = gen_callee_c7880b_003275e0(entry->f_10);
      gen_callee_4306e1_00375a88(handle, GT_LOAD_P(u32, entry->f_14), entry->f_10);
      gen_callee_ffb4f8_00240d9c(frame.f_30, handle, entry->f_10, 1);
      handle2 = ((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_38)->f_14_ptr1)) + 4;
      if (handle2 != frame.f_30)
      {
        gen_callee_421647_00257ad8(handle2, frame.f_30[0]);
      }
      gen_callee_3403e7_002579ec(frame.f_30);
    }
      handle2 = ((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_38)->f_14_ptr1)) + 8;
      gen_callee_58c36d_00281b1c(&frame.f_48, entry->f_4);
      if (handle2 != (&frame.f_48))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_48);
    }
      gen_callee_4d4779_002579ec(&frame.f_48);
      gen_callee_ab1b32_0001cd1c(GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_34), &frame.f_38);
      entry = ((void *) GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_34)) + (-0xc);
      if ((((void *) entry) != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(GenObj_sg2_t2_0001cdf8_ptr2, frame.f_34)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(entry, &frame.f_5e);
    }

  }

  label_1:
  gen_callee_4d4779_002579ec(&frame.f_38);

  return;
}
