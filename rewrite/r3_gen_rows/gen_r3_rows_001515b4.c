/* GT PSP EBOOT 0x001515b4 - allocate and initialise gear/wheel tables. */
#include "r3_gen_rows.h"

typedef struct R3WheelInitSub {
  u32 field_00;                  /* +0x00 */
  u32 field_04;                  /* +0x04 */
  u32 field_08;                  /* +0x08 */
  u32 field_0C;                  /* +0x0c */
  u32 field_10;                  /* +0x10 */
  u32 field_14;                  /* +0x14 */
  u32 field_18;                  /* +0x18 */
  u32 field_1C;                  /* +0x1c */
  u8 byte_20;                    /* +0x20 */
  u8 byte_21;                    /* +0x21 */
  u8 pad_22[2];                  /* +0x22..+0x23 */
} R3WheelInitSub;
_Static_assert(sizeof(R3WheelInitSub) == 0x24, "R3WheelInitSub size");
_Static_assert(offsetof(R3WheelInitSub, byte_20) == 0x20, "R3WheelInitSub byte_20");

typedef struct R3WheelInitEntry {
  u32 field_00;                  /* +0x00 */
  u32 field_04;                  /* +0x04 */
  u32 field_08;                  /* +0x08 */
  u32 field_0C;                  /* +0x0c */
  u32 field_10;                  /* +0x10 */
  u32 field_14;                  /* +0x14 */
  u32 field_18;                  /* +0x18 */
  u32 field_1C;                  /* +0x1c */
  R3WheelInitSub sub[4];         /* +0x20..+0xaf */
} R3WheelInitEntry;
_Static_assert(sizeof(R3WheelInitEntry) == 0xb0, "R3WheelInitEntry size");
_Static_assert(offsetof(R3WheelInitEntry, sub) == 0x20, "R3WheelInitEntry sub");

struct R3WheelInitOwner {
  u32 value_00;                  /* +0x00 */
  GT_PTR32(void) buffer_04;               /* +0x04 */
  GT_PTR32(void) buffer_08;               /* +0x08 */
  GT_PTR32(void) buffer_0C;               /* +0x0c */
  u32 offset_10;                 /* +0x10 */
  GT_PTR32(R3WheelInitEntry) entry_14;    /* +0x14 */
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3WheelInitOwner, buffer_04) == 0x04, "R3WheelInitOwner buffer_04");
_Static_assert(offsetof(R3WheelInitOwner, buffer_08) == 0x08, "R3WheelInitOwner buffer_08");
_Static_assert(offsetof(R3WheelInitOwner, buffer_0C) == 0x0c, "R3WheelInitOwner buffer_0C");
_Static_assert(offsetof(R3WheelInitOwner, offset_10) == 0x10, "R3WheelInitOwner offset_10");
_Static_assert(offsetof(R3WheelInitOwner, entry_14) == 0x14, "R3WheelInitOwner entry_14");
#endif

void gen_r3_rows_001515b4(R3WheelInitOwner *object, u32 value2, u32 value3)
{
  void *handle = gen_callee_00148f58(value2, value3);
  void *buffer;
  R3WheelInitEntry *entry;
  s32 offset;
  s32 index;

  GT_STORE_P(object->buffer_0C , handle);
  gen_callee_00332018(handle, 0, 0x14a0);
  buffer = gen_callee_00148f98(value2, value3);
  GT_STORE_P(object->buffer_04 , buffer);
  gen_callee_00332018(buffer, 0, 0x990);
  GT_STORE_P(object->buffer_08 , GT_LOAD_P(void, object->buffer_04));
  offset = gen_callee3_00148f40(value2, value3);
  object->offset_10 = (u32) (offset + 0x1e70);
  entry = (R3WheelInitEntry *) gen_callee_00148fd8(value2, value3);
  GT_STORE_P(object->entry_14 , entry);

  entry->field_00 = 0;
  entry->field_04 = 0;
  entry->field_14 = 0;
  entry->field_18 = 0;
  entry->field_1C = 0;
  entry->field_08 = 0x3f800000;
  entry->field_0C = 0;
  entry->field_10 = 0;
  for (index = 0; index < 4; ++index)
  {
    R3WheelInitSub *sub = &entry->sub[index];
    sub->field_00 = 0;
    sub->field_04 = 0x3f800000;
    sub->field_08 = 0;
    sub->field_0C = 0;
    sub->field_10 = 0x3f800000;
    sub->field_14 = 0;
    sub->field_18 = 0;
    sub->field_1C = 0;
    sub->byte_20 = 0;
    sub->byte_21 = 0;
  }
  object->value_00 = value2;
}
