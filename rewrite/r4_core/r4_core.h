/*
 * GT PSP EBOOT (EU UCES01245 v2.00) - Range 4 core leaves, accessors, thunks and
 * compiler-generated boilerplate (static getters, factories, constructors, destructors,
 * forwarding chains).  One function per file; address in the file header comment.
 *
 * Guest memory is addressed through bounded byte helpers below so the same source compiles
 * for psp-gcc (32-bit guest addresses) and host gcc -m64; pointers are native.
 */
#ifndef GT_R4_CORE_H
#define GT_R4_CORE_H

#include "../include/gt_types.h"

#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#define GT_R4_32BIT_LAYOUT 1
#endif

typedef struct R4VtableObject {
    GT_PTR32(void) vtable; /* guest offset +0x00 */
} R4VtableObject;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4VtableObject, vtable) == 0, "R4VtableObject vtable");
_Static_assert(sizeof(R4VtableObject) == 4, "R4VtableObject size");
#endif

static __inline__ __attribute__((unused)) u32 r4_ld32(const void *p)
{
    const u8 *b = (const u8 *)p;
    return (u32)b[0] | ((u32)b[1] << 8) | ((u32)b[2] << 16) | ((u32)b[3] << 24);
}

static __inline__ __attribute__((unused)) u16 r4_ld16(const void *p)
{
    const u8 *b = (const u8 *)p;
    return (u16)((u16)b[0] | ((u16)b[1] << 8));
}

static __inline__ __attribute__((unused)) u8 r4_ld8(const void *p)
{
    return *(const u8 *)p;
}

static __inline__ __attribute__((unused)) void r4_st32(void *p, u32 v)
{
    u8 *b = (u8 *)p;
    b[0] = (u8)v;
    b[1] = (u8)(v >> 8);
    b[2] = (u8)(v >> 16);
    b[3] = (u8)(v >> 24);
}

static __inline__ __attribute__((unused)) void r4_st16(void *p, u32 v)
{
    u8 *b = (u8 *)p;
    b[0] = (u8)v;
    b[1] = (u8)(v >> 8);
}

static __inline__ __attribute__((unused)) void r4_st8(void *p, u32 v)
{
    *(u8 *)p = (u8)v;
}

/* Direct-offset field views for mechanical accessor upgrades. f_<off> is a placeholder
 * member name; the real class layout has not been recovered yet. These only type the
 * fixed-offset word loads/stores the original functions already perform. */
typedef struct R4CoreDirectWord0 {
    u32 f_00;
} R4CoreDirectWord0;
_Static_assert(offsetof(R4CoreDirectWord0, f_00) == 0, "direct word at 0x00");

typedef struct R4CoreDirectWords0c10 {
    u8 pad[12];
    u32 f_0c;
    u32 f_10;
} R4CoreDirectWords0c10;
_Static_assert(offsetof(R4CoreDirectWords0c10, f_0c) == 12, "direct word at 0x0c");
_Static_assert(offsetof(R4CoreDirectWords0c10, f_10) == 16, "direct word at 0x10");

typedef struct R4CoreDirectWord14 {
    u8 pad[20];
    u32 f_14;
} R4CoreDirectWord14;
_Static_assert(offsetof(R4CoreDirectWord14, f_14) == 20, "direct word at 0x14");

typedef struct R4CoreDirectWord264 {
    u8 pad[612];
    u32 f_264;
} R4CoreDirectWord264;
_Static_assert(offsetof(R4CoreDirectWord264, f_264) == 612, "direct word at 0x264");

typedef struct R4CoreDirectWord30 {
    u8 pad[48];
    u32 f_30;
} R4CoreDirectWord30;
_Static_assert(offsetof(R4CoreDirectWord30, f_30) == 48, "direct word at 0x30");

typedef struct R4CoreDirectWord50 {
    u8 pad[80];
    u32 f_50;
} R4CoreDirectWord50;
_Static_assert(offsetof(R4CoreDirectWord50, f_50) == 80, "direct word at 0x50");

