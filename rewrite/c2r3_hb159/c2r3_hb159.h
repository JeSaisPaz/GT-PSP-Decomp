/* GT PSP EBOOT hot_batch_159 member-assignment and offset-call wrappers. */
#ifndef C2R3_HB159_H
#define C2R3_HB159_H
#include "../include/gt_types.h"

typedef struct R3WordHolder { GT_PTR32(void) object_00; } R3WordHolder;

extern void holder_assign_00257ad8(void *member, void *object);
extern void holder_copy_001ff7a4(R3WordHolder *self, const void *source_word);
extern void holder_copy_00272abc(R3WordHolder *self, const void *source_word);

typedef struct R3Member28 { u8 pad_000[0x28]; GT_PTR32(void) member; } R3Member28;
typedef struct R3Member38 { u8 pad_000[0x38]; GT_PTR32(void) member; } R3Member38;
typedef struct R3Member11c { u8 pad_000[0x11c]; GT_PTR32(void) member; } R3Member11c;
typedef struct R3Member17c { u8 pad_000[0x17c]; GT_PTR32(void) member; } R3Member17c;
typedef struct R3Member180 { u8 pad_000[0x180]; GT_PTR32(void) member; } R3Member180;
typedef struct R3Member184 { u8 pad_000[0x184]; GT_PTR32(void) member; } R3Member184;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3Member28, member) == 0x28, "member");
_Static_assert(offsetof(R3Member38, member) == 0x38, "member");
_Static_assert(offsetof(R3Member11c, member) == 0x11c, "member");
_Static_assert(offsetof(R3Member17c, member) == 0x17c, "member");
_Static_assert(offsetof(R3Member180, member) == 0x180, "member");
_Static_assert(offsetof(R3Member184, member) == 0x184, "member");
#endif

void *r3h159_00192f50_member_assign_180(R3Member180 *self, R3WordHolder *other);
void r3h159_00197b04_member_assign_38(R3Member38 *self, R3WordHolder *other);
void *r3h159_001982b0_member_assign_28(R3Member28 *self, R3WordHolder *other);
void *r3h159_001ceea8_member_assign_17c(R3Member17c *self, R3WordHolder *other);
void *r3h159_001cefb0_member_assign_180(R3Member180 *self, R3WordHolder *other);
void *r3h159_001cf0b8_member_assign_184(R3Member184 *self, R3WordHolder *other);
R3WordHolder *r3h159_001af484_offset_call_11c(R3WordHolder *self, R3Member11c *source);
R3WordHolder *r3h159_001c88dc_offset_call_17c(R3WordHolder *self, R3Member17c *source);
R3WordHolder *r3h159_001c8908_offset_call_180(R3WordHolder *self, R3Member180 *source);
R3WordHolder *r3h159_001c8934_offset_call_184(R3WordHolder *self, R3Member184 *source);
#endif
