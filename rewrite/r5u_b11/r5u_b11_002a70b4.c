/* GT PSP EBOOT 0x002a70b4 - read the versioned byte-data stream for an object. */
#include "r5u_b11.h"

void r5u_b11_002a70b4(R5uB11Obj_002a70b4 *object, R5uB11Slot_002a70b4 *slot)
{
  R5uB10Stream_002a6dc8 *stream;
  R5uB11Reader_002a70b4 *reader;
  R5uB11ReaderNode_002a70b4 *found;
  R5uB11ReaderNode_002a70b4 *node;
  R5uB11Key_002a70b4 key;
  u8 *text GT_SLOT_INIT;
  u8 *local_text GT_SLOT_INIT;
  u8 alloc_tmp[4];
  u32 version;
  u32 count;
  u32 index;
  u32 value;
  u32 key_len;
  u32 node_len;
  u32 limit;
  u32 saved2;
  u32 checkpoint;
  u32 current;
  s32 cmp;

  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b0);
  }
  version = r5u_callee_0026dc1c(stream);
  object->f_44 = version;
  if (version < 0xd)
  {
    if (version < 0xc)
    {
      r5u_callee_002a5d84(object);
      count = object->f_44;
    }
    else
    {
      r5u_callee_002a62c0(object);
      stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
      if (stream == 0)
      {
        r5u_callee_00257b7c(r5u_str_004af0b0);
      }
      count = r5u_callee_0026dc1c(stream);
    }
    if (count != 0)
    {
      index = 0;
      for (;;)
      {
        stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
        if (stream == 0)
        {
          r5u_callee_00257b7c(r5u_str_004af0b0);
        }
        text = 0;
        r5u_callee_0042f360(&text, stream);
        stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
        if (stream == 0)
        {
          r5u_callee_00257b7c(r5u_str_004af0b0);
        }
        value = r5u_callee_0026dc1c(stream);
        found = r5u_callee_0042d6c8(object->f_map_a, &text);
        if ((void *)found == (void *)(object->f_map_a + 4))
        {
          reader = r5u_callee_0035e344(0xc);
          GT_STORE_P(reader->f_0 , r5u_data_004d1368);
          reader->f_4 = 0;
          reader->f_8 = value;
          node = r5u_callee_0042dd6c(object->f_map_a, &text);
          if (node == found)
          {
insert_key:
            r5u_callee_00384f44(&key.f_0, &text);
            key.f_4 = 0;
            node = r5u_callee_0042f5fc(object->f_map_a, node, &key);
            r5u_b10_release_string(GT_LOAD_P(u8, key.f_0), alloc_tmp);
          }
          else
          {
            key_len = ((R5uB10StringRep *)(text - 0xc))->length;
            node_len = ((R5uB10StringRep *)(GT_LOAD_P(u8, node->f_10) - 0xc))->length;
            limit = key_len <= node_len ? key_len : node_len;
            cmp = r5u_callee_00332170((const char *)text, (const char *)GT_LOAD_P(u8, node->f_10), limit);
            if (cmp == 0)
            {
              cmp = (s32)key_len - (s32)node_len;
            }
            if (cmp < 0)
            {
              goto insert_key;
            }
          }
          GT_STORE_P(node->f_14 , reader);
        }
        r5u_b10_release_string(text, alloc_tmp);
        index = index + 1;
        if (count == index)
        {
          break;
        }
      }
    }
  }
  else if (version < 0xe)
  {
    r5u_callee_002a62c0(object);
    stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
    if (stream == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af0b0);
    }
    r5u_callee_0026dc1c(stream);
  }
  else
  {
    r5u_callee_002a62c0(object);
    stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
    if (stream == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af0b0);
    }
    saved2 = r5u_callee_0042d354(stream);
    stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
    if (stream == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af0b0);
    }
    checkpoint = GT_LOAD_FN(GtFn_R5uB10StreamVt_002a6dc8_f_118, GT_LOAD_P(R5uB10StreamVt_002a6dc8, stream->f_0)->f_118)(stream);
    stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
    if (stream == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af0b0);
    }
    GT_LOAD_FN(GtFn_R5uB10StreamVt_002a6dc8_f_114, GT_LOAD_P(R5uB10StreamVt_002a6dc8, stream->f_0)->f_114)(stream, saved2);
    stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
    if (stream == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af0b0);
    }
    count = r5u_callee_0026dc1c(stream);
    current = (u32)(GT_LOAD_P(GT_PTR32(u8), object->f_vec.f_4) - GT_LOAD_P(GT_PTR32(u8), object->f_vec.f_0));
    local_text = r5u_data_00570fdc;
    if (count < current)
    {
      r5u_callee_0042d1e0(&object->f_vec, GT_LOAD_P(GT_PTR32(u8), object->f_vec.f_0) + count, GT_LOAD_P(GT_PTR32(u8), object->f_vec.f_4));
    }
    else
    {
      r5u_callee_0042cf28(&object->f_vec, GT_LOAD_P(GT_PTR32(u8), object->f_vec.f_4), count - current, &local_text);
    }
    r5u_b10_release_string(local_text, alloc_tmp);
    index = 0;
    while (index < count)
    {
      stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
      if (stream == 0)
      {
        r5u_callee_00257b7c(r5u_str_004af0b0);
      }
      text = 0;
      r5u_callee_0042f360(&text, stream);
      r5u_callee_003815e0(&GT_LOAD_P(GT_PTR32(u8), object->f_vec.f_0)[index], &text);
      r5u_b10_release_string(text, alloc_tmp);
      index = index + 1;
    }
    stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
    if (stream == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af0b0);
    }
    GT_LOAD_FN(GtFn_R5uB10StreamVt_002a6dc8_f_114, GT_LOAD_P(R5uB10StreamVt_002a6dc8, stream->f_0)->f_114)(stream, checkpoint);
  }
  r5u_callee_002a5b68(object, slot);
  r5u_callee_002a57d4(object);
}