/* Typed member views for forwarders and nested getters. f_<off> placeholders until
 * the real member names are recovered. */
typedef struct R4CoreForward120 {
    u8 pad[120];
    GT_PTR32(void) member;
} R4CoreForward120;

typedef struct R4CoreForward60 {
    u8 pad[60];
    GT_PTR32(void) member;
} R4CoreForward60;

typedef struct R4CorePtrAt96 {
    u8 pad[96];
    GT_PTR32(void) pointee;
} R4CorePtrAt96;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CoreForward120, member) == 120, "forward member at 120");
_Static_assert(offsetof(R4CoreForward60, member) == 60, "forward member at 60");
_Static_assert(offsetof(R4CorePtrAt96, pointee) == 96, "pointer member at 96");
#endif

typedef struct R4CoreWord244 {
    u8 pad[244];
    u32 f_244;
} R4CoreWord244;
_Static_assert(offsetof(R4CoreWord244, f_244) == 244, "word at 244");

typedef struct R4CoreWord240 {
    u8 pad[240];
    u32 f_240;
} R4CoreWord240;
_Static_assert(offsetof(R4CoreWord240, f_240) == 240, "word at 240");

/* EBOOT image words and tables referenced by address (linker resolves _<addr8>). */
extern u32 r4_word_004db7bc;
extern u32 r4_word_004f11c4;
extern u32 r4_word_004f1294;
extern u32 r4_word_004f1330;
extern u32 r4_word_004f1474;
extern u32 r4_word_004f164c;
extern u32 r4_word_004f179c;
extern u32 r4_word_004f17b8;
extern u32 r4_word_004f17e4;
extern u32 r4_word_004f18c0;
extern u32 r4_word_004f18ec;
extern u32 r4_word_004f19ac;
extern u32 r4_word_004f19c8;
extern u32 r4_word_004f19f4;
extern u32 r4_word_004f1ab0;
extern u32 r4_word_004f1b5c;
extern u32 r4_word_004f1b88;
extern u32 r4_word_004f1bbc;
extern u32 r4_word_004f1bd8;
extern u32 r4_word_004f1c08;
extern u32 r4_word_004f1c44;
extern u32 r4_word_004f1c70;
extern u32 r4_word_004f1ccc;
extern u32 r4_word_004f1d70;
extern u32 r4_word_004f1d8c;
extern u32 r4_word_004f1dc8;
extern u32 r4_word_004f1e44;
extern u32 r4_word_004f1fd8;
extern u32 r4_word_004f1ff4;
extern u32 r4_word_004f2010;
extern u32 r4_word_004f202c;
extern u32 r4_word_004f2058;
extern u32 r4_word_004f2114;
extern u32 r4_word_004f2140;
extern u32 r4_word_004f21ec;
extern u32 r4_word_004f220c;
extern u32 r4_word_004f2230;
extern u32 r4_word_004f2428;
extern u32 r4_word_004f28b0;
extern u32 r4_word_004f2d78;
extern u32 r4_word_004f2d94;
extern u32 r4_word_004f2db0;
extern u32 r4_word_004f2dcc;
extern u32 r4_word_004f2de8;
extern u32 r4_word_004f2e04;
extern u32 r4_word_004f2e24;
extern u32 r4_word_004f2e40;
extern u32 r4_word_004f2e60;
extern u32 r4_word_004f2e7c;
extern u32 r4_word_004f2e98;
extern u32 r4_word_004f2eb4;
extern u32 r4_word_004f2ed0;
extern u32 r4_word_004fb17c;
extern u32 r4_word_004fb19c;
extern u32 r4_word_004fb1b8;
extern u32 r4_word_004fb1d4;
extern u32 r4_word_004fb1f4;
extern u8 r4_data_004b3440[];
extern u8 r4_data_004b4d28[];
extern u8 r4_data_004ba340[];
extern u8 r4_data_004c2aa0[];
extern u8 r4_data_004c3070[];
extern u8 r4_data_004c4028[];
extern u8 r4_data_004c4158[];
extern u8 r4_data_004c7870[];
extern u8 r4_data_004cb440[];
extern u8 r4_data_004cb8b0[];
extern u8 r4_data_004cba50[];
extern u8 r4_data_004cbd98[];
extern u8 r4_data_004cc3e0[];
extern u8 r4_data_004cc618[];
extern u8 r4_data_004cc678[];
extern u8 r4_data_004cc698[];
extern u8 r4_data_004cdef8[];
extern u8 r4_data_004ce0c0[];
extern u8 r4_data_004cea20[];
extern u8 r4_data_004cebb0[];

