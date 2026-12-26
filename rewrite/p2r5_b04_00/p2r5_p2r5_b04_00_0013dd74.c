/* GT PSP EBOOT 0x0013dd74 - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_0013dd74(void *value, Arg1Object_53c6f7 *object2, s32 value3)
{
  u8 *aux_ptr;
  u8 word;
  u8 data_word;
  LocalView_p2r5_b04_00_0013dd74_fval *object_ptr;
  LocalView_p2r5_b04_00_0013dd74_ptr2 *item_ptr;
  u32 offset;
  u32 delta;
  u32 distance;
  s32 stride;
  LocalView_p2r5_b04_00_0013dd74_fval2 *node_ptr;
  u8 *cursor;
  s32 amount;
  float value_f;
  float scale_f;
  float ratio_f;
  amount = 0;
  cursor = (void *) gen_arru8_004da613;
  node_ptr = (value + (value3 * 0x738)) + 0x4a8;
  ratio_f = 0.01f;
  do
  {
    node_ptr->u8_250 = object2->u8_3;
    word = object2->u8_4;
    node_ptr->f32_254 = 0.0f;
    node_ptr->u8_251 = word;
    node_ptr->f32_258 = 0.0f;
    node_ptr->f32_25c = 0.0f;
    node_ptr->f32_260 = 0.0f;
    node_ptr->f32_264 = 0.0f;
    distance = (u32) object2->u8_9;
    object2->u8_20 = 0;
    object2->u8_40 = object2->u8_48;
    object2->u8_30 = 0;
    object2->u8_28 = 0;
    object2->u8_38 = 0;
    delta = (u32) object2->u8_a;
    node_ptr->f32_164 = 0.0f;
    if (distance != 0)
    {
      scale_f = 0.0f;
      object_ptr = (LocalView_p2r5_b04_00_0013dd74_fval *) (((u8 *) (((void *) node_ptr) + (distance * 4))) + 256);
      offset = 0;
      item_ptr = (void *) object2;
      do
      {
        word = item_ptr->u8_20;
        offset = offset + 1;
        object_ptr->f32_0 = GenDivF((float) word, -255.0f);
        value_f = GenDivF((float) (*(u8 *) (void *) (((u8 *) item_ptr) + 0x30)), 200.0f);
        object_ptr->f32_30 = value_f;
        if (scale_f < value_f)
        {
          node_ptr->f32_164 = GenDivF((float) word, -255.0f);
          scale_f = value_f;
        }
        aux_ptr = ((void *) item_ptr) + 0x40;
        item_ptr = ((void *) item_ptr) + 1;
        object_ptr->f32_78 = GenDivF((float) (*aux_ptr), 200.0f);
        object_ptr = ((void *) object_ptr) + (-4);
      }
      while (distance != offset);
    }
    scale_f = node_ptr->f32_164;
    if ((scale_f != 0.0f) && ((node_ptr->f32_254 = GenDivF(1.0f, GenMulF(scale_f, -13.888889f)), node_ptr->s8_250 == '\0')))
    {
      node_ptr->f32_254 = GenDivF(1.0f, GenMulF(scale_f, -22.222223f));
    }
    node_ptr->f32_16c = 1.0f;
    node_ptr->f32_168 = 0.0f;
    if (delta != 0)
    {
      scale_f = 0.0f;
      object_ptr = (LocalView_p2r5_b04_00_0013dd74_fval *) (((u8 *) (((void *) node_ptr) + (distance * 4))) + 256);
      offset = 0;
      item_ptr = (void *) object2;
      do
      {
        word = item_ptr->u8_28;
        offset = offset + 1;
        object_ptr->f32_0 = GenDivF((float) word, 255.0f);
        value_f = GenDivF((float) (*(u8 *) (void *) (((u8 *) item_ptr) + 0x38)), 200.0f);
        object_ptr->f32_30 = value_f;
        if (scale_f < value_f)
        {
          node_ptr->f32_168 = GenDivF((float) word, 255.0f);
          node_ptr->f32_16c = value_f;
          scale_f = value_f;
        }
        aux_ptr = ((void *) item_ptr) + 0x48;
        item_ptr = (LocalView_p2r5_b04_00_0013dd74_ptr2 *) (((u8 *) item_ptr) + 1);
        object_ptr->f32_78 = GenDivF((float) (*aux_ptr), 200.0f);
        object_ptr = (LocalView_p2r5_b04_00_0013dd74_fval *) (((u8 *) object_ptr) + 4);
      }
      while (delta != offset);
    }
    scale_f = node_ptr->f32_168;
    if ((scale_f != 0.0f) && ((node_ptr->f32_258 = GenDivF(1.0f, GenMulF(scale_f, 13.888889f)), node_ptr->s8_250 == '\0')))
    {
      node_ptr->f32_258 = GenDivF(1.0f, GenMulF(scale_f, 22.222223f));
    }
    stride = (distance + delta) + (-1);
    FUN_00142734((LocalView_p2r5_b04_00_0013dd74_fval2 *) (((u8 *) node_ptr) + 248), stride, (LocalView_p2r5_b04_00_0013dd74_fval2 *) (((u8 *) node_ptr) + 260), (LocalView_p2r5_b04_00_0013dd74_fval2 *) (((u8 *) node_ptr) + 308), 0, 0);
    FUN_00142734((LocalView_p2r5_b04_00_0013dd74_fval2 *) (((u8 *) node_ptr) + 368), stride, (LocalView_p2r5_b04_00_0013dd74_fval2 *) (((u8 *) node_ptr) + 260), (LocalView_p2r5_b04_00_0013dd74_fval2 *) (((u8 *) node_ptr) + 380), 0, 0);
    scale_f = 50.0f;
    delta = (u32) object2->u8_f;
    if (gen_u8_004da66f != 0)
    {
      scale_f = (float) gen_u8_004da66f;
    }
    if (delta != 0)
    {
      distance = 0;
      object_ptr = (void *) node_ptr;
      item_ptr = (void *) object2;
      do
      {
        distance = distance + 1;
        object_ptr->f32_1c4 = GenDivF(GenMulF(GenMulF(scale_f, 0.2777778f), (float) (*(u8 *) (void *) (((u8 *) item_ptr) + 0x94))), 255.0f);
        aux_ptr = (void *) (((u8 *) item_ptr) + 0x9c);
        item_ptr = (LocalView_p2r5_b04_00_0013dd74_ptr2 *) (((u8 *) item_ptr) + 1);
        object_ptr->f32_1e4 = GenDivF((float) (*aux_ptr), 200.0f);
        object_ptr = (void *) (((u8 *) object_ptr) + 4);
      }
      while (delta != distance);
    }
    FUN_00142734(((void *) node_ptr) + 0x1ac, delta, ((void *) node_ptr) + 0x1c4, ((void *) node_ptr) + 0x1e4, 0, 0);
    object2->u8_10 = 0;
    scale_f = 90.0f;
    object2->u8_18 = 0;
    if ((*(u8 *) (void *) (((u8 *) object2) + 0x2)) != 0)
    {
      scale_f = (float) (*(u8 *) (void *) (((u8 *) object2) + 0x2));
    }
    scale_f = GenMulF(scale_f, 0.017453292f);
    if (1.5707964f < scale_f)
    {
      scale_f = 1.5707964f;
    }
    delta = (u32) object2->u8_8;
    if (delta != 0)
    {
      distance = 0;
      object_ptr = (void *) node_ptr;
      item_ptr = (void *) object2;
      do
      {
        distance = distance + 1;
        object_ptr->f32_78 = GenDivF(GenMulF(scale_f, (float) (*(u8 *) (void *) (((u8 *) item_ptr) + 0x10))), 255.0f);
        aux_ptr = (void *) (((u8 *) item_ptr) + 0x18);
        item_ptr = (void *) (((u8 *) item_ptr) + 1);
        object_ptr->f32_98 = GenDivF((float) (*aux_ptr), 200.0f);
        object_ptr = (void *) (((u8 *) object_ptr) + 4);
      }
      while (delta != distance);
    }
    FUN_00142734(((void *) node_ptr) + 0x6c, delta, ((void *) node_ptr) + 0x78, ((void *) node_ptr) + 0x98, 0, 0);
    node_ptr->u8_253 = 0;
    scale_f = 50.0f;
    object2->u8_50 = 0;
    object2->u8_56 = 0;
    delta = (u32) object2->u8_c;
    if (gen_u8_004da66f != 0)
    {
      scale_f = (float) gen_u8_004da66f;
    }
    if (delta != 0)
    {
      distance = 0;
      data_word = 1;
      item_ptr = (void *) object2;
      object_ptr = (void *) node_ptr;
      do
      {
        object_ptr->f32_c8 = GenDivF(GenMulF(GenMulF(scale_f, 0.2777778f), (float) (*(u8 *) (void *) (((u8 *) item_ptr) + 0x50))), 255.0f);
        object_ptr->f32_e0 = GenDivF((float) (*(u8 *) (void *) (((u8 *) item_ptr) + 0x56)), 200.0f);
        if (((data_word && ((data_word = 1, 0 < ((s32) distance)))) && (item_ptr->u8_55 == 0)) && ((*(u8 *) (void *) (((u8 *) item_ptr) + 0x56)) != 0))
        {
          data_word = 0;
          node_ptr->f32_264 = object_ptr->f32_c4;
          node_ptr->f32_260 = GenDivF(1.0f, GenMulF(scale_f, 0.2777778f));
        }
        distance = distance + 1;
        item_ptr = (void *) (((u8 *) item_ptr) + 1);
        object_ptr = (void *) (((u8 *) object_ptr) + 4);
      }
      while (delta != distance);
    }
    FUN_00142734(((void *) node_ptr) + 0xbc, delta, ((void *) node_ptr) + 0xc8, ((void *) node_ptr) + 0xe0, 0, 0);
    scale_f = (float) FUN_00145c24(node_ptr);
    node_ptr->f32_b8 = scale_f;
    if (0.7853982f < scale_f)
    {
      node_ptr->f32_b8 = 0.7853982f;
    }
    if (0.0f < node_ptr->f32_b8)
    {
      node_ptr->f32_25c = GenDivF(1.5707964f, GenMulF(node_ptr->f32_b8, 13.888889f));
      if (node_ptr->s8_251 == '\0')
      {
        scale_f = (float) FUN_00345cc8(node_ptr->f32_b8);
        node_ptr->f32_25c = GenDivF(1.0f, GenMulF(scale_f, 22.222223f));
      }
      word = *cursor;
    }
    else
    {
      word = *cursor;
    }
    scale_f = 100.0f;
    if ((*(u8 *) (void *) (((u8 *) object2) + 0x0)) != 0)
    {
      scale_f = (float) (*(u8 *) (void *) (((u8 *) object2) + 0x0));
    }
    scale_f = GenMulF(scale_f, ratio_f);
    stride = 0;
    object_ptr = (void *) node_ptr;
    item_ptr = (void *) object2;
    do
    {
      if ((*(u8 *) (void *) (((u8 *) item_ptr) + 0x64)) == 0)
      {
        object_ptr->f32_8 = scale_f;
      }
      else
      {
        object_ptr->f32_8 = GenMulF(scale_f, GenMulF((float) (*(u8 *) (void *) (((u8 *) item_ptr) + 0x64)), 0.01f));
      }
      stride = stride + 1;
      item_ptr = (void *) (((u8 *) item_ptr) + 1);
      object_ptr = (void *) (((u8 *) object_ptr) + 4);
    }
    while (stride != 0x18);
    scale_f = GenDivF(GenMulF((float) word, ratio_f), scale_f);
    node_ptr->f32_4 = GenMulF((float) (*(u8 *) (void *) (((u8 *) object2) + 0x1)), ratio_f);
    node_ptr->f32_68 = scale_f;
    if (1.0f < scale_f)
    {
      node_ptr->f32_68 = 1.0f;
    }
    delta = (u32) object2->u8_b;
    object2->u8_5c = 0;
    if (delta != 0)
    {
      distance = 0;
      object_ptr = (void *) node_ptr;
      item_ptr = (void *) object2;
      do
      {
        distance = distance + 1;
        object_ptr->f32_230 = GenMulF(GenMulF((float) (*(u8 *) (void *) (((u8 *) item_ptr) + 0x5c)), 20.0f), 9.8f);
        aux_ptr = (void *) (((u8 *) item_ptr) + 0x60);
        item_ptr = (void *) (((u8 *) item_ptr) + 1);
        object_ptr->f32_240 = GenDivF((float) (*aux_ptr), 200.0f);
        object_ptr = (void *) (((u8 *) object_ptr) + 4);
      }
      while (delta != distance);
    }
    FUN_00142734(((void *) node_ptr) + 0x224, delta, ((void *) node_ptr) + 0x230, ((void *) node_ptr) + 0x240, 0, 0);
    scale_f = (float) FUN_001428c0(0, ((void *) node_ptr) + 0x170);
    node_ptr->f32_0 = GenMulF(scale_f, 9.8f);
    if (GenMulF(scale_f, 9.8f) == 0.0f)
    {
      node_ptr->f32_0 = 9.8f;
    }
    amount = amount + 1;
    node_ptr = ((void *) node_ptr) + 0x268;
    object2 = ((Arg1Object_53c6f7 *) ((void *) object2 + 0xc0));
    cursor = cursor + 1;
  }
  while (amount != 3);
  return;
}
