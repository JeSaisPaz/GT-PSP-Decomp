/* GT PSP EBOOT 0x003b6a74 - draws the shadow-like sprites of an object list */
#include "p2r9s_b14_01.h"
#include "../include/gt_fpu.h"

#define AT(p, off) ((u8 *) (p) + (off))
#define FLT(p, off) (*(float *) (void *) AT(p, off))
#define SLOT(p, off) GT_LOAD_P(void, *(GT_PTR32(void) *) (void *) AT(p, off))

/* Written by the list's getter (vtable slot 0xc). */
typedef struct {
  s16 id;
  u16 pad;
  GT_PTR32(float) color;
  GT_PTR32(float) pos;
  GT_PTR32(float) plane;
} Item_003b6a74;

void p2r9s_p2r9s_b14_01_003b6a74(Arg0Object_b29823 *value, void *value2)
{
  Item_003b6a74 item;
  float point[3];
  float rgba[4];
  float view[17];
  float m1[16];
  float m2[16];
  u32 lod[4];
  void *owner;
  void *list;
  float *eye;
  float *dir;
  float scale;
  u32 group;
  s32 count;
  s32 i;

  if (GT_LOAD_P(void, value->ptr_8) == 0)
  {
    return;
  }
  FUN_00352790(1, view, 0, 0);
  FUN_00351140(0x65, 0xd, lod);
  scale = GenMulF(gen_data_004e5ecc, gen_data_004e5ecc);
  eye = (float *) FUN_002ee6f0(value2);
  dir = (float *) FUN_002ee724(value2);
  owner = GT_LOAD_P(void, value->ptr_8);
  group = *(u32 *) (void *) AT(owner, 0x68);
  FUN_002f4904(owner, group);
  list = GT_LOAD_P(void, value->ptr_c);
  count = GT_LOAD_FN(Vcall_003b6a74_1, *(GT_FNPTR32(Vcall_003b6a74_1) *) (void *) AT(SLOT(list, 0), 8))(list);
  for (i = 0; i < count; i++)
  {
    void *record;
    float *pos;
    float *color;
    float *plane;
    float dx, dy, dz, radius, height;

    list = GT_LOAD_P(void, value->ptr_c);
    GT_LOAD_FN(Vcall_003b6a74_2, *(GT_FNPTR32(Vcall_003b6a74_2) *) (void *) AT(SLOT(list, 0), 0xc))(list, i, &item);
    owner = GT_LOAD_P(void, value->ptr_8);
    pos = GT_LOAD_P(float, item.pos);
    record = SLOT(SLOT(owner, 0xa4), *(s16 *) (void *) AT(SLOT(owner, 0x30), item.id * 0x60 + 0x2c) * 4);
    dx = GenSubF(pos[0], eye[0]);
    dy = GenSubF(pos[1], eye[1]);
    dz = GenSubF(pos[2], eye[2]);
    radius = FLT(record, 0x20);
    if (GenMulF(scale, GenMulF(radius, radius)) < GenAddF(GenAddF(GenMulF(dx, dx), GenMulF(dy, dy)), GenMulF(dz, dz)))
    {
      continue;
    }
    if (GenAddF(GenAddF(GenMulF(dx, dir[0]), GenMulF(dy, dir[1])), GenMulF(dz, dir[2])) < GenMulF(radius, -2.0f))
    {
      continue;
    }
    color = GT_LOAD_P(float, item.color);
    rgba[0] = color[0];
    rgba[1] = color[1];
    rgba[2] = color[2];
    rgba[3] = color[3];
    FUN_fixe41c99_00347114(pos[0], pos[1], pos[2], rgba, m1);
    plane = GT_LOAD_P(float, item.plane);
    point[0] = pos[0];
    point[1] = GenDivF(GenNegF(GenAddF(GenAddF(GenMulF(plane[0], pos[0]), GenMulF(plane[2], pos[2])), plane[3])), plane[1]);
    point[2] = pos[2];
    height = FUN_002f12e4(plane, point, view);
    if (0.0f < height)
    {
      FUN_0035494c(GenMulF(height, -0.02f));
      FUN_003529a0();
      FUN_002f1394(m2, lod, GT_LOAD_P(float, item.plane));
      FUN_003526bc(m2);
      FUN_003526bc(m1);
      FUN_00352364(GenNegF(FLT(record, 0x24)), GenNegF(FLT(record, 0x28)), GenNegF(FLT(record, 0x2c)));
      FUN_002f5e88(GT_LOAD_P(void, value->ptr_8), item.id * 2 + 1, group, 0);
      FUN_00352940();
      FUN_0035494c(0.0f);
    }
    FUN_003529a0();
    FUN_003526bc(m1);
    FUN_00352364(GenNegF(FLT(record, 0x24)), GenNegF(FLT(record, 0x28)), GenNegF(FLT(record, 0x2c)));
    {
      s32 id = item.id;
      owner = GT_LOAD_P(void, value->ptr_8);
      FUN_002f5e88(owner, id * 2, group, FUN_002ee954(value2));
    }
    FUN_00352940();
  }
  FUN_002f4434(GT_LOAD_P(void, value->ptr_8));
}