/* Function prototypes. */
u32 r4_getter_001d1b30(void);
u32 r4_thunk_001d1b6c(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001d1e8c(void *a0, void *a1, void *a2, void *a3);
void r4_store_jump_001d2684(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001d4374(void);
u32 r4_thunk_001d4380(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001d4a60(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001d4a68(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_001d68b0(void);
u32 r4_thunk_001d68bc(void *a0, void *a1, void *a2, void *a3);
u32 r4_member_address_001d68f4(u32 self);
u32 r4_member_address_001d68fc(u32 self);
u32 r4_member_address_001d6904(u32 self);
u32 r4_make_001da920(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001da970(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001db9e4(void);
u32 r4_thunk_001db9f0(void *a0, void *a1, void *a2, void *a3);
u32 r4_member_address_001dba28(u32 self);
u32 r4_member_address_001dba30(u32 self);
u32 r4_member_address_001dba38(u32 self);
u32 r4_thunk_001dd19c(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001de350(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001de3a0(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_thunk_001e0c0c(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001e0c14(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001e0c24(void *a0, void *a1, void *a2, void *a3);
u32 r4_store_jump_001e0c98(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001e0d18(void);
u32 r4_thunk_001e0d54(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001e4c54(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001e8f9c(void);
u32 r4_thunk_001e8fa8(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001e92c4(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001e9314(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001e94c0(void);
u32 r4_thunk_001e94cc(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001e97e8(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001e9838(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001e99e4(void);
u32 r4_thunk_001e99f0(void *a0, void *a1, void *a2, void *a3);
void r4_set_field_001e9a28(void *self, u32 value);
u32 r4_member_address_001e9abc(u32 self);
u32 r4_member_address_001e9ac4(u32 self);
u32 r4_make_001ebbf0(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_thunk_001ec9dc(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001ec9ec(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001ecaa4(void *out, u32 a1, u32 a2, u32 a3);
void r4_destroy_member_001ecbb8(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001ecbf0(void);
u32 r4_thunk_001ecc2c(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_001ed6e8(void);
u32 r4_thunk_001ed724(void *a0, void *a1, void *a2, void *a3);
u32 r4_member_address_001ed72c(u32 self);
u32 r4_member_address_001ed734(u32 self);
u32 r4_member_address_001ed73c(u32 self);
u32 r4_member_address_001ed744(u32 self);
u32 r4_member_address_001ed74c(u32 self);
u32 r4_member_address_001ed754(u32 self);
u32 r4_member_address_001ed75c(u32 self);
u32 r4_member_address_001ed764(u32 self);
u32 r4_make_001efc40(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001efc90(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001f143c(void);
u32 r4_thunk_001f1478(void *a0, void *a1, void *a2, void *a3);
void *r4_construct_001f1918(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001f1a90(void);
u32 r4_thunk_001f1acc(void *a0, void *a1, void *a2, void *a3);
void *r4_construct_001f1f6c(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001f20e4(void);
u32 r4_thunk_001f20f0(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001f2e50(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001f2ea0(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001f3860(void);
u32 r4_thunk_001f389c(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001f5780(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001f57d0(void *out, u32 a1, u32 a2, u32 a3);
void *r4_return_first_arg_001f5b24(void *a0);
u32 r4_getter_001f78d4(void);
u32 r4_thunk_001f78e0(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001f85d0(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001f86c0(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001f8710(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001f88bc(void);
u32 r4_thunk_001f88c8(void *a0, void *a1, void *a2, void *a3);
u32 r4_member_address_001f8900(u32 self);
u32 r4_thunk_001f8b98(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001f8c10(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_001f9934(void);
u32 r4_thunk_001f9970(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001f9ab0(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001f9ac8(void *a0, void *a1, void *a2, void *a3);
u32 r4_store_jump_001f9e00(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001f9f80(void);
u32 r4_thunk_001f9fbc(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fa2d8(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fa2e0(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fa2e8(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fa2f0(void *a0, void *a1, void *a2, void *a3);
void r4_store_jump_001fa3f4(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001fa414(void);
u32 r4_thunk_001fa420(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fa8d8(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_001fadfc(void);
u32 r4_thunk_001fae38(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fb120(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_001fb128(void);
u32 r4_thunk_001fb134(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fbc94(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_001fc3b4(void);
u32 r4_thunk_001fc3c0(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fd3b8(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fd3c0(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001fd3d0(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001feab8(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001feb08(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001ff55c(void);
u32 r4_thunk_001ff568(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001ff794(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_001ff7a4(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_001ff87c(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_001ff8cc(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_001ffa78(void);
u32 r4_thunk_001ffa84(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_00200204(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_00200bd0(void);
u32 r4_thunk_00200bdc(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_002026a0(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_002026f0(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_00202e14(void);
u32 r4_thunk_00202e50(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0020415c(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_00204e08(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_00204e58(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_002079b8(void);
u32 r4_thunk_002079f4(void *a0, void *a1, void *a2, void *a3);
void *r4_construct_00207a2c(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_00208060(void);
u32 r4_thunk_0020809c(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_002084bc(void);
u32 r4_thunk_002084f8(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00208918(void);
u32 r4_thunk_00208954(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00208b9c(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00208f80(void);
u32 r4_thunk_00208f8c(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00209868(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_002099bc(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_00209a0c(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_0020a844(void);
u32 r4_thunk_0020a850(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0020ab5c(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_0020ae4c(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_0020ae9c(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_0020b03c(void);
u32 r4_thunk_0020b048(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0020bd20(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0020bd28(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0020bd38(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_0020d70c(void);
u32 r4_thunk_0020d748(void *a0, void *a1, void *a2, void *a3);
void *r4_construct_0020d780(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_0020de30(void);
u32 r4_thunk_0020de3c(void *a0, void *a1, void *a2, void *a3);
u32 r4_zero_0020df28(void);
u32 r4_destroy_0020e868(void *self, u32 a1, u32 a2, u32 a3);
void r4_set_two_fields_0020e8e0(void *self, u32 a1, u32 a2);
u32 r4_getter_002101ac(void);
u32 r4_thunk_002101e8(void *a0, void *a1, void *a2, void *a3);
u32 r4_assign_make_00210940(void *out, u32 a1, u32 a2, u32 a3);
void r4_set_field_00213b28(void *self, u32 value);
u32 r4_ptr_field_getter_002149a8(void *self);
u32 r4_ptr_field_getter_002149b4(void *self);
u32 r4_destroy_member_002150fc(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_field_002157f0(void *self);
u32 r4_thunk_00216718(void *a0, void *a1, void *a2, void *a3);
void r4_destroy_member_00216840(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_destroy_member_002169a0(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_002172dc(void);
u32 r4_thunk_00217318(void *a0, void *a1, void *a2, void *a3);
void r4_thunk_00217380(void *a0, void *a1, void *a2, void *a3);
u32 r4_field_002173cc(void *self);
u32 r4_getter_002403e0(void);
u32 r4_thunk_0024041c(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00240960(void *a0, void *a1, void *a2, void *a3);
u32 r4_assign_make_0024109c(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_destroy_00241110(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_002492f0(void *self, u32 a1, u32 a2, u32 a3);
void r4_store_jump_00249f28(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_member_address_0024cf48(u32 self);
u32 r4_const_0024d7a4(void);
u32 r4_getter_0024dc88(void);
u32 r4_thunk_0024dc94(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_0024e158(void);
u32 r4_thunk_0024e164(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_0024e61c(void);
u32 r4_thunk_0024e628(void *a0, void *a1, void *a2, void *a3);
void *r4_construct_0024e660(void *self, u32 a1, u32 a2, u32 a3);
void *r4_call_return_self_0024e6c0(void *self, u32 a1, u32 a2, u32 a3);
void *r4_call_return_self_0024e6f0(void *self, u32 a1, u32 a2, u32 a3);
void *r4_call_return_self_0024e720(void *self, u32 a1, u32 a2, u32 a3);
void *r4_call_return_self_0024e750(void *self, u32 a1, u32 a2, u32 a3);
void *r4_call_return_self_0024e780(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_thunk_0024ea98(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0024eaa8(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0024eab0(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_0024f074(void);
u32 r4_thunk_0024f080(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0024f224(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00251140(void);
u32 r4_thunk_0025114c(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00251878(void);
u32 r4_thunk_00251884(void *a0, void *a1, void *a2, void *a3);
void *r4_construct_00251d70(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_getter_00251fec(void);
u32 r4_thunk_00252000(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00252010(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_002521a0(void *a0, void *a1, void *a2, void *a3);
void *r4_call_return_self_002527fc(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_thunk_002537fc(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_002548cc(void);
u32 r4_thunk_002548d8(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_002550cc(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00255160(void);
u32 r4_thunk_0025516c(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00255630(void);
u32 r4_thunk_0025563c(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00255af4(void);
u32 r4_thunk_00255b00(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00255fbc(void);
u32 r4_thunk_00255fc8(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00256484(void);
u32 r4_thunk_00256490(void *a0, void *a1, void *a2, void *a3);
void *r4_return_first_arg_002578b0(void *a0);
void r4_empty_002578b8(void);
void r4_empty_00257b7c(void);
void r4_thunk_00257b84(void *a0, void *a1, void *a2, void *a3);
u32 r4_getter_00257bd4(void);
void r4_thunk_00257c54(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00257c6c(void *a0, void *a1, void *a2, void *a3);
void r4_empty_00257cf4(void);
void r4_empty_00257cfc(void);
u32 r4_getter_00258f74(void);
u32 r4_thunk_00258f80(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00259190(void *a0, void *a1, void *a2, void *a3);
u32 r4_destroy_member_00259354(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_destroy_member_0025938c(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_thunk_0025940c(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00259414(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0025941c(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00259424(void *a0, void *a1, void *a2, void *a3);
u32 r4_member_address_00259444(u32 self);
u32 r4_getter_0025970c(void);
u32 r4_thunk_00259718(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_00259be8(void *a0, void *a1, void *a2, void *a3);
u32 r4_assign_make_0025a0c8(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_0025b374(void);
u32 r4_thunk_0025b380(void *a0, void *a1, void *a2, void *a3);
void r4_set_field_0025b504(void *self, u32 value);
u32 r4_assign_make_0025bc4c(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_0025cbb0(void);
u32 r4_thunk_0025cbec(void *a0, void *a1, void *a2, void *a3);
u32 r4_member_address_0025cbf4(u32 self);
u32 r4_make_0025cf20(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_0025cf70(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_getter_0025d578(void);
u32 r4_forward_0025d584(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_0025d58c(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_0025d594(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_0025d5b4(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_0025d5bc(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_member_address_0025d5c4(u32 self);
void r4_set_field_0025d5d4(void *self, u32 value);
u32 r4_thunk_0025d5dc(void *a0, void *a1, void *a2, void *a3);
u32 r4_field_0025d624(void *self);
u32 r4_thunk_0025dbc0(void *a0, void *a1, void *a2, void *a3);
u32 r4_thunk_0025dbd0(void *a0, void *a1, void *a2, void *a3);
u32 r4_make_0025eab8(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_assign_make_0025eb08(void *out, u32 a1, u32 a2, u32 a3);
u32 r4_destroy_member_002606e4(void *self, u32 a1, u32 a2, u32 a3);
u32 r4_destroy_member_00260990(void *self, u32 a1, u32 a2, u32 a3);

#endif
