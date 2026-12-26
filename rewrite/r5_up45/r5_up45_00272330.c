/* GT PSP EBOOT 0x00272330 - parse script text tokens into vectors. */
#include "r5_up45.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up45_00272330(void *source, GenObj_up45_arg1_697571 *source_object)
{
  GenFrame_00272330 frame;
  s32 byte_position;
  u32 status;
  u8 *data_ptr;
  u32 *frame_ptr;
  s8 *node;
  s8 *next_node;
  s32 ch;

  frame.f_40 = 0;
  frame.f_3c = 0;
  frame.f_38 = 0;
  node = GT_LOAD_P(s8, source_object->f_0);
  do
  {
    ch = *node;
label_1:
    if (ch == 0)
    {
      callee_2fcdb3_002720b4(source, &frame.f_40);
      callee_00420f04(frame.f_40, frame.f_3c, &frame.f_50);
      if (frame.f_40 != 0)
      {
        callee_00257c54(gt_ptr_from_u32((u32) frame.f_40), ((frame.f_38 - frame.f_40) >> 2) << 2, 4);
      }
      return;
    }

    GT_STORE_P(frame.f_44 , gen_arru8_00570fdc);
    next_node = node;
    while (1)
    {
      ch = *next_node;
      byte_position = ch;
      if ((((((ch != '\f') && (ch != ' ')) && (ch != '\n')) && (ch != '\r')) && (ch != '\t')) && (ch != '\v'))
        break;
      next_node = next_node + 1;
    }

    if ((((byte_position - 0x41U) < 0x1a) || ((byte_position - 0x61U) < 0x1a)) || (byte_position == 0x5f))
    {
      do
      {
        status = (*((s32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc)))) + 1;
        next_node = next_node + 1;
        if (((*((u32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-8)))) < status) || (0 < (*((s32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-4))))))
        {
          callee_003824ec(&frame.f_44, status);
          byte_position = *((s32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc)));
        }
        else
        {
          byte_position = *((s32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc)));
        }
        GT_LOAD_P(u8, frame.f_44)[byte_position] = (u8)ch;
        *((u32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-4))) = 0;
        *((u32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc))) = status;
        GT_LOAD_P(u8, frame.f_44)[status] = 0;
        ch = *next_node;
        byte_position = ch;
      }
      while ((byte_position != 0) && ((((byte_position - 0x30U) < 10) || (((byte_position - 0x41U) < 0x1a) || ((byte_position - 0x61U) < 0x1a))) || (byte_position == 0x5f)));

      data_ptr = frame.f_48;
      callee_00265654(data_ptr, &frame.f_44);
      if (frame.f_3c == frame.f_38)
      {
label_2:
        callee_639d26_00421730(&frame.f_40, frame.f_3c, data_ptr);
      }
      else
      {
label_3:
        if (frame.f_3c != 0)
        {
          gen_callee_e3e06e_fixa6e222_0026572c(frame.f_3c, data_ptr);
        }
        frame.f_3c = frame.f_3c + 4;
      }
      callee_00265d68(data_ptr);
      node = next_node;
    }
    else if (byte_position == 0x27)
    {
      node = next_node + 1;
      ch = *node;
      while ((ch != 0) && (ch != '\''))
      {
        if (ch == '\\')
        {
          if (node[1] == '\'')
          {
            ch = node[1];
            node = node + 1;
          }
        }
        if (ch != 0)
        {
          node = node + 1;
          status = (*((s32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc)))) + 1;
          if (((*((u32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-8)))) < status) || (0 < (*((s32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-4))))))
          {
            callee_003824ec(&frame.f_44, status);
            byte_position = *((s32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc)));
          }
          else
          {
            byte_position = *((s32 *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc)));
          }
          GT_LOAD_P(u8, frame.f_44)[byte_position] = (u8)ch;
          *((u32 *) (GT_LOAD_P(u8, frame.f_44) + (-4))) = 0;
          *((u32 *) (GT_LOAD_P(u8, frame.f_44) + (-0xc))) = status;
          GT_LOAD_P(u8, frame.f_44)[status] = 0;
          ch = *node;
        }
      }

      if (ch == '\'')
      {
        data_ptr = frame.f_4c;
        callee_00265654(data_ptr, &frame.f_44);
        next_node = node + 1;
        if (frame.f_3c == frame.f_38)
          goto label_2;
        goto label_3;
      }
    }
    else
    {
      node = next_node;
      if (byte_position == 0x3a)
      {
        node = next_node + 1;
        if (node[0] == ':')
        {
          node = next_node + 2;
          if (frame.f_40 == frame.f_3c)
          {
            if (frame.f_3c == frame.f_38)
            {
              callee_9e6547_00421730(&frame.f_40, frame.f_3c, gen_arru8_004f2fdc);
            }
            else
            {
              if (frame.f_3c != 0)
              {
                gen_callee_8df3e8_fix458d2e_0026572c(frame.f_3c, gen_arrs32_004f2fdc);
              }
              frame.f_3c = frame.f_3c + 4;
            }
          }
        }
      }
    }
    frame_ptr = (u32 *)(GT_LOAD_P(u8, frame.f_44) + (-0xc));
    if (frame_ptr == gen_arru32_00570fd0)
    {
      ch = *node;
      goto label_1;
    }
    byte_position = callee_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff);
    if (0 < byte_position)
    {
      ch = *node;
      goto label_1;
    }
    callee_0038142c(frame_ptr, frame.f_4f);
  }
  while (1);
}
