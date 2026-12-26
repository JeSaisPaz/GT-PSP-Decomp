/* GT PSP EBOOT 0x0019bce8..0x001a4144 - query a class object and hand it the prepared extra slot. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_QUERYRECV_H
#define C2R3_QUERYRECV_H
#include "../include/gt_types.h"

typedef struct R3QueryOwner R3QueryOwner;
typedef struct R3QueryObject R3QueryObject;
typedef struct R3QueryResult { GT_PTR32(R3QueryObject) object_00; } R3QueryResult;
typedef struct R3QueryExtra { u32 word_00; u32 words_04[2]; } R3QueryExtra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3QueryResult) == 4, "R3QueryResult size");
_Static_assert(offsetof(R3QueryExtra, word_00) == 0, "R3QueryExtra word_00");
_Static_assert(sizeof(R3QueryExtra) == 12, "R3QueryExtra size");
#endif
extern void r3_query_prepare_001a7370(R3QueryExtra *extra_slot, u32 extra);
extern void r3_query_assert_00257b7c(const char *message);
extern void r3_query_release_002579ec(void *slot);
extern const char r3_query_class_004a096c[];
extern void r3_query_lookup_00199d60(R3QueryResult *out, u32 key);
extern void r3_query_receive_0019bcc8(R3QueryObject *object, u32 value);
void r3qr_0019bce8_query_and_receive(R3QueryOwner *owner, u32 key, s32 count, u32 extra);
extern const char r3_query_class_004a0f8c[];
extern void r3_query_lookup_001a2b34(R3QueryResult *out, u32 key);
extern void r3_query_receive_001a3a38(R3QueryObject *object, u32 value);
void r3qr_001a3c00_query_and_receive(R3QueryOwner *owner, u32 key, s32 count, u32 extra);
extern const char r3_query_class_004a0f8c[];
extern void r3_query_lookup_001a2b34(R3QueryResult *out, u32 key);
extern void r3_query_receive_001a3e14(R3QueryObject *object, u32 value);
void r3qr_001a3e7c_query_and_receive(R3QueryOwner *owner, u32 key, s32 count, u32 extra);
extern const char r3_query_class_004a0f8c[];
extern void r3_query_lookup_001a2b34(R3QueryResult *out, u32 key);
extern void r3_query_receive_001a3c80(R3QueryObject *object, u32 value);
void r3qr_001a3efc_query_and_receive(R3QueryOwner *owner, u32 key, s32 count, u32 extra);
extern const char r3_query_class_004a0f8c[];
extern void r3_query_lookup_001a2b34(R3QueryResult *out, u32 key);
extern void r3_query_receive_001a3f7c(R3QueryObject *object, u32 value);
void r3qr_001a4144_query_and_receive(R3QueryOwner *owner, u32 key, s32 count, u32 extra);

#endif
