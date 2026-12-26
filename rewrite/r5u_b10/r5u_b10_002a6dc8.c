/* GT PSP EBOOT 0x002a6dc8 - write map entries and vector strings to a stream. */
#include "r5u_b10.h"

void r5u_b10_002a6dc8(R5uB10Obj_002a6dc8 *object, R5uB10Slot_002a6dc8 *value)
{
  R5uB10Stream_002a6dc8 *stream;
  R5uB10MapNode_002a6dc8 *node;
  R5uB10Slot_002a6dc8 wrapper;
  u32 saved_value1;
  u32 saved_value2;
  u32 count;
  u32 current;
  u32 index;
  u8 *local_text GT_SLOT_INIT;
  u8 *text GT_SLOT_INIT;
  u8 alloc_text[4];
  u8 alloc_loop[4];

  r5u_callee_002a62c0(object);
  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b0);
  }
  r5u_callee_0026db00(stream, r5u_data_004db808);
  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b0);
  }
  saved_value1 = GT_LOAD_FN(GtFn_R5uB10StreamVt_002a6dc8_f_118, GT_LOAD_P(R5uB10StreamVt_002a6dc8, stream->f_0)->f_118)(stream);
  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b0);
  }
  r5u_callee_0029dbe4(stream, 0);
  r5u_callee_00257a78(&wrapper, value);
  r5u_callee_00430248(object, &wrapper);
  r5u_callee_002579ec(&wrapper);
  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b0);
  }
  saved_value2 = GT_LOAD_FN(GtFn_R5uB10StreamVt_002a6dc8_f_118, GT_LOAD_P(R5uB10StreamVt_002a6dc8, stream->f_0)->f_118)(stream);
  count = object->f_map.f_10;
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
  r5u_b10_release_string(local_text, alloc_text);
  node = GT_LOAD_P(R5uB10MapNode_002a6dc8, object->f_map.f_8);
  while ((void *)node != (void *)&object->f_map)
  {
    index = node->f_14;
    r5u_callee_003815e0(GT_LOAD_P(GT_PTR32(u8), object->f_vec.f_0) + index, &node->f_10);
    node = r5u_callee_0035b100(node);
  }
  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b0);
  }
  r5u_callee_0026db00(stream, count);
  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (count != 0)
  {
    index = 0;
    do
    {
      if (stream == 0)
      {
        r5u_callee_00257b7c(r5u_str_004af0b0);
      }
      text = 0;
      r5u_callee_00384f44(&text, &GT_LOAD_P(GT_PTR32(u8), object->f_vec.f_0)[index]);
      r5u_callee_0029dee4(stream, &text);
      index = index + 1;
      r5u_b10_release_string(text, alloc_loop);
      stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
    } while (count != index);
  }
  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b0);
  }
  GT_LOAD_FN(GtFn_R5uB10StreamVt_002a6dc8_f_114, GT_LOAD_P(R5uB10StreamVt_002a6dc8, stream->f_0)->f_114)(stream, saved_value1);
  stream = GT_LOAD_P(R5uB10Stream_002a6dc8, object->f_4);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b0);
  }
  r5u_callee_0029dbe4(stream, saved_value2);
  r5u_callee_002a57d4(object);
}
