/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - Adhoc v12 VM, readable rewrite.
 *
 * One subsystem header for the rewrite/adhoc source files.  The guest layout of
 * every struct is documented in its comments; pointer fields are native pointers in
 * this rewrite (4 bytes on the PSP build, 8 bytes on the x86-64 build).  Fixed-width
 * fields keep their 32-bit offsets on the psp-gcc target, where the checks below
 * assert them.
 */
#ifndef GT_ADHOC_H
#define GT_ADHOC_H

#include "../include/gt_types.h"
#include "../include/types/adhoc_ui.h"

#ifdef __SIZEOF_POINTER__
#if __SIZEOF_POINTER__ == 4
#define GT_ADHOC_32BIT_LAYOUT 1
#endif
#endif

static __inline__ __attribute__((unused)) u32 gt_load_u32(const void *p)
{
    u32 v;
    __builtin_memcpy(&v, p, 4);
    return v;
}

static __inline__ __attribute__((unused)) void gt_store_u32(void *p, u32 v)
{
    __builtin_memcpy(p, &v, 4);
}

/* Allegrex sqrt.s; host build uses the hardware sqrt. */
static __inline__ __attribute__((unused)) float gt_sqrtf(float x)
{
#ifdef __mips__
    float y;
    __asm__("sqrt.s %0, %1" : "=f"(y) : "f"(x));
    return y;
#else
    return __builtin_sqrtf(x);
#endif
}

/* COW string rep fields: length at chars-0xC, refcount at chars-4. */
#define GT_STRING_LEN(text) gt_load_u32((const char *)(text) - 0xC)
#define GT_STRING_SET_LEN(text, value) gt_store_u32((char *)(text) - 0xC, (value))
#define GT_STRING_REP(text) ((char *)(text) - 0xC)

typedef struct GtAdhocStringRep {
    u32 length;    /* +0x00 */
    u32 capacity;  /* +0x04 */
    s32 refs;      /* +0x08 */
    char chars[1]; /* +0x0C */
} GtAdhocStringRep;
#define GT_STRING_REFCOUNT(text) (((GtAdhocStringRep *)(void *)GT_STRING_REP(text))->refs)

/* ------------------------------------------------------------------------------ */
/* Strings and symbols                                                            */
/* ------------------------------------------------------------------------------ */

/* libstdc++ copy-on-write std::string: the 4-byte guest slot holds a pointer to the
 * character data; the shared empty representation starts 12 bytes before it. */
typedef char GtAdhocString;

/* Interned Adhoc symbol (0x0C bytes in the guest): +0 refcount, +4 name string, +8 tag. */
typedef struct GtAdhocSymbol {
    u32 refs;             /* +0x00 */
    GT_PTR32(GtAdhocString) text;  /* +0x04 */
    u32 field_08;         /* +0x08 */
} GtAdhocSymbol;

#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocSymbol) == 0x0C, "GtAdhocSymbol size");
_Static_assert(offsetof(GtAdhocSymbol, text) == 0x04, "GtAdhocSymbol text");
_Static_assert(offsetof(GtAdhocSymbol, field_08) == 0x08, "GtAdhocSymbol field_08");
#endif

/* ------------------------------------------------------------------------------ */
/* Refcounted objects (HObject / HValue prefix)                                   */
/* ------------------------------------------------------------------------------ */

typedef struct GtAdhocObject GtAdhocObject;
typedef struct GtAdhocValueVtbl GtAdhocValueVtbl;

/* Common prefix (0x14 bytes in the guest): vtable, strong count, weak count, two words. */
struct GtAdhocObject {
    GT_PTR32(const GtAdhocValueVtbl) vtbl; /* +0x00 */
    u32 strong_refs;              /* +0x04 */
    u32 weak_refs;                /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 field_10;                 /* +0x10 */
};

#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocObject) == 0x14, "GtAdhocObject size");
_Static_assert(offsetof(GtAdhocObject, strong_refs) == 0x04, "strong_refs offset");
_Static_assert(offsetof(GtAdhocObject, weak_refs) == 0x08, "weak_refs offset");
_Static_assert(offsetof(GtAdhocObject, field_0c) == 0x0C, "field_0c offset");
_Static_assert(offsetof(GtAdhocObject, field_10) == 0x10, "field_10 offset");
#endif

/* Virtual table of an Adhoc value/object, indexed by guest word offset.  Only the
 * slots reached by this subsystem are named; the rest pad the table. */
typedef void (*GtFn_GtAdhocValueVtbl_slot_00)(void);
typedef void (*GtFn_GtAdhocValueVtbl_destroy)(GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_dispose)(GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_to_string)(GT_PTR32(GtAdhocString) *, GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_10)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_14)(void);
typedef void *(*GtFn_GtAdhocValueVtbl_lookup_method)(GtAdhocObject *, void *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_value_1c)(GtAdhocObject *, void *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_20)(GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_24)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_28)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_2c)(void);
typedef u32 (*GtFn_GtAdhocValueVtbl_to_bool)(GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_34)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_38)(void);
typedef s32 (*GtFn_GtAdhocValueVtbl_to_int)(GtAdhocObject *);
typedef u64 (*GtFn_GtAdhocValueVtbl_to_long)(GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_44)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_48)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_4c)(void);
typedef u64 (*GtFn_GtAdhocValueVtbl_to_ulong)(GtAdhocObject *);
typedef float (*GtFn_GtAdhocValueVtbl_to_float)(GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_58)(void);
typedef void (*GtFn_GtAdhocValueVtbl_to_symbol)(void *, GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_to_operator_value)(void *, GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_64)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_68)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_6c)(void);
typedef void (*GtFn_GtAdhocValueVtbl_element_get)(void *, GtAdhocObject *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_74)(void);
typedef u32 (*GtFn_GtAdhocValueVtbl_has_array)(GtAdhocObject *);
typedef u32 (*GtFn_GtAdhocValueVtbl_array_count)(GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_80)(void);
typedef void (*GtFn_GtAdhocValueVtbl_array_get)(void *, GtAdhocObject *, u32);
typedef void (*GtFn_GtAdhocValueVtbl_array_set)(GtAdhocObject *, u32, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_8c)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_90)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_94)(void);
typedef u32 (*GtFn_GtAdhocValueVtbl_defined)(GtAdhocObject *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_9c)(void);
typedef void *(*GtFn_GtAdhocValueVtbl_map_insert)(GtAdhocObject *, void *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_a4)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_a8)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_ac)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_b0)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_b4)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_b8)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_bc)(void);
typedef void (*GtFn_GtAdhocValueVtbl_assign_copy)(GtAdhocObject *, void *);
typedef u32 (*GtFn_GtAdhocValueVtbl_assign_from)(GtAdhocObject *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_c8)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_cc)(void);
typedef void (*GtFn_GtAdhocValueVtbl_call)(GtAdhocObject *, void *, u32, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_d4)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_d8)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_dc)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_e0)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_e4)(void);
typedef void (*GtFn_GtAdhocValueVtbl_selector)(GtAdhocObject *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_ec)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_f0)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_f4)(void);
typedef u32 (*GtFn_GtAdhocValueVtbl_is_defined_value)(GtAdhocObject *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_fc)(void);
typedef void (*GtFn_GtAdhocValueVtbl_define_110)(GtAdhocObject *, void *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_104)(void);
typedef u32 (*GtFn_GtAdhocValueVtbl_set_name)(void *, ...);
typedef void (*GtFn_GtAdhocValueVtbl_find_member)(GtAdhocObject *, void *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_110)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_114)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_118)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_11c)(void);
typedef void (*GtFn_GtAdhocValueVtbl_initialize)(GtAdhocObject *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_164)(void);
typedef void (*GtFn_GtAdhocValueVtbl_remove_child)(GtAdhocObject *, void *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_append_child)(GtAdhocObject *, void *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_23c)(void);
typedef void (*GtFn_GtAdhocValueVtbl_clear_child)(GtAdhocObject *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_244)(void);
typedef void (*GtFn_GtAdhocValueVtbl_slot_248)(void);
typedef void (*GtFn_GtAdhocValueVtbl_clear_window)(GtAdhocObject *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_apply_append)(GtAdhocObject *, void *);
typedef void (*GtFn_GtAdhocValueVtbl_slot_254)(void);
struct GtAdhocValueVtbl {
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_00) slot_00;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_destroy) destroy;                          /* +0x04 delete */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_dispose) dispose;                          /* +0x08 dispose */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_to_string) to_string;   /* +0x0C */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_10) slot_10;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_14) slot_14;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_lookup_method) lookup_method; /* +0x18 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_value_1c) value_1c;       /* +0x1C */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_20) slot_20;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_24) slot_24;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_28) slot_28;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_2c) slot_2c;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_to_bool) to_bool;                           /* +0x30 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_34) slot_34;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_38) slot_38;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_to_int) to_int;                            /* +0x3C */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_to_long) to_long;                           /* +0x40 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_44) slot_44;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_48) slot_48;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_4c) slot_4c;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_to_ulong) to_ulong;                          /* +0x50 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_to_float) to_float;                       /* +0x54 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_58) slot_58;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_to_symbol) to_symbol;        /* +0x5C */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_to_operator_value) to_operator_value;     /* +0x60 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_64) slot_64;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_68) slot_68;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_6c) slot_6c;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_element_get) element_get; /* +0x70 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_74) slot_74;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_has_array) has_array;                         /* +0x78 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_array_count) array_count;                       /* +0x7C */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_80) slot_80;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_array_get) array_get;  /* +0x84 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_array_set) array_set;/* +0x88 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_8c) slot_8c;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_90) slot_90;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_94) slot_94;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_defined) defined;               /* +0x98 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_9c) slot_9c;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_map_insert) map_insert; /* +0xA0 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_a4) slot_a4;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_a8) slot_a8;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_ac) slot_ac;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_b0) slot_b0;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_b4) slot_b4;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_b8) slot_b8;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_bc) slot_bc;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_assign_copy) assign_copy;           /* +0xC0 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_assign_from) assign_from;         /* +0xC4 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_c8) slot_c8;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_cc) slot_cc;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_call) call; /* +0xD0 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_d4) slot_d4;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_d8) slot_d8;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_dc) slot_dc;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_e0) slot_e0;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_e4) slot_e4;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_selector) selector;            /* +0xE8 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_ec) slot_ec;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_f0) slot_f0;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_f4) slot_f4;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_is_defined_value) is_defined_value;                  /* +0xF8 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_fc) slot_fc;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_define_110) define_110;     /* +0x100 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_104) slot_104;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_set_name) set_name;                              /* +0x108 (per-class) */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_find_member) find_member; /* +0x10C */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_110) slot_110;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_114) slot_114;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_118) slot_118;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_11c) slot_11c[17];                                    /* +0x11C..+0x15C */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_initialize) initialize;        /* +0x160 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_164) slot_164[52];                                    /* +0x164..+0x230 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_remove_child) remove_child; /* +0x234 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_append_child) append_child; /* +0x238 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_23c) slot_23c;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_clear_child) clear_child;       /* +0x240 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_244) slot_244;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_248) slot_248;
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_clear_window) clear_window;      /* +0x24C */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_apply_append) apply_append;      /* +0x250 */
    GT_FNPTR32(GtFn_GtAdhocValueVtbl_slot_254) slot_254;
};

/* Boxed scalar object: the HValue prefix followed by the value at +0x14. */
typedef struct GtAdhocValue {
    GtAdhocObject base;
    u32 value_14; /* int / float bits / bool / low u32 of a 64-bit value */
} GtAdhocValue;
typedef struct GtAdhocFloatValue {
    GtAdhocObject base;
    float value_14;
} GtAdhocFloatValue;

typedef struct GtAdhocBoolValue {
    GtAdhocObject base;
    u8 value_14;
    u8 pad_15[3];
} GtAdhocBoolValue;

typedef struct GtAdhocLongValue {
    GtAdhocObject base;
    u32 field_14;
    u32 lo_18;
    u32 hi_1c;
} GtAdhocLongValue;

/* HSymbol value object (0x18 bytes guest): base object + symbol pointer at +0x14. */
typedef struct GtAdhocSymbolObject {
    GtAdhocObject base;
    GT_PTR32(GtAdhocSymbol) symbol;
} GtAdhocSymbolObject;

#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocSymbolObject) == 0x18, "GtAdhocSymbolObject size");
_Static_assert(offsetof(GtAdhocSymbolObject, symbol) == 0x14, "symbol offset");
#endif

/* HArray: HValue prefix followed by a vector of holders at +0x14. */
typedef struct GtAdhocArray {
    GT_PTR32(const GtAdhocValueVtbl) vtbl; /* +0x00 */
    u32 strong_refs;              /* +0x04 */
    u32 weak_refs;                /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 field_10;                 /* +0x10 */
    GT_PTR32(GT_PTR32(GtAdhocObject)) begin;        /* +0x14 */
    GT_PTR32(GT_PTR32(GtAdhocObject)) end;          /* +0x18 */
    GT_PTR32(GT_PTR32(GtAdhocObject)) cap;          /* +0x1C */
} GtAdhocArray;

/* A polymorphic value-holder slot: the guest stores one object pointer. */
typedef GtAdhocObject *GtAdhocHolder;

/* ------------------------------------------------------------------------------ */
/* Byte streams and container reader                                              */
/* ------------------------------------------------------------------------------ */

typedef struct GtAdhocStream GtAdhocStream;
typedef struct GtAdhocStreamVtbl GtAdhocStreamVtbl;

typedef void (*GtFn_GtAdhocStreamVtbl_slot_000)(void);
typedef void *(*GtFn_GtAdhocStreamVtbl_write)(GtAdhocStream *, const void *, u32);
typedef u32 (*GtFn_GtAdhocStreamVtbl_read)(GtAdhocStream *, void *, u32);
typedef void (*GtFn_GtAdhocStreamVtbl_slot_114)(void);
typedef void (*GtFn_GtAdhocStreamVtbl_slot_118)(void);
typedef void (*GtFn_GtAdhocStreamVtbl_destroy)(GtAdhocStream *);
struct GtAdhocStreamVtbl {
    GT_FNPTR32(GtFn_GtAdhocStreamVtbl_slot_000) slot_000[67]; /* guest offsets 0x000..0x108 */
    GT_FNPTR32(GtFn_GtAdhocStreamVtbl_write) write; /* +0x10C */
    GT_FNPTR32(GtFn_GtAdhocStreamVtbl_read) read;        /* +0x110 */
    GT_FNPTR32(GtFn_GtAdhocStreamVtbl_slot_114) slot_114;
    GT_FNPTR32(GtFn_GtAdhocStreamVtbl_slot_118) slot_118;
    GT_FNPTR32(GtFn_GtAdhocStreamVtbl_destroy) destroy;                         /* +0x11C */
};

struct GtAdhocStream {
    GT_PTR32(const GtAdhocStreamVtbl) vtbl; /* +0x00 */
};

/* HStream reader state (guest size 0x2C). */
typedef struct GtAdhocReader {
    GT_PTR32(GtAdhocStream) stream;        /* +0x00 smart pointer to HStream */
    u32 field_04;                 /* +0x04 */
    u32 field_08;                 /* +0x08 list sentinel word */
    GT_PTR32(void) tree_root;              /* +0x0C tree node root */
    GT_PTR32(void) list_10;                /* +0x10 = &field_08 */
    GT_PTR32(void) list_14;                /* +0x14 = &field_08 */
    u32 field_18;                 /* +0x18 */
    GT_PTR32(GT_PTR32(GtAdhocString)) symbols_begin;/* +0x1C vector of interned names */
    GT_PTR32(GT_PTR32(GtAdhocString)) symbols_end;  /* +0x20 */
    GT_PTR32(GT_PTR32(GtAdhocString)) symbols_cap;  /* +0x24 */
    u32 version;                  /* +0x28 bytecode/frame version */
} GtAdhocReader;

#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocReader) == 0x2C, "GtAdhocReader size");
_Static_assert(offsetof(GtAdhocReader, stream) == 0x00, "reader stream");
_Static_assert(offsetof(GtAdhocReader, symbols_begin) == 0x1C, "reader symbols");
_Static_assert(offsetof(GtAdhocReader, version) == 0x28, "reader version");
#endif

/* The proto-vector layout used by the reader's symbol table. */
typedef struct GtAdhocStringVec {
    GT_PTR32(GT_PTR32(GtAdhocString)) begin; /* +0 */
    GT_PTR32(GT_PTR32(GtAdhocString)) end;   /* +4 */
    GT_PTR32(GT_PTR32(GtAdhocString)) cap;   /* +8 */
} GtAdhocStringVec;

typedef struct __attribute__((__may_alias__)) GtAdhocSymbolVec {
    GT_PTR32(GT_PTR32(GtAdhocSymbol)) begin; /* +0 */
    GT_PTR32(GT_PTR32(GtAdhocSymbol)) end;   /* +4 */
    GT_PTR32(GT_PTR32(GtAdhocSymbol)) cap;   /* +8 */
} GtAdhocSymbolVec;

/* ------------------------------------------------------------------------------ */
/* Instructions, code, function instances                                         */
/* ------------------------------------------------------------------------------ */

typedef struct GtAdhocInstr GtAdhocInstr;
typedef struct GtAdhocInstrVtbl GtAdhocInstrVtbl;
typedef struct GtAdhocInstrDispatch GtAdhocInstrDispatch;
typedef struct GtAdhocThread GtAdhocThread;

/* Instruction vtable (guest word offsets +0x08..+0x18). */
typedef void (*GtFn_GtAdhocInstrVtbl_slot_00)(void);
typedef void (*GtFn_GtAdhocInstrVtbl_slot_04)(void);
typedef void (*GtFn_GtAdhocInstrVtbl_set_line)(GtAdhocInstr *, u32);
typedef void (*GtFn_GtAdhocInstrVtbl_dispose)(GtAdhocInstr *);
typedef u32 (*GtFn_GtAdhocInstrVtbl_size)(GtAdhocInstr *);
typedef void (*GtFn_GtAdhocInstrVtbl_execute)(GtAdhocInstr *, GtAdhocThread *);
typedef void (*GtFn_GtAdhocInstrVtbl_read)(GtAdhocInstr *, GtAdhocReader *);
struct GtAdhocInstrVtbl {
    GT_FNPTR32(GtFn_GtAdhocInstrVtbl_slot_00) slot_00;
    GT_FNPTR32(GtFn_GtAdhocInstrVtbl_slot_04) slot_04;
    GT_FNPTR32(GtFn_GtAdhocInstrVtbl_set_line) set_line;          /* +0x08 */
    GT_FNPTR32(GtFn_GtAdhocInstrVtbl_dispose) dispose;                     /* +0x0C */
    GT_FNPTR32(GtFn_GtAdhocInstrVtbl_size) size;                         /* +0x10 */
    GT_FNPTR32(GtFn_GtAdhocInstrVtbl_execute) execute; /* +0x14 */
    GT_FNPTR32(GtFn_GtAdhocInstrVtbl_read) read; /* +0x18 */
};

typedef struct GtAdhocThread GtAdhocThread;
typedef struct GtAdhocCode GtAdhocCode;
typedef struct GtAdhocInst GtAdhocInst;
typedef struct GtAdhocParam GtAdhocParam;

/* One guest word of instruction operands: a scalar or a pointer, pointer-sized on
 * both build targets so the 3-word symbol-list vector keeps its layout. */
typedef union GtAdhocWord {
    GT_PTR32(void) ptr;
    u32 u;
    GT_PTR32(GtAdhocSymbol) sym;
    GT_PTR32(GtAdhocCode) code;
    GT_PTR32(GtAdhocInstr) instr;
    GT_PTR32(GtAdhocString) str;
    GT_PTR32(GtAdhocObject) obj;
} GtAdhocWord;

/* One decoded instruction.  Operands sit after the opcode byte in the instruction
 * object; the guest layouts are 8..0x1C bytes (base 8 bytes + operands). */
struct GtAdhocInstr {
    GT_PTR32(const GtAdhocInstrVtbl) vtbl; /* +0x00 */
    u32 opcode_line;              /* +0x04: opcode in low byte, line << 8 */
    GtAdhocWord operands[5];      /* +0x08..+0x18: operands */
};

/* One formal parameter entry in HCode +0x18 (or captured entry at +0x24), 0x0C bytes. */
struct GtAdhocParam {
    GT_PTR32(GtAdhocSymbol) name;  /* +0x00 */
    s32 local_index;      /* +0x04 */
    GT_PTR32(GtAdhocObject) value; /* +0x08 default/bound holder */
};

/* Function code object HCode (0x34 bytes). */
struct GtAdhocCode {
    GT_PTR32(const GtAdhocValueVtbl) vtbl; /* +0x00 */
    u32 strong_refs;              /* +0x04 */
    u32 weak_refs;                /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 field_10;                 /* +0x10 */
    GT_PTR32(GtAdhocObject) scope;         /* +0x14 weak reference to defining scope */
    GT_PTR32(GtAdhocParam) params_begin;   /* +0x18 vector of params */
    GT_PTR32(GtAdhocParam) params_end;     /* +0x1C */
    GT_PTR32(GtAdhocParam) params_cap;     /* +0x20 */
    GT_PTR32(GtAdhocParam) captured_begin; /* +0x24 */
    GT_PTR32(GtAdhocParam) captured_end;   /* +0x28 */
    GT_PTR32(GtAdhocParam) captured_cap;   /* +0x2C */
    GT_PTR32(GtAdhocInst) inst;            /* +0x30 */
};

/* HInst: function instance with frame metadata (0x3C bytes). */
struct GtAdhocInst {
    GT_PTR32(const GtAdhocValueVtbl) vtbl; /* +0x00 */
    u32 strong_refs;              /* +0x04 */
    u32 weak_refs;                /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 stack_size;               /* +0x10 */
    u32 local_count;              /* +0x14 */
    u32 static_count;             /* +0x18 */
    GT_PTR32(GT_PTR32(GtAdhocInstr)) instr_begin;   /* +0x1C vector of instruction pointers */
    GT_PTR32(GT_PTR32(GtAdhocInstr)) instr_end;     /* +0x20 */
    GT_PTR32(GT_PTR32(GtAdhocInstr)) instr_cap;     /* +0x24 */
    GT_PTR32(GtAdhocString) source;        /* +0x28 source-file string */
    GT_PTR32(GtAdhocString) name;          /* +0x2C function/method name string */
    u32 line;                     /* +0x30 defining line */
    u32 version;                  /* +0x34 frame version */
    u8 has_debug;                 /* +0x38 */
    u8 has_rest;                  /* +0x39 */
    u8 pad_3a[2];
};

#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(offsetof(GtAdhocInstr, opcode_line) == 0x04, "instr opcode offset");
_Static_assert(offsetof(GtAdhocInstr, operands) == 0x08, "instr operand offset");
_Static_assert(offsetof(GtAdhocCode, params_begin) == 0x18, "code params");
_Static_assert(offsetof(GtAdhocCode, captured_begin) == 0x24, "code captured");
_Static_assert(offsetof(GtAdhocCode, inst) == 0x30, "code inst");
_Static_assert(sizeof(GtAdhocInst) == 0x3C, "GtAdhocInst size");
_Static_assert(offsetof(GtAdhocInst, instr_begin) == 0x1C, "inst instrs");
_Static_assert(offsetof(GtAdhocInst, source) == 0x28, "inst source");
_Static_assert(offsetof(GtAdhocInst, line) == 0x30, "inst line");
_Static_assert(offsetof(GtAdhocInst, version) == 0x34, "inst version");
_Static_assert(offsetof(GtAdhocInst, has_debug) == 0x38, "inst has_debug");
_Static_assert(offsetof(GtAdhocInst, has_rest) == 0x39, "inst has_rest");
#endif

/* Value stack (0x20-byte header followed by holder words). */
typedef struct GtAdhocValueStack {
    GT_PTR32(GT_PTR32(GtAdhocObject)) items; /* +0x00 */
    u32 capacity;          /* +0x04 */
    u32 static_count;      /* +0x08 */
    u32 local_base;        /* +0x0C */
    u32 max_local;         /* +0x10 */
    u32 stack_base;        /* +0x14 */
    u32 max_used;          /* +0x18 */
    u32 top;               /* +0x1C */
} GtAdhocValueStack;

/* Control-stack entries all share a vtable: call frame (0x24 bytes), scope
 * marker (0x08) and try record (0x0C) live in the thread's control vector. */
typedef struct GtAdhocFrameEntryVtbl GtAdhocFrameEntryVtbl;
typedef struct GtAdhocControlEntry {
    GT_PTR32(const GtAdhocFrameEntryVtbl) vtbl; /* +0x00 */
} GtAdhocControlEntry;

typedef struct GtAdhocCallFrame {
    GT_PTR32(const GtAdhocFrameEntryVtbl) vtbl; /* +0x00 */
    GT_PTR32(GtAdhocObject) scope;              /* +0x04 saved frame+0x30 */
    GT_PTR32(GtAdhocCode) code;                 /* +0x08 saved frame+0x34 */
    GT_PTR32(GT_PTR32(GtAdhocInstr)) pc;                 /* +0x0C saved frame+0x38 */
    GT_PTR32(GtAdhocValueStack) stack;          /* +0x10 saved frame+0x3C (holder slot in guest) */
    u32 base_pc;                       /* +0x14 saved frame+0x48 */
    GT_PTR32(GtAdhocString) field_18;           /* +0x18 string slot */
    GT_PTR32(GtAdhocString) field_1c;           /* +0x1C string slot */
    u32 line;                          /* +0x20 saved frame+0x18 */
} GtAdhocCallFrame;

/* A pushed scope (CLASS_DEFINE / MODULE_DEFINE / MODULE_CONSTRUCTOR). */
typedef struct GtAdhocScopeEntry {
    GT_PTR32(const GtAdhocFrameEntryVtbl) vtbl; /* +0x00 */
    GT_PTR32(GtAdhocObject) saved_scope;        /* +0x04 previous thread->scope */
} GtAdhocScopeEntry;

/* A TRY_CATCH record: catch target pc index and saved value-stack top. */
typedef struct GtAdhocTryEntry {
    GT_PTR32(const GtAdhocFrameEntryVtbl) vtbl; /* +0x00 */
    u32 target;                        /* +0x04 catch target pc index */
    u32 saved_top;                     /* +0x08 saved value-stack top */
} GtAdhocTryEntry;

#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocCallFrame) == 0x24, "GtAdhocCallFrame size");
_Static_assert(sizeof(GtAdhocScopeEntry) == 0x08, "GtAdhocScopeEntry size");
_Static_assert(sizeof(GtAdhocTryEntry) == 0x0C, "GtAdhocTryEntry size");
#endif

/* Source-position pair filled by a control frame's +0x14 method (tell/source). */
typedef struct GtAdhocErrorInfo {
    u32 line;                /* +0x00 */
    GT_PTR32(GtAdhocCode) code;       /* +0x04 */
    u32 field_08;            /* +0x08 */
} GtAdhocErrorInfo;

typedef void (*GtFn_GtAdhocFrameEntryVtbl_slot_00)(void);
typedef void (*GtFn_GtAdhocFrameEntryVtbl_destroy)(GtAdhocControlEntry *);
typedef u32 (*GtFn_GtAdhocFrameEntryVtbl_kind)(GtAdhocControlEntry *);
typedef void (*GtFn_GtAdhocFrameEntryVtbl_unwind)(GtAdhocControlEntry *, GtAdhocThread *);
typedef void (*GtFn_GtAdhocFrameEntryVtbl_restore)(GtAdhocControlEntry *, GtAdhocThread *);
typedef u32 (*GtFn_GtAdhocFrameEntryVtbl_describe)(GtAdhocControlEntry *, GtAdhocErrorInfo *);
struct GtAdhocFrameEntryVtbl {
    GT_FNPTR32(GtFn_GtAdhocFrameEntryVtbl_slot_00) slot_00;
    GT_FNPTR32(GtFn_GtAdhocFrameEntryVtbl_destroy) destroy;                  /* +0x04 */
    GT_FNPTR32(GtFn_GtAdhocFrameEntryVtbl_kind) kind;                      /* +0x08 */
    GT_FNPTR32(GtFn_GtAdhocFrameEntryVtbl_unwind) unwind; /* +0x0C */
    GT_FNPTR32(GtFn_GtAdhocFrameEntryVtbl_restore) restore;/* +0x10 */
    GT_FNPTR32(GtFn_GtAdhocFrameEntryVtbl_describe) describe; /* +0x14 */
};

/* HException object (throw/catch state pointer at frame+0x54, 0x18 bytes). */
typedef struct GtAdhocExceptionVtbl GtAdhocExceptionVtbl;
typedef struct GtAdhocException {
    GT_PTR32(const GtAdhocExceptionVtbl) vtbl; /* +0x00 */
    u32 strong_refs;                  /* +0x04 */
    u32 weak_refs;                    /* +0x08 */
    u32 field_0c;                     /* +0x0C */
    u32 field_10;                     /* +0x10 */
    GT_PTR32(GtAdhocString) message;           /* +0x14 */
} GtAdhocException;

typedef void (*GtFn_GtAdhocExceptionVtbl_slot_00)(void);
typedef void (*GtFn_GtAdhocExceptionVtbl_destroy)(GtAdhocException *);
typedef void (*GtFn_GtAdhocExceptionVtbl_dispose)(GtAdhocException *);
typedef void (*GtFn_GtAdhocExceptionVtbl_to_string)(GT_PTR32(GtAdhocString) *, GtAdhocException *);
typedef void (*GtFn_GtAdhocExceptionVtbl_slot_10)(void);
typedef void (*GtFn_GtAdhocExceptionVtbl_slot_14)(void);
typedef u32 (*GtFn_GtAdhocExceptionVtbl_is_pending)(GtAdhocException *);
struct GtAdhocExceptionVtbl {
    GT_FNPTR32(GtFn_GtAdhocExceptionVtbl_slot_00) slot_00;
    GT_FNPTR32(GtFn_GtAdhocExceptionVtbl_destroy) destroy;        /* +0x04 */
    GT_FNPTR32(GtFn_GtAdhocExceptionVtbl_dispose) dispose;        /* +0x08 */
    GT_FNPTR32(GtFn_GtAdhocExceptionVtbl_to_string) to_string; /* +0x0C */
    GT_FNPTR32(GtFn_GtAdhocExceptionVtbl_slot_10) slot_10;
    GT_FNPTR32(GtFn_GtAdhocExceptionVtbl_slot_14) slot_14;
    GT_FNPTR32(GtFn_GtAdhocExceptionVtbl_is_pending) is_pending;      /* +0x18 */
};

#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocException) == 0x18, "GtAdhocException size");
_Static_assert(offsetof(GtAdhocException, message) == 0x14, "GtAdhocException message");
#endif

/* HThread = VM frame / execution context (0x5C bytes). */
struct GtAdhocThread {
    GT_PTR32(const GtAdhocValueVtbl) vtbl;/* +0x00 */
    u32 strong_refs;              /* +0x04 */
    u32 weak_refs;                /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 field_10;                 /* +0x10 */
    GT_PTR32(GtAdhocString) field_14;      /* +0x14 */
    u32 line;                     /* +0x18 */
    GT_PTR32(GtAdhocObject) field_1c;      /* +0x1C */
    GT_PTR32(void) field_20;               /* +0x20 */
    GT_PTR32(GT_PTR32(GtAdhocControlEntry)) control_begin; /* +0x24 control-stack vector */
    GT_PTR32(GT_PTR32(GtAdhocControlEntry)) control_end;   /* +0x28 */
    GT_PTR32(GT_PTR32(GtAdhocControlEntry)) control_cap;   /* +0x2C */
    GT_PTR32(GtAdhocObject) scope;         /* +0x30 current module/class scope */
    GT_PTR32(GtAdhocCode) code;            /* +0x34 current HCode */
    GT_PTR32(GT_PTR32(GtAdhocInstr)) pc;            /* +0x38 current instruction pointer */
    GT_PTR32(GtAdhocValueStack) stack;     /* +0x3C value stack */
    u32 call_depth;               /* +0x40 */
    u32 field_44;                 /* +0x44 */
    u32 base_pc;                  /* +0x48 */
    GT_PTR32(GtAdhocObject) result;        /* +0x4C return-value holder */
    u32 state;                    /* +0x50 */
    GT_PTR32(GtAdhocException) exception;  /* +0x54 */
    u8 debug_flag;                /* +0x58 */
    u8 pad_59[3];
};

#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocThread) == 0x5C, "GtAdhocThread size");
_Static_assert(offsetof(GtAdhocThread, line) == 0x18, "thread line");
_Static_assert(offsetof(GtAdhocThread, control_begin) == 0x24, "thread control");
_Static_assert(offsetof(GtAdhocThread, scope) == 0x30, "thread scope");
_Static_assert(offsetof(GtAdhocThread, code) == 0x34, "thread code");
_Static_assert(offsetof(GtAdhocThread, pc) == 0x38, "thread pc");
_Static_assert(offsetof(GtAdhocThread, stack) == 0x3C, "thread stack");
_Static_assert(offsetof(GtAdhocThread, base_pc) == 0x48, "thread base_pc");
_Static_assert(offsetof(GtAdhocThread, result) == 0x4C, "thread result");
_Static_assert(offsetof(GtAdhocThread, state) == 0x50, "thread state");
_Static_assert(offsetof(GtAdhocThread, exception) == 0x54, "thread exception");
_Static_assert(offsetof(GtAdhocThread, debug_flag) == 0x58, "thread debug_flag");
#endif

/* ------------------------------------------------------------------------------ */
/* External helpers (symbols outside this subsystem)                              */
/* ------------------------------------------------------------------------------ */

/* Reference-counted holder operations. */
extern GT_PTR32(GtAdhocObject) gt_holder_null_004f2ed8;                     /* 0x004f2ed8 nil holder */
void gt_holder_copy(void *dst_slot, void *src_slot);              /* 0x257a78 */
void gt_holder_assign(void *dst_slot, void *object);              /* 0x257ad8 */
u32 gt_holder_release(void *slot);                               /* 0x2579ec */
void gt_holder_copy_thunk(void *dst_slot, void *src_slot);        /* 0x25dbc0 */
u32 gt_holder_copy_thunk2(void *dst_slot, void *src_slot);       /* 0x272ab4 */
void gt_holder_copy_257ab8(void *dst_slot, void *src_slot);       /* 0x257ab8 */
void gt_holder_copy_272abc(void *dst_slot, void *src_slot);       /* 0x272abc */
void gt_holder_copy_2b1004(void *dst_slot, void *src_slot);       /* 0x2b1004 */
void gt_holder_copy_28c470(void *dst_slot, void *src_slot);       /* 0x28c470 */
void gt_holder_copy_26de28(void *dst_slot, void *src_slot);       /* 0x26de28 */
void gt_holder_copy_2780d8(void *dst_slot, void *src_slot);       /* 0x2780d8 */
void gt_holder_init_empty(void *slot);                            /* 0x272aa0 */
void gt_obj_retain(void *object);                                 /* 0x257a28 */
void gt_obj_retain_weak(void *object);                            /* 0x257a08 */
void gt_obj_release(void *object);                                /* 0x257970 */
void gt_obj_release_weak(void *object);                           /* 0x257930 */
void *gt_alloc(u32 size, u32 align);                              /* 0x257c20 */
void gt_assert_fail(const char *message);                          /* 0x257b7c */
void gt_free(void *ptr, u32 size, u32 align);                     /* 0x331254 */
void gt_free_257c54(void *ptr, u32 size, u32 align);              /* 0x257c54 */

/* EBOOT string data referenced by address in this subsystem. */
extern const char s_HObject_004ac284[];
extern const char s_HValue_004ac28c[];
extern const char s_HModule_004ac2ac[];
extern const char s_HArray_004ac294[];
extern const char s_HADHOC_004ac368[];
extern const char s_HObject_004acb5c[];
extern const char s_HThread_004ac2d0[];
extern const char s_HObject_004aebb8[];
extern const char s_HInst_004ac2a4[];
extern const char s_HInst_004ade08[];
extern const char s_HCode_004ac2f0[];
extern const char s_HCode_004ae588[];
extern const char s_HFileStream_004ae65c[];
extern const char s_ADCH_004ae668[];
extern const char s_empty_0048bea4[];
extern const char s_HStringStream_004ae670[];
extern const char s__no_file__004ac2b4[];

/* libstdc++ copy-on-write strings. */
extern GtAdhocString gt_adhoc_empty_rep_00570fd0[];
#define gt_adhoc_empty_string (gt_adhoc_empty_rep_00570fd0 + 0xC)
void gt_string_assign(void *dst_slot, void *src_slot);            /* 0x3815e0 */
void gt_string_from_cstr(void *out_slot, const char *text, void *tmp); /* 0x381eb8 */
void gt_string_clear(void *slot);                                 /* 0x384ff8 */
void gt_string_erase(void *slot, u32 size, u32 extra);            /* 0x382674 (resize) */
void gt_string_assign_cstr(void *dst_slot, const char *src, u32 n); /* 0x3864c0 */
void gt_string_append_slot(void *dst, void *src, void *extra);    /* 0x385124 */
GT_PTR32(GtAdhocString) *gt_string_append_slot_00385054(GT_PTR32(GtAdhocString) *dst, GT_PTR32(GtAdhocString) *src); /* 0x385054 */
u32 gt_strlen(const char *text);                                  /* 0x331f60 */
void gt_string_rep_destroy(void *rep, void *alloc);               /* 0x38142c */
void *gt_string_rep_detach(void *rep, void *alloc, u32 arg);      /* 0x3814dc */
s32 gt_atomic_add(void *value, s32 delta);                        /* 0x35c804 */
void gt_vector_fill_insert_str(void *vec, void *pos, u32 n, const void *value); /* 0x42cf28 */
void gt_vector_erase_str(void *vec, void *first, void *last);     /* 0x42d1e0 */
void gt_vector_fill_insert_sym(void *vec, void *pos, u32 n, const void *value); /* 0x4214a8 */
void gt_vector_erase_sym(void *vec, void *first, void *last);     /* 0x420fdc */
void gt_vector_reserve_instr(void *vec, u32 n);                   /* 0x427fa0 */
void gt_vector_insert_instr(void *vec, void *pos, void *value);   /* 0x42809c */
void gt_vector_erase_instr(void *vec, void *first, void *last);   /* 0x4281fc */
void gt_vector_insert_ctrl(void *vec, void *pos, void *value);    /* 0x41eed8 */
void gt_vector_reserve_ctrl(void *vec, u32 n);                    /* 0x41eddc */
void gt_string_vector_ctor_range(void *vec, u32 n, void *value, void *tmp); /* 0x42ce0c */
void gt_string_vector_assign(void *vec, void *first, void *last); /* 0x42d1e0 */
void gt_str_list_step(void *node);                                /* 0x35b100 */
void gt_vector_insert_holder(void *vec, void *pos, void *value);   /* 0x38603c */
void gt_vector_fill_insert_param(void *vec, void *pos, u32 n, const void *value); /* 0x42856c */
void gt_vector_erase(void *vec, void *first, void *last);           /* 0x4281fc */
void *gt_vector_copy_range(void *first, void *last, void *dst, void *tmp); /* 0x426ed8 */
void gt_string_vector_ctor_range(void *vec, u32 n, void *value, void *tmp); /* 0x42ce0c */
void gt_hvalue_base_ctor(void *obj);                                /* 0x272acc */
void *gt_thread_shared_258b28(void);                                /* 0x258b28 */
GtAdhocValueStack *gt_vstack_new_26e818(u32 a, u32 b, u32 c, u32 d); /* 0x26e818 */
extern const GtAdhocValueVtbl gt_thread_vtable_004c7980;
extern u8 gt_global_debug_flag_004fb20c;
void gt_hany_ctor(void *obj);                                       /* 0x257828 */
void gt_hcode_base_ctor2(void *obj, void *);                                /* 0x2742d8 */
extern const GtAdhocValueVtbl gt_hcode_vtable_004b2c98;
extern const GtAdhocValueVtbl gt_hinst_vtable_004d1798;
extern GT_PTR32(GtAdhocSymbol) gt_holder_null_symbol_004f2fdc;
extern GT_PTR32(GtAdhocSymbol) gt_global_symbol_004f3008;
extern GT_PTR32(GtAdhocSymbol) gt_global_symbol_004f2fe8;
void gt_array_new(void *out_slot);                                 /* 0x27d3f4 */
void gt_map_new(void *out_slot);                                   /* 0x27d3f4 */

/* Interned symbols. */
GtAdhocSymbol *gt_symbol_intern(GT_PTR32(const GtAdhocString) *name_slot);  /* 0x2a8af8 */
void gt_symbol_from_string(GT_PTR32(GtAdhocSymbol) *out, void *name_slot);  /* 0x265654 */
void gt_symbol_retain_copy(void *dst, void *src); /* 0x26572c */
void gt_symbol_assign(void *dst, void *src);   /* 0x26623c */
void gt_symbol_release_slot(void *slot);                 /* 0x265d68 */
void gt_symbol_default(GT_PTR32(GtAdhocSymbol) *out);                       /* 0x2656e4 */
void gt_symbol_addref(GtAdhocSymbol *sym);                         /* 0x265638 */
void gt_symbol_release(GtAdhocSymbol *sym);                        /* 0x265d3c */

/* Value objects and module/class helpers called by opcode handlers. */
void gt_value_nil(void *out_slot);                                 /* 0x272aa0 */
void gt_value_new_bool(void *out_slot, u32 value);                 /* 0x293a6c: the EBOOT masks the byte itself */
u32 gt_value_new_int(void *out_slot, u32 value);                  /* 0x281b1c */
void gt_value_symbol_from_string(void *out_slot, void *str_slot);  /* 0x2692d4 */
void gt_value_new_symbol_obj(void *out_slot, const void *str_slot);/* 0x292b88? helper via alloc */

/* Common allocation/assert helpers used across the VM. */
GtAdhocObject *gt_new_object(u32 size);                            /* alloc wrapper */
u32 gt_memzero(void *dst, u32 value, u32 n);                       /* 0x332018 */
u32 gt_memcpy(void *dst, const void *src, u32 n);                  /* 0x33... */

/* ------------------------------------------------------------------------------ */
/* Thread group, class registration and native method descriptors                 */
/* ------------------------------------------------------------------------------ */

typedef void (*GtAdhocNativeFn)(void);

/* Intrusive list node used by the thread group (+0x00 next, +0x04 prev, +0x08 holder). */
typedef struct GtAdhocThreadNode GtAdhocThreadNode;
struct GtAdhocThreadNode {
    GT_PTR32(GtAdhocThreadNode) next;  /* +0x00 */
    GT_PTR32(GtAdhocThreadNode) prev;  /* +0x04 */
    GT_PTR32(GtAdhocObject) thread;    /* +0x08 holder slot */
};
#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocThreadNode) == 0x0C, "GtAdhocThreadNode size");
#endif

/* HThreadGroup: current thread at +0x14 and list sentinel at +0x18. */
typedef struct GtAdhocThreadGroup {
    u32 field_00[5];               /* +0x00..+0x13 */
    GT_PTR32(GtAdhocObject) current_thread; /* +0x14 holder slot value */
    GtAdhocThreadNode sentinel;    /* +0x18 */
} GtAdhocThreadGroup;
#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(offsetof(GtAdhocThreadGroup, current_thread) == 0x14, "group current");
_Static_assert(offsetof(GtAdhocThreadGroup, sentinel) == 0x18, "group sentinel");
#endif

/* HClass / interface registration object: vtbl, name symbol at +0x18, singleton at +0x38. */
typedef struct GtAdhocClassInfo {
    GT_PTR32(const GtAdhocValueVtbl) vtbl; /* +0x00 */
    u32 field_04;                 /* +0x04 */
    u32 field_08;                 /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 field_10;                 /* +0x10 */
    u32 field_14;                 /* +0x14 */
    GT_PTR32(GtAdhocSymbol) name;          /* +0x18 symbol slot */
    u32 field_1c[7];              /* +0x1C..+0x34 */
    GT_PTR32(GtAdhocObject) instance;      /* +0x38 weak singleton slot */
} GtAdhocClassInfo;
#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(offsetof(GtAdhocClassInfo, name) == 0x18, "class name");
_Static_assert(offsetof(GtAdhocClassInfo, instance) == 0x38, "class instance");
#endif

/* Native static function wrapper (0x18 bytes; fn at +0x14). */
typedef struct GtAdhocNativeStatic {
    GT_PTR32(const GtAdhocValueVtbl) vtbl; /* +0x00 */
    u32 field_04;                 /* +0x04 */
    u32 field_08;                 /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 field_10;                 /* +0x10 */
    GT_FNPTR32(GtAdhocNativeFn) fn;           /* +0x14 */
} GtAdhocNativeStatic;

/* Native method wrapper (0x18 bytes; handler at +0x14). */
typedef struct GtAdhocNativeMethod {
    GT_PTR32(const GtAdhocValueVtbl) vtbl; /* +0x00 */
    u32 field_04;                 /* +0x04 */
    u32 field_08;                 /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 field_10;                 /* +0x10 */
    GT_FNPTR32(GtAdhocNativeFn) fn;           /* +0x14 */
} GtAdhocNativeMethod;

/* Native attribute wrapper (0x1C bytes; getter/setter at +0x14/+0x18). */
typedef struct GtAdhocNativeAttribute {
    GT_PTR32(const GtAdhocValueVtbl) vtbl; /* +0x00 */
    u32 field_04;                 /* +0x04 */
    u32 field_08;                 /* +0x08 */
    u32 field_0c;                 /* +0x0C */
    u32 field_10;                 /* +0x10 */
    GT_FNPTR32(GtAdhocNativeFn) get;          /* +0x14 */
    GT_FNPTR32(GtAdhocNativeFn) set;          /* +0x18 */
} GtAdhocNativeAttribute;

/* Two-word descriptor tables in EBOOT .rodata ({function pointer, kind}). */
typedef struct GtAdhocMethodDesc {
    GT_PTR32(const void) fn; /* +0x00 */
    u32 kind;       /* +0x04 */
} GtAdhocMethodDesc;
#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocMethodDesc) == 0x08, "GtAdhocMethodDesc size");
#endif

/* COW string release shared by the registration paths. */
static __inline__ void gt_string_drop_cow(GtAdhocString *text, void *alloc_tmp)
{
    if (text != 0 && GT_STRING_REP(text) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)text - 4, -1) < 1)
        gt_string_rep_destroy(GT_STRING_REP(text), alloc_tmp);
}

/* VM core helpers exact call targets. */
void gt_thread_assert_00257b7c(const char *message, ...);
void gt_holder_copy_thunk_0025dbd0(void *dst_slot, void *src_slot);
extern const GtAdhocFrameEntryVtbl gt_frame_vtbl_004cf6c0;
extern const GtAdhocFrameEntryVtbl gt_scope_vtbl_004cf6a0;
extern const GtAdhocFrameEntryVtbl gt_try_vtbl_004cf660;
extern const char s_HThread_004ac1e8[];
extern const char s__s__d__004ac360[];
extern GT_PTR32(GtAdhocSymbol) gt_global_symbol_004f2f9c;
extern GT_PTR32(GtAdhocSymbol) gt_global_symbol_004f2fc0;
extern GT_PTR32(GtAdhocSymbol) gt_global_symbol_004f2fc4;
void gt_vstack_node_free_00257c54(void *ptr, u32 size, u32 align);
void gt_thread_pop_0025d58c(GtAdhocThread *f);
void gt_thread_run_0025ff1c(GtAdhocThread *f, u32 limit);
void gt_vstack_set_result_0025de3c(GtAdhocThread *f, void *value_slot);
void gt_thread_list_unlink_00358094(GtAdhocThreadNode *node);
void gt_thread_list_append_00358078(GtAdhocThreadNode *node, GtAdhocThreadNode *sentinel);
void gt_holder_copy_00259dbd0(void *dst_slot, void *src_slot);
void gt_vm_set_state_0025d5d4(GtAdhocThread *f, u32 state);
void gt_vm_push_control_0025ec54(GtAdhocThread *f, GtAdhocObject *scope);
void gt_vm_push_try_0025ed08(GtAdhocThread *f, u32 target);
void gt_vm_role_0025fce8(void);
void gt_vm_role_0025fd90(void);
void gt_vm_role_0025fde4(void);
void gt_vm_role_0025fef4(void);
typedef void (*GtVmRole)(void);
extern GT_FNPTR32(GtVmRole) gt_vm_role_table_004fb278[4];
extern u8 gt_debug_flag_004fb20c;

void gt_frame_error_info_0028f500(GT_PTR32(GtAdhocString) *out_slot, GtAdhocErrorInfo *info);
void gt_trace_append_002727ec(char *message, const char *format, ...);
void gt_thread_weak_alloc_00272a94(void);
GtAdhocObject *gt_thread_global_00272a94(void);

/* Class registration / method-table helpers exact call targets. */
void gt_class_set_name_00277cc8(GtAdhocClassInfo *cls, GT_PTR32(GtAdhocSymbol) *symbol_slot);
void gt_class_register_fn_0038450c(GtAdhocClassInfo *cls, const void *tag, GtAdhocNativeFn fn);
void gt_class_register_property_00386004(GtAdhocClassInfo *cls, const void *tag, GtAdhocNativeFn fn);
void gt_class_register_getter_0038951c(GtAdhocClassInfo *cls, const char *name,
                                       GtAdhocNativeFn fn, u32 arg);
void gt_class_register_callback_003eabb4(GtAdhocClassInfo *cls, const char *name,
                                          u32 arg, GtAdhocNativeFn fn);
void gt_method_00423114(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_00423920(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_004225fc(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_00423c58(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_00423abc(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_00423784(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_004235e8(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_0042344c(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_004232b0(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_00422f78(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
void gt_method_00422ddc(GtAdhocClassInfo *cls, const char *name, const GtAdhocMethodDesc *desc);
u32 gt_method_004221d8(GtAdhocClassInfo *cls, const void *tag, GtAdhocNativeFn fn);

/* Inline wrappers materialise the descriptor copy in the caller's frame, matching the
 * original's stack-local descriptor. */
static __inline__ void gt_desc_00423114(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_00423114(cls, name, &desc);
}

static __inline__ void gt_desc_00423920(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_00423920(cls, name, &desc);
}

static __inline__ void gt_desc_004225fc(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_004225fc(cls, name, &desc);
}

static __inline__ void gt_desc_00423c58(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_00423c58(cls, name, &desc);
}

static __inline__ void gt_desc_00423abc(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_00423abc(cls, name, &desc);
}

static __inline__ void gt_desc_00423784(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_00423784(cls, name, &desc);
}

static __inline__ void gt_desc_004235e8(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_004235e8(cls, name, &desc);
}

static __inline__ void gt_desc_0042344c(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_0042344c(cls, name, &desc);
}

static __inline__ void gt_desc_004232b0(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_004232b0(cls, name, &desc);
}

static __inline__ void gt_desc_00422f78(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_00422f78(cls, name, &desc);
}

static __inline__ void gt_desc_00422ddc(GtAdhocClassInfo *cls, const char *name,
                                        const GtAdhocMethodDesc *src)
{
    GtAdhocMethodDesc desc = *src;
    gt_method_00422ddc(cls, name, &desc);
}

/* Native registration helpers call the shared symbol/constructor routines. */
void gt_symbol_from_cstr_00265b3c(GT_PTR32(GtAdhocSymbol) *slot, const char *text);
void gt_symbol_from_string_00265654(GT_PTR32(GtAdhocSymbol) *out, GT_PTR32(GtAdhocSymbol) *name_slot);
void gt_ctor_00282bdc(void *obj, GT_PTR32(GtAdhocSymbol) *symbol_slot);
void gt_ctor_0027c214(void *obj, GT_PTR32(GtAdhocSymbol) *symbol_slot);
void gt_ctor_00294220(void *obj, GT_PTR32(GtAdhocSymbol) *symbol_slot);
void gt_holder_copy_00259414(void *dst_slot, void *src_slot);
void gt_module_define_static_002785c8(void *module, void *holder_slot);

extern const GtAdhocValueVtbl gt_native_static_vtbl_004d0658;
extern const GtAdhocValueVtbl gt_native_method_vtbl_004d05c8;
extern const GtAdhocValueVtbl gt_native_attribute_vtbl_004b4ce8;
extern const GtAdhocMethodDesc gt_desc_00483d04;
extern const GtAdhocMethodDesc gt_desc_00483d08;
extern const GtAdhocMethodDesc gt_desc_00483d10;
extern const GtAdhocMethodDesc gt_desc_00483d14;
extern const GtAdhocMethodDesc gt_desc_00484200;
extern const GtAdhocMethodDesc gt_desc_00483e04;

/* Descriptor tables referenced by the object interface initializer (0x276614). */
extern const GtAdhocMethodDesc gt_desc_0048b0b4;
extern const GtAdhocMethodDesc gt_desc_0048b0bc;
extern const GtAdhocMethodDesc gt_desc_0048b0c4;
extern const GtAdhocMethodDesc gt_desc_0048b0cc;
extern const GtAdhocMethodDesc gt_desc_0048b0d4;
extern const GtAdhocMethodDesc gt_desc_0048b0dc;
extern const GtAdhocMethodDesc gt_desc_0048b0e4;
extern const GtAdhocMethodDesc gt_desc_0048b0ec;
extern const GtAdhocMethodDesc gt_desc_0048b0f4;
extern const GtAdhocMethodDesc gt_desc_0048b0fc;
extern const GtAdhocMethodDesc gt_desc_0048b104;
extern const GtAdhocMethodDesc gt_desc_0048b10c;
extern const GtAdhocMethodDesc gt_desc_0048b114;
extern const GtAdhocMethodDesc gt_desc_0048b11c;
extern const GtAdhocMethodDesc gt_desc_0048b124;
extern const GtAdhocMethodDesc gt_desc_0048b12c;
extern const GtAdhocMethodDesc gt_desc_0048b134;
extern const GtAdhocMethodDesc gt_desc_0048b13c;
extern const GtAdhocMethodDesc gt_desc_0048b144;
extern const GtAdhocMethodDesc gt_desc_0048b14c;
extern const GtAdhocMethodDesc gt_desc_0048b154;
extern const GtAdhocMethodDesc gt_desc_0048b15c;

extern GT_PTR32(GtAdhocSymbol) gt_symbol_004f2fd4;
extern const u8 gt_data_004f2f14[];
extern const u8 gt_data_004f2f24[];
extern const u8 gt_data_004f2f34[];

/* EBOOT strings for the class registrations. */
extern const char s_ThreadGroup_004ac1f0[];
extern const char s_getCurrent_004ac1fc[];
extern const char s_append_004ac208[];
extern const char s_run_004ac210[];
extern const char s_Thread_004ac33c[];
extern const char s_is_alive_004ac344[];
extern const char s_resume_004ac350[];
extern const char s_wrap_004ac358[];
extern const char s_rc_size_004acf40[];
extern const char s_rc_class_004acf48[];
extern const char s_rc_count_004acf54[];
extern const char s_weak_count_004acf60[];
extern const char s_class_id_004acf6c[];
extern const char s_isInstanceOf_004acf78[];
extern const char s_getDeepCopy_004acf88[];
extern const char s_dump_004acf94[];
extern const char s_getObjectAttribute_004acf9c[];
extern const char s_setObjectAttribute_004acf9c[]; /* unused alias guard */
extern const char s_setObjectAttribute_004acfb0[];
extern const char s_hasPrimitiveInterface_004acfc4[];
extern const char s_toBool_004acfdc[];
extern const char s_toByte_004acfe4[];
extern const char s_toShort_004acfec[];
extern const char s_toInt_004acff4[];
extern const char s_toLong_004acffc[];
extern const char s_toUByte_004ad004[];
extern const char s_toUShort_004ad00c[];
extern const char s_toUInt_004ad018[];
extern const char s_toULong_004ad020[];
extern const char s_toFloat_004ad028[];
extern const char s_toDouble_004ad030[];
extern const char s_toString_004ad03c[];
extern const char s_toSymbol_004ad048[];
extern const char s_hasArrayInterface_004ad054[];
extern const char s_getArrayCount_004ad068[];
extern const char s_setArrayCount_004ad078[];
extern const char s_getArrayElement_004ad088[];
extern const char s_setArrayElement_004ad098[];
extern const char s_hasMapInterface_004ad0a8[];
extern const char s_getMapCount_004ad0b8[];
extern const char s_hasMapElement_004ad0c4[];
extern const char s_getMapElement_004ad0d4[];
extern const char s_setMapElement_004ad0e4[];
extern const char s_getMapIterator_004ad0f4[];
extern const char s_hasGeneratorInterface_004ad104[];
extern const char s_generator_004ad11c[];
extern const char s_hasIteratorInterface_004ad128[];
extern const char s_iterator_004ad140[];
extern const char s_hasVariableInterface_004ad14c[];
extern const char s_hasFunctionInterface_004ad164[];
extern const char s_call_004ad17c[];
extern const char s_hasByteDataInterface_004ad184[];
extern const char s_getByteDataCount_004ad19c[];
extern const char s_getByteData_004ad1b0[];
extern const char s_setByteData_004ad1bc[];
extern const char s_hasObjectSelectorInterface_004ad1c8[];
extern const char s_self_004ad1e4[];
extern const char s_getArchiveTree_004ad1ec[];
extern const char s_setArchiveTree_004ad1fc[];
extern const char s_serialize_004ad20c[];
extern const char s_deserialize_004ad218[];
extern const char s_defined_004ad224[];

/* Callback entry points referenced by the class registrations above. */
void gt_fn_0025cf70(void);
void gt_fn_0025cfb0(void);
void gt_fn_0025d4a8(void);
void gt_fn_0025d1c0(void);
void gt_fn_0025eb08(void);
void gt_fn_00260340(void);
void gt_fn_00260198(void);
void gt_fn_002602c8(void);
void gt_fn_0025de58(void);
void gt_fn_00274964(void);
void gt_fn_002749d8(void);
void gt_fn_00274a4c(void);
void gt_fn_00274b20(void);
void gt_fn_00274b84(void);
void gt_fn_00274be8(void);
void gt_fn_00274c6c(void);
void gt_fn_00274d20(void);
void gt_fn_00272b48(void);
void gt_fn_0027358c(void);
void gt_fn_0027388c(void);
void gt_fn_00274d84(void);
void gt_fn_00274df8(void);
void gt_fn_00274e6c(void);
void gt_fn_00274ee0(void);
void gt_fn_00274f54(void);
void gt_fn_00274fcc(void);
void gt_fn_00275040(void);
void gt_fn_002750b4(void);
void gt_fn_00275128(void);
void gt_fn_002751a0(void);
void gt_fn_00275214(void);
void gt_fn_0027528c(void);
void gt_fn_00275354(void);
void gt_fn_00275420(void);
void gt_fn_002754ac(void);
void gt_fn_0027551c(void);
void gt_fn_0027572c(void);
void gt_fn_002757a0(void);
void gt_fn_00273940(void);
void gt_fn_00273be4(void);
void gt_fn_002737cc(void);
void gt_fn_00275980(void);
void gt_fn_00275a0c(void);
void gt_fn_00275a5c(void);
void gt_fn_00275aac(void);

/* Game/UI native engine helpers and as-class wrappers used by the adapted natives. */
void adhoc_as_class_000078f8(void *out_slot, void *source_slot);
void adhoc_as_class_000338f0(void *out_slot, void *source_slot);
void adhoc_as_class_000507c4(void *out_slot, void *source_slot);
void adhoc_as_class_0016fef8(void *out_slot, void *source_slot);
void adhoc_as_class_002314ec(void *out_slot, void *source_slot);
void adhoc_as_class_002369d0(void *out_slot, void *source_slot);

GtAdhocObject *gt_car_parameter_core_00050678(GtAdhocObject *param);
void gt_car_parameter_end_parts_change_000a1cd0(GtAdhocObject *core);
void gt_car_parameter_begin_info_000a21a4(GtAdhocObject *core);
void gt_car_parameter_end_info_000a1a0c(GtAdhocObject *core);
void gt_car_parameter_update_scratch_000a2fb4(GtAdhocObject *core);
void gt_car_settings_begin_000a257c(GtAdhocObject *core);
void gt_car_settings_end_000a1cd8(GtAdhocObject *core);
u64 gt_car_parameter_car_code_000a1ee0(GtAdhocObject *core);
u32 gt_car_parameter_set_front_tire_000a2494(GtAdhocObject *core, u32 category);
u32 gt_car_parameter_set_rear_tire_000a2508(GtAdhocObject *core, u32 category);
u32 gt_car_parameter_has_target_000a1928(GtAdhocObject *core);
u32 gt_car_parameter_is_remote_000a1984(GtAdhocObject *core);
u32 gt_car_parameter_power_scratch_000a3608(GtAdhocObject *core);
GtAdhocObject *gt_car_parameter_transmission_000a2608(GtAdhocObject *core);
u32 gt_transmission_is_at_only_0012e5e0(GtAdhocObject *info, void *arg);
float gt_car_parameter_pp_000a1ae4(GtAdhocObject *core);
void gt_watcher_append_0016fdd0(GtAdhocObject *watcher);
void gt_scene_set_clear_color_00007bf4(GtAdhocObject *scene, u32 flag);
GtAdhocObject *gt_controller_core_00033498(GtAdhocObject *controller, u32 zero);
void gt_wrap_controller_config_00034380(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocObject *owner, u32 index);
u32 gt_parental_level_002b9a84(void);
void gt_sound_stop_music_00231088(GtAdhocObject *sound);
void gt_sound_fade_out_music_00231040(GtAdhocObject *sound, float seconds);
void gt_sound_play_00230da8(GtAdhocObject *sound, const char *name);
void gt_sound_play_with_00230d98(GtAdhocObject *sound, const char *name, float value);
u32 gt_music_is_playing_00236788(GtAdhocObject *music);
void gt_music_fade_in_002363e4(GtAdhocObject *music, const char *name, float seconds);
u32 gt_system_is_exit_game_00316844(void);
extern u8 gt_temporal_antialias_flag_004f2568;
u32 gt_enter_button_query_00415bec(const void *parameter);
const char *gt_game_region_code_002b9c28(void);
void gt_argument_as_record_00253854(GT_PTR32(GtAdhocObject) *holder, GT_PTR32(GtAdhocObject) *argv);
void gt_initialize_game_record_00001d9c(void *record);
void gt_holder_copy_record_0024f224(GT_PTR32(GtAdhocObject) *dst_slot, GT_PTR32(GtAdhocObject) *src_slot);

extern GT_PTR32(GtAdhocObject) gt_game_record_structure_004de8e4;
extern const char s_MCarParameter_004993bc[];
extern const char s_MCarParameter_0049a188[];
extern const char s_MCarParameter_0049a1a8[];
extern const char s_MWatcher_0049ebf0[];
extern const char s_MSceneFace_0049448c[];
extern const char s_HObject_00494418[];
extern const char s_MController_0049e4c8[];
extern const char s_cross_004a7b64[];
extern const char s_circle_004a7b5c[];
extern const char s_STRecord_00493dd8[];
extern const char s_STData_00493dbc[];
extern const char s_HObject_0049a14c[];
extern const char s_HObject_00497a2c[];
extern const char s_HObject_004a79d8[];
extern const char s_MController_00497ab4[];
extern const char s_HObject_004a9260[];
extern const char s_MSound_004a8f04[];
extern const char s_MMusic_004a9544[];
extern const char s_HObject_004a8eb8[];
extern const u8 gt_enter_button_parameter_004f2540[];
void gt_new_string_object_002692d4(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocString) *string_slot);

/* Call the virtual method at vtable word 66 (+0x108), e.g. MWatcher::remove. */
static __inline__ void gt_object_call_slot_108(GtAdhocObject *object)
{
    (void)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_set_name, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->set_name)(object);
}

/* Engine object layouts read directly by the adapted natives. */
typedef struct GtAdhocSceneFace {
    u8 unk_00[0xE8];
    GT_PTR32(GtAdhocObject) scene; /* +0xE8 */
} GtAdhocSceneFace;

typedef struct GtAdhocGameRecord {
    u8 unk_00[0x18];
    GT_PTR32(void) stdata; /* +0x18 */
    GT_PTR32(void) data;   /* +0x1C */
} GtAdhocGameRecord;

typedef struct GtAdhocGameRecordData {
    u8 unk_00[0x0C];
    GT_PTR32(void) payload; /* +0x0C */
} GtAdhocGameRecordData;

/* ------------------------------------------------------------------------------ */
/* Subsystem functions (readable name -> image symbol)                            */
/* ------------------------------------------------------------------------------ */

/* Byte streams */
void *adhoc_stream_write(GtAdhocReader *self, const void *data, u32 len); /* 0x2a1d2c */
void *adhoc_stream_write_u8(GtAdhocReader *self, u8 value);         /* 0x2a1d90 */
void *adhoc_stream_write_u16(GtAdhocReader *self, u16 value);       /* 0x2a1db4 */
void *adhoc_stream_write_u32(GtAdhocReader *self, u32 value);       /* 0x2a1de4 */
void *adhoc_stream_write_u64(GtAdhocReader *self, u64 value);  /* 0x2a1e24 */
void adhoc_stream_write_varint(GtAdhocReader *self, u32 value);    /* 0x2a1e90 */
GtAdhocReader *adhoc_stream_write_u8_r(GtAdhocReader *self, u8 v); /* 0x2a1f7c */
GtAdhocReader *adhoc_stream_write_u8_r2(GtAdhocReader *self, u8 v); /* 0x2a1fa8 */
GtAdhocReader *adhoc_stream_write_u8_r3(GtAdhocReader *self, u8 v); /* 0x2a1fd4 */
GtAdhocReader *adhoc_stream_write_u8_r4(GtAdhocReader *self, u8 v); /* 0x2a2000 */
GtAdhocReader *adhoc_stream_write_u16_r(GtAdhocReader *self, u16 v); /* 0x2a202c */
GtAdhocReader *adhoc_stream_write_u16_r2(GtAdhocReader *self, u16 v); /* 0x2a2058 */
GtAdhocReader *adhoc_stream_write_u32_r(GtAdhocReader *self, u32 v); /* 0x2a2084 */
GtAdhocReader *adhoc_stream_write_u32_r2(GtAdhocReader *self, u32 v); /* 0x2a20ac */
GtAdhocReader *adhoc_stream_write_u64_r(GtAdhocReader *self, u64 value); /* 0x2a20d4 */
GtAdhocReader *adhoc_stream_write_u64_r2(GtAdhocReader *self, u64 value); /* 0x2a20fc */
GtAdhocReader *adhoc_stream_write_u64_r3(GtAdhocReader *self, u64 value); /* 0x2a2150 */
void adhoc_stream_write_string(GtAdhocReader *self, void *str_slot); /* 0x2a2178 */
u32 adhoc_stream_read(GtAdhocReader *self, void *data, u32 len);  /* 0x2a21d8 */
u64 adhoc_read_u64(GtAdhocReader *reader);                         /* 0x2a223c */
GtAdhocReader *adhoc_read_double_bits(GtAdhocReader *reader, u64 *out); /* 0x2a2298 */
GtAdhocReader *adhoc_read_u64_r(GtAdhocReader *reader, u64 *out);  /* 0x2a22d4 */
GtAdhocReader *adhoc_read_u64_r2(GtAdhocReader *reader, u64 *out); /* 0x2a2310 */
u32 adhoc_read_u32_raw(GtAdhocReader *reader);                     /* 0x2a234c */
GtAdhocReader *adhoc_read_u32_f(GtAdhocReader *reader, u32 *out);  /* 0x2a2394 */
GtAdhocReader *adhoc_read_u32_s(GtAdhocReader *reader, u32 *out);  /* 0x2a23cc */
GtAdhocReader *adhoc_read_u32(GtAdhocReader *reader, u32 *out);    /* 0x2a2404 */
u32 adhoc_read_u16_raw(GtAdhocReader *reader);                     /* 0x2a243c */
GtAdhocReader *adhoc_read_u16(GtAdhocReader *reader, u16 *out);    /* 0x2a246c */
GtAdhocReader *adhoc_read_u16_r(GtAdhocReader *reader, u16 *out);  /* 0x2a24a4 */
u32 adhoc_read_u8_raw(GtAdhocReader *reader);                       /* 0x2a24dc */
GtAdhocReader *adhoc_read_u8(GtAdhocReader *reader, u8 *out);      /* 0x2a2500 */
GtAdhocReader *adhoc_read_u8_r(GtAdhocReader *reader, u8 *out);    /* 0x2a2538 */
GtAdhocReader *adhoc_read_u8_r2(GtAdhocReader *reader, u8 *out);   /* 0x2a2570 */
GtAdhocReader *adhoc_read_bool(GtAdhocReader *reader, u8 *out);    /* 0x2a25a8 */
u32 adhoc_read_varint(GtAdhocReader *reader);                      /* 0x2a25e4 */
void *adhoc_read_string(void *out_slot, GtAdhocReader *reader);     /* 0x2a2908 */
GtAdhocReader *adhoc_read_symbol(GtAdhocReader *reader, void *out_slot); /* 0x2a29a0 */
void adhoc_read_symbol_list(GtAdhocSymbolVec *out_vec, GtAdhocReader *reader); /* 0x271f54 */
void adhoc_read_symbol_table(GtAdhocReader *reader);               /* 0x2a2b80 */
void adhoc_reader_ctor(GtAdhocReader *self, void *stream_slot);     /* 0x2a2740 */
void adhoc_reader_ctor2(GtAdhocReader *self, void *stream_slot);    /* 0x2a2824 */
void adhoc_reader_symbol_table_emit(GtAdhocReader *reader);        /* 0x2a2a4c */
GtAdhocReader *adhoc_reader_symbol_ref(GtAdhocReader *reader, void *out_slot); /* 0x2a2664 */

/* Container loaders */
void *adhoc_load_file(void *out_code_slot, void *unused, void *path_slot); /* 0x2987b8 */
u32 adhoc_load_string(void *unused, void *out_code_slot, void *string_arg); /* 0x298998 */

/* Stream/string helpers used by the loaders. */
void gt_filestream_new(void *out_slot, void *buffer);              /* 0x2854c8 */
u32 gt_filestream_open(GtAdhocStream *stream, void *path_slot, u32 mode); /* 0x28517c */
void gt_stringstream_new(void *out_slot, void *source);            /* 0x2675e0 */
s32 gt_memcmp(const void *a, const void *b, u32 n);                /* 0x3786bc */
u32 gt_parse_uint(const char *text, u32 base, u32 radix);          /* 0x379f7c */
void gt_vector_destroy_str(void *first, void *last);               /* 0x42bbf8 */
void gt_tree_fini(void *ctx, void *node);                          /* 0x409d50 */
void gt_fail_nonvoid(const char *message);                         /* 0x257b7c */

/* Code/instruction loading */
void adhoc_hcode_ctor(GtAdhocCode *self, u32 version);             /* 0x28cfe4 */
void adhoc_hcode_clear(GtAdhocCode *self);                         /* 0x28c888 */
void adhoc_hcode_copy(GtAdhocCode *self, GtAdhocCode *src);        /* 0x28cd6c */
void adhoc_hcode_set_scope(GtAdhocCode *self, GtAdhocObject *scope); /* 0x28cbf4 */
u32 adhoc_inst_push(GtAdhocCode *self, GtAdhocInstr *instr);       /* 0x28c7cc */
void adhoc_hinst_init(GtAdhocInst *self);                          /* 0x2b10fc */
GtAdhocInstr *adhoc_instr_new(u32 opcode);                         /* 0x2a9b10 */
void adhoc_codeframe_parse(GtAdhocCode *code, GtAdhocReader *reader); /* 0x28d09c */
void adhoc_read_symbol_operand(GtAdhocInstr *instr, GtAdhocReader *reader); /* 0x25e17c */
void adhoc_read_function_define(GtAdhocInstr *instr, GtAdhocReader *reader); /* 0x25f5e0 */
void adhoc_read_method_define(GtAdhocInstr *instr, GtAdhocReader *reader); /* 0x25f714 */
void adhoc_read_function_const(GtAdhocInstr *instr, GtAdhocReader *reader); /* 0x25f848 */
void adhoc_read_method_const(GtAdhocInstr *instr, GtAdhocReader *reader); /* 0x25dedc */

/* VM runtime */
void adhoc_frame_set_scope(GtAdhocThread *f, GtAdhocObject *scope); /* 0x25d624 getter */
GtAdhocObject *adhoc_frame_get_scope(GtAdhocThread *f);            /* 0x25d624 */
void adhoc_jump(GtAdhocThread *f, u32 target_index);               /* 0x25ddd4 */
s32 adhoc_jump_index(GtAdhocThread *f);                            /* 0x25dd78 */
void adhoc_stack_push(GtAdhocThread *f, void *value_slot);         /* 0x25d584 */
void *adhoc_stack_pop(GtAdhocThread *f);                           /* 0x25d58c */
void *adhoc_stack_top(GtAdhocThread *f);                           /* 0x25d594 */
void *adhoc_stack_peek(GtAdhocThread *f, u32 n);                   /* 0x25d59c */
void adhoc_stack_clear_above_locals(GtAdhocThread *f, u32 n);      /* 0x25d5b4 */
void adhoc_stack_clear_locals(GtAdhocThread *f, u32 n);            /* 0x25d5bc */
void *adhoc_frame_result_slot(GtAdhocThread *f);                   /* 0x25d5c4 */
void adhoc_frame_set_state(GtAdhocThread *f, u32 state);           /* 0x25d5d4 */
void adhoc_frame_set_result(GtAdhocThread *f, void *value_slot);   /* 0x25de3c */
void adhoc_thread_ctor(GtAdhocThread *self);                       /* 0x25e9fc */
void adhoc_thread_new(void *out_slot);                             /* 0x25eab8 */
u32 adhoc_thread_is_alive(void *out_slot, void *src_slot);         /* 0x25de58 */
void adhoc_thread_current(void *out_slot, void *src_slot);         /* 0x25dc18 */
u32 gt_thread_resolve_current_25db0c(void *out_slot, void *src_slot); /* 0x25db0c */
void *gt_thread_group_current_25d5dc(void); /* 0x25d5dc */
u32 gt_object_matches_group_272f20(void *obj, void *group); /* 0x272f20 */
GT_PTR32(GtAdhocObject) *adhoc_thread_group_runner(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocThreadGroup *group); /* 0x25d018 */
u32 adhoc_thread_run(GtAdhocThread *f, u32 limit);                 /* 0x25ff1c */
u32 adhoc_vm_step(GtAdhocThread *f, u32 limit);                    /* 0x25fc5c */
s32 adhoc_call_code(GtAdhocThread *f, GT_PTR32(GtAdhocCode) *code, GT_PTR32(GtAdhocObject) *result,
                    s32 argc, GT_PTR32(GtAdhocObject) *argv); /* 0x25edc8 */
s32 adhoc_try_push(GtAdhocThread *f, u32 target);                  /* 0x25ed08 */
u32 adhoc_method_register_thread(GtAdhocClassInfo *cls);          /* 0x25e010 */
u32 adhoc_thread_group_get_current(GtAdhocClassInfo *cls);        /* 0x25d310 */
void adhoc_frame_notify_error(GtAdhocThread *f, char *message);    /* 0x25e908 */
void adhoc_frame_format_line(void *out_slot, u32 line);            /* 0x25f97c etc */

/* Object/class layer */
u32 adhoc_object_register_interface(GtAdhocClassInfo *cls);       /* 0x276614 */
void adhoc_module_constructor(void *instr, void *frame);           /* 0x41f038 */
void adhoc_object_exception_register(void *a, void *b);             /* 0x28590c */
void adhoc_exception_format(void *a, void *b, u32 argc, void *argv); /* 0x286034 */

/* Native registration helpers */
void adhoc_native_const(void *module, const char *name, u32 value);/* 0x382e98 */
void adhoc_native_const_holder(void *out_slot, void *src_slot);    /* 0x382e58 */
u32 adhoc_native_static(void *module, const char *name, GtAdhocNativeFn fn); /* 0x382fb0 */
u32 adhoc_native_register_method(GtAdhocClassInfo *cls, const char *name,
                                  const GtAdhocMethodDesc *desc,
                                  GtAdhocNativeFn fn); /* 0x38305c */
u32 native_register_method_direct(GtAdhocClassInfo *cls, const char *name,
                                         GtAdhocNativeFn fn); /* 0x383108 */
u32 adhoc_native_attribute(GtAdhocClassInfo *cls, const char *name,
                            GtAdhocNativeFn get, GtAdhocNativeFn set); /* 0x3838e8 */
u32 adhoc_native_attribute_desc(GtAdhocClassInfo *cls, const char *name,
                                 const GtAdhocMethodDesc *desc,
                                 GtAdhocNativeFn get, GtAdhocNativeFn set); /* 0x38382c */
void adhoc_native_register_attr_direct(GtAdhocClassInfo *cls, const char *name,
                                       GtAdhocNativeFn get, GtAdhocNativeFn set); /* 0x3838e8 */
/* Call names for the two natives above: a standalone function build resolves callees by address. */
u32 adhoc_native_register_method_0038305c(GtAdhocClassInfo *cls, const char *name,
                                           const GtAdhocMethodDesc *desc, GtAdhocNativeFn fn);
u32 adhoc_native_attribute_desc_0038382c(GtAdhocClassInfo *cls, const char *name,
                                          const GtAdhocMethodDesc *desc,
                                          GtAdhocNativeFn get, GtAdhocNativeFn set);

/* Adapted game-side natives. */
u32 adhoc_car_settings_begin_setting(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_car_settings_end_setting(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_create_game_record_structure(GT_PTR32(GtAdhocObject) *result);
void adhoc_initialize_game_record(GT_PTR32(GtAdhocObject) *result, u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_mcar_parameter_begin_info(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mcar_parameter_end_info(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mcar_parameter_end_parts_change(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mcar_parameter_get_car_code(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mcar_parameter_get_power_scratch(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mcar_parameter_get_pp1000(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mcar_parameter_is_at_only(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mcar_parameter_is_target_local(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mcar_parameter_set_front_tire_category(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                                  u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mcar_parameter_set_rear_tire_category(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                                 u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mcar_parameter_update_scratch(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mcontroller_get_config(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_mmusic_is_playing(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mproduct_information_get_game_region_code(GT_PTR32(GtAdhocObject) *result);
void adhoc_mproduct_information_get_parental_level(GT_PTR32(GtAdhocObject) *result);
void adhoc_mscene_face_set_clear_color_buffer(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                              u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_msound_fade_out_music(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                 u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_msound_play(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                       u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_msound_stop_music(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_msystem_condition_is_exit_game(GT_PTR32(GtAdhocObject) *result);
void adhoc_msystem_configuration_get_enter_button_assign(GT_PTR32(GtAdhocObject) *result);
void adhoc_msystem_configuration_set_temporal_antialias(GT_PTR32(GtAdhocObject) *result,
                                                         u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_mwatcher_append(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mwatcher_remove(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_pdistd_is_debug_version(GT_PTR32(GtAdhocObject) *result);

/* Instruction class constructors called by the factory (guest addresses in note 25). */
void gt_symbol_vec_ctor_one(GtAdhocSymbolVec *vec, void *sym_slot); /* 0x271bdc */
void gt_symbol_vec_assign(GtAdhocSymbolVec *dst, const GtAdhocSymbolVec *src);
void gt_symbol_vec_destroy(GtAdhocSymbolVec *vec);                             /* 0x271a88 */
extern GT_PTR32(GtAdhocObject) gt_holder_nil_004f2fd0;                                  /* 0x004f2fd0 */
void *gt_ctor_00(u32 arg0);
void *gt_ctor_01(void);
void *gt_ctor_02(GT_PTR32(GtAdhocSymbol) *name_slot);
void *gt_ctor_03(GtAdhocSymbolVec *vec);
void *gt_ctor_04(GT_PTR32(GtAdhocObject) *holder);
void *gt_ctor_05(GT_PTR32(GtAdhocObject) *holder);
void *gt_ctor_06(u32 arg0);
void *gt_ctor_07(GT_PTR32(GtAdhocSymbol) *name_slot, GtAdhocSymbolVec *vec);
void *gt_ctor_08(void);
void *gt_ctor_09(float arg0);
void *gt_ctor_0a(GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *holder);
void *gt_ctor_0b(GtAdhocSymbolVec *vec, GT_PTR32(GtAdhocSymbol) *name_slot,
                 GT_PTR32(GtAdhocSymbol) *name_slot2);
void *gt_ctor_0c(u32 arg0);
void *gt_ctor_0d(u32 arg0);
void *gt_ctor_0e(u32 arg0);
void *gt_ctor_0f(u32 arg0);
void *gt_ctor_10(u32 arg0);
void *gt_ctor_11(GT_PTR32(GtAdhocSymbol) *name_slot);
void *gt_ctor_12(u32 arg0);
void *gt_ctor_13(u32 arg0);
void *gt_ctor_14(GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *holder);
void *gt_ctor_15(GtAdhocSymbolVec *vec);
void *gt_ctor_16(void);
void *gt_ctor_17(void);
void *gt_ctor_18(void);
void *gt_ctor_19(u32 arg0);
void *gt_ctor_1a(void);
void *gt_ctor_1b(u32 arg0);
void *gt_ctor_1c(GT_PTR32(GtAdhocSymbol) *name_slot);
void *gt_ctor_1d(GT_PTR32(GtAdhocString) *str);
void *gt_ctor_1e(u32 arg0);
void *gt_ctor_1f(void);
void *gt_ctor_20(u32 arg0);
void *gt_ctor_21(GT_PTR32(GtAdhocObject) *holder);
void *gt_ctor_22(GT_PTR32(GtAdhocObject) *holder);
void *gt_ctor_23(GtAdhocSymbolVec *vec);
void *gt_ctor_24(GtAdhocSymbolVec *vec);
void *gt_ctor_25(GtAdhocSymbolVec *vec);
void *gt_ctor_26(GtAdhocSymbolVec *vec);
void *gt_ctor_27(GT_PTR32(GtAdhocString) *str);
void *gt_ctor_28(GT_PTR32(GtAdhocObject) *holder);
void *gt_ctor_29(GT_PTR32(GtAdhocObject) *holder);
void *gt_ctor_2a(u32 arg0);
void *gt_ctor_2b(u32 arg0, u32 arg1);
void *gt_ctor_2c(void);
void *gt_ctor_2d(u32 arg0, u32 arg1);
void *gt_ctor_2e(u32 arg0);
void *gt_ctor_2f(void);
void *gt_ctor_30(GT_PTR32(GtAdhocSymbol) *name_slot);
void *gt_ctor_31(u32 arg0, u32 arg1);
void *gt_ctor_32(u32 arg0);
void *gt_ctor_33(void);
void *gt_ctor_34(void);
void *gt_ctor_35(void);
void *gt_ctor_36(void);
void *gt_ctor_37(u32 arg0);
void *gt_ctor_38(void);
void *gt_ctor_39(void);
void *gt_ctor_3a(u32 arg0);
void *gt_ctor_3b(u32 arg0, u32 arg1);
void *gt_ctor_3c(u32 arg0, u32 arg1);
void *gt_ctor_3d(void);
void *gt_ctor_3e(void);
void *gt_ctor_3f(u32 arg0);
void *gt_ctor_40(u32 arg0);
void *gt_ctor_41(u32 arg0);
void *gt_ctor_42(void);

/* Symbol-list vectors stored in instruction operand words (three words at `word`). */
static __inline__ GtAdhocSymbolVec gt_instr_symvec_get(const GtAdhocInstr *instr, u32 word)
{
    GtAdhocSymbolVec v;

    GT_STORE_P(v.begin , (GT_PTR32(GtAdhocSymbol) *)GT_LOAD_P(void, instr->operands[word].ptr));
    GT_STORE_P(v.end , (GT_PTR32(GtAdhocSymbol) *)GT_LOAD_P(void, instr->operands[word + 1].ptr));
    GT_STORE_P(v.cap , (GT_PTR32(GtAdhocSymbol) *)GT_LOAD_P(void, instr->operands[word + 2].ptr));
    return v;
}

static __inline__ void gt_instr_symvec_set(GtAdhocInstr *instr, u32 word, GtAdhocSymbolVec v)
{
    GT_STORE_P(instr->operands[word].ptr , GT_LOAD_P(GT_PTR32(GtAdhocSymbol), v.begin));
    GT_STORE_P(instr->operands[word + 1].ptr , GT_LOAD_P(GT_PTR32(GtAdhocSymbol), v.end));
    GT_STORE_P(instr->operands[word + 2].ptr , GT_LOAD_P(GT_PTR32(GtAdhocSymbol), v.cap));
}

static __inline__ void gt_instr_read_symvec(GtAdhocInstr *instr, u32 word, GtAdhocReader *reader)
{
    adhoc_read_symbol_list((GtAdhocSymbolVec *)(void *)&instr->operands[word], reader);
}

/* Helper routines outside the rewrite files that the opcode handlers call. */
void gt_holder_init_nil_259438(GT_PTR32(GtAdhocObject) *slot);   /* 0x259438 */
void gt_module_undefine(GtAdhocObject *scope, GtAdhocSymbolVec *names); /* 0x279f34 */
void gt_static_define_impl(GtAdhocObject *scope, GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *value_slot); /* 0x41c45c */
u32 gt_operator_eval(GT_PTR32(GtAdhocObject) *result_slot, GT_PTR32(GtAdhocSymbol) *op_symbol, u32 argc, GT_PTR32(GtAdhocObject) *args); /* 0x27458c */
void gt_find_method(GtAdhocObject *obj, GT_PTR32(GtAdhocObject) *out, GtAdhocSymbolVec *names); /* 0x273148 */
GT_PTR32(GtAdhocSymbol) *gt_symvec_ref(GT_PTR32(GtAdhocSymbol) *out, GtAdhocSymbolVec *vec, u32 index); /* 0x2719e0 */
void gt_attribute_accessor_new(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *object_slot, GT_PTR32(GtAdhocObject) *accessor_slot); /* 0x2770e8 */
void gt_map_holder_new(GT_PTR32(GtAdhocObject) *out_slot); /* 0x27d3f4 */
void gt_array_holder_new(GT_PTR32(GtAdhocObject) *out_slot, u32 count); /* 0x294c1c */
void gt_array_holder_new_empty(GT_PTR32(GtAdhocObject) *out_slot); /* 0x294a70 */
void gt_value_new_float_bits(GT_PTR32(GtAdhocObject) *out_slot, float value); /* 0x283eec */
void gt_value_new_uint(GT_PTR32(GtAdhocObject) *out_slot, u32 value); /* 0x25ba8c */
void gt_value_new_void(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocString) *name_slot, u32 line); /* 0x2ab890 */
void gt_value_new_element_pair(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocObject) *first, GT_PTR32(GtAdhocObject) *second); /* 0x2862dc */
void gt_value_new_long(GT_PTR32(GtAdhocObject) *out_slot, u64); /* 0x27f160 */
void gt_value_new_ulong(GT_PTR32(GtAdhocObject) *out_slot, void *unused, u32 lo, u32 hi); /* 0x259ee8 */
void gt_value_new_double(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocThread *f, u32 lo, u32 hi); /* 0x287098 */

/* Shared native return/convert shapes (the value factories build a holder in a stack slot,
 * then the result is assigned unless it aliases that slot and the slot released). */
static __inline__ s32 gt_ad_hoc_to_int(GtAdhocObject *object)
{
    return GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->to_int)(object);
}

static __inline__ float gt_ad_hoc_to_float(GtAdhocObject *object)
{
    return GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->to_float)(object);
}

static __inline__ u32 gt_ad_hoc_argv_int(GT_PTR32(GtAdhocObject) *argv, u32 index)
{
    return (u32)gt_ad_hoc_to_int(GT_LOAD_P(GtAdhocObject, argv[index]));
}

static __inline__ float gt_ad_hoc_argv_float(GT_PTR32(GtAdhocObject) *argv, u32 index)
{
    return gt_ad_hoc_to_float(GT_LOAD_P(GtAdhocObject, argv[index]));
}

static __inline__ void gt_ad_hoc_hand_back(GT_PTR32(GtAdhocObject) *result, GtAdhocObject *scratch)
{
    if (result != (GT_PTR32(GtAdhocObject) *) &scratch)
        gt_holder_assign(result, scratch);
    gt_holder_release(&scratch);
}

static __inline__ void gt_ad_hoc_return_int(GT_PTR32(GtAdhocObject) *result, u32 value)
{
    GtAdhocObject *scratch = 0;
    gt_value_new_int(&scratch, value);
    gt_ad_hoc_hand_back(result, scratch);
}

static __inline__ void gt_ad_hoc_return_bool(GT_PTR32(GtAdhocObject) *result, u32 value)
{
    GtAdhocObject *scratch = 0;
    gt_value_new_bool(&scratch, (u8)(value != 0));
    gt_ad_hoc_hand_back(result, scratch);
}

static __inline__ void gt_ad_hoc_return_float(GT_PTR32(GtAdhocObject) *result, float value)
{
    GtAdhocObject *scratch = 0;
    gt_value_new_float_bits((GT_PTR32(GtAdhocObject) *) &scratch, value);
    gt_ad_hoc_hand_back(result, scratch);
}

static __inline__ void gt_ad_hoc_return_long(GT_PTR32(GtAdhocObject) *result, void *arg1, u32 low, u32 high)
{
    GtAdhocObject *scratch = 0;
    gt_value_new_ulong((GT_PTR32(GtAdhocObject) *) &scratch, arg1, low, high);
    gt_ad_hoc_hand_back(result, scratch);
}
GT_PTR32(GtAdhocObject) *gt_vstack_var_slot(GtAdhocValueStack *stack, u32 index); /* 0x26e768 */
GT_PTR32(GtAdhocObject) *gt_vstack_local_slot(GtAdhocValueStack *stack, u32 index); /* 0x26e780 */
void gt_vstack_push_0026e8a0(GtAdhocValueStack *stack, void *value_slot); /* 0x26e8a0 */
GT_PTR32(GtAdhocObject) *gt_vstack_define_var(GtAdhocValueStack *stack, u32 index, GT_PTR32(GtAdhocObject) *value_slot); /* 0x26e9a4 */
GT_PTR32(GtAdhocObject) *gt_vstack_resolve_var(GtAdhocValueStack *stack, u32 index, GT_PTR32(GtAdhocObject) *value_slot); /* 0x26ebd8 */
GT_PTR32(GtAdhocObject) *gt_vstack_pop_26e708(GtAdhocValueStack *stack); /* 0x26e708 */
GT_PTR32(GtAdhocObject) *gt_vstack_top_26e724(GtAdhocValueStack *stack); /* 0x26e724 */
GT_PTR32(GtAdhocObject) *gt_vstack_pop_n_26e73c(GtAdhocValueStack *stack, u32 n); /* 0x26e73c */
void gt_vstack_clear_above_locals_26e8fc(GtAdhocValueStack *stack, u32 n); /* 0x26e8fc */
void gt_vstack_clear_locals_26e9f8(GtAdhocValueStack *stack, u32 n); /* 0x26e9f8 */
void gt_module_member_spec(GT_PTR32(GtAdhocObject) *out_slot, void *arg1, GT_PTR32(GtAdhocObject) *value_a, GT_PTR32(GtAdhocObject) *value_b); /* 0x280910 */
GT_PTR32(GtAdhocObject) *gt_hmodule_find_member(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocObject *scope, GT_PTR32(GtAdhocObject) *temp_slot, GtAdhocSymbolVec *names); /* 0x279a34 */
u32 gt_hmodule_find_qualified(GtAdhocObject *scope, GT_PTR32(GtAdhocString) *path_slot); /* 0x2780f8 */
u32 gt_module_define_qualified(GtAdhocObject *scope, GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocSymbol) *name_slot); /* 0x277fd0 */
void gt_adhoc_system_handle_299d14(void *out_slot); /* 0x299d14 */
void *gt_adhoc_root_module_slot_297cb0(void *sys); /* 0x297cb0 */
u32 adhoc_math_clamp(void *out_slot, void *unused, GT_PTR32(GtAdhocObject) *argv); /* 0x29f9fc */
u32 adhoc_math_sqrt(void *out_slot, void *unused, GT_PTR32(GtAdhocObject) *argv); /* 0x29fbe8 */
u32 adhoc_math_abs(void *out_slot, void *unused, GT_PTR32(GtAdhocObject) *argv); /* 0x29f4f0 */
void gt_hvalue_new_expr(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *value_slot); /* 0x270f00 */
void gt_hvalue_new_value24(GtAdhocObject *obj, GT_PTR32(GtAdhocObject) *value_slot); /* 0x283040 */
void gt_hvalue_new_member(GtAdhocObject *obj, GT_PTR32(GtAdhocObject) *base_slot, GT_PTR32(GtAdhocObject) *value_slot); /* 0x27c550 */
void gt_hvalue_new_holder(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *value_slot); /* 0x270a4c */
GT_PTR32(GtAdhocSymbol) *gt_symvec_last_ref(GT_PTR32(GtAdhocSymbol) *out, GtAdhocSymbolVec *vec); /* 0x271a14 */
s32 gt_symvec_count(GtAdhocSymbolVec *vec); /* 0x2719bc */
void gt_array_reserve_0041d9c4(void *vec, u32 count); /* 0x41d9c4 */
void gt_attribute_define_impl(GtAdhocObject *scope, GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *value_slot); /* 0x41c3c8 */
void gt_module_define_member(GtAdhocObject *scope, GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *value_slot); /* 0x278868 */
void gt_module_define_member_const(GtAdhocObject *scope, GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocObject) *value_slot); /* 0x27882c */
void gt_string_basic_ctor(void *out_slot, const char *text, void *tmp);
GT_PTR32(GtAdhocString) *gt_string_append_003ead1c(GT_PTR32(GtAdhocString) *dst, const char *text, u32 len);
GT_PTR32(GtAdhocString) *gt_string_assign_from_cstr(GT_PTR32(GtAdhocString) *dst, GT_PTR32(GtAdhocString) *src);
void gt_hmodule_current(void *out_slot);
void *gt_adhoc_system(void *self);
GT_PTR32(GtAdhocString) *gt_string_list_append(GT_PTR32(GtAdhocString) *dst, const char *text, u32 len);
void gt_value_new_string_from_holder(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocString) *name_slot, u32 line);
void gt_hmodule_value_new(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocObject) *source_slot); /* 0x2783a4 */
s32 gt_frame_push_scope(GtAdhocThread *f, GtAdhocObject *scope); /* 0x25ec54 */
u32 gt_hmodule_resolve_import(GtAdhocObject *scope, GT_PTR32(GtAdhocObject) *out_slot, GtAdhocSymbolVec *names); /* 0x279bb0 */
u32 gt_holder_check_assign(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocObject) *src_slot); /* 0x27828c */
void gt_module_import_bind(GtAdhocObject *scope, GT_PTR32(GtAdhocObject) *resolved, GT_PTR32(GtAdhocSymbol) *name_slot, GT_PTR32(GtAdhocSymbol) *alias_slot); /* 0x27a99c */
u32 gt_require_module_find(GtAdhocObject *scope, GT_PTR32(GtAdhocString) *path_slot);
void gt_function_object_ctor(GtAdhocObject *obj, GT_PTR32(GtAdhocObject) *expr_slot); /* 0x283040 */
void gt_method_object_ctor(GtAdhocObject *obj, GT_PTR32(GtAdhocObject) *base_slot, GT_PTR32(GtAdhocObject) *expr_slot); /* 0x27c550 */
void gt_module_object_define(GtAdhocObject *scope, GT_PTR32(GtAdhocObject) *out_slot, GtAdhocSymbolVec *names); /* 0x27bd4c */
u32 gt_holder_is_class(GT_PTR32(GtAdhocObject) *slot); /* 0x25950c */
void gt_class_define_object(void *self, GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocSymbol) *name_slot, u32 argc, GT_PTR32(GtAdhocObject) *argv); /* 0x273c54 */
void gt_module_define_class(GtAdhocObject *scope, GT_PTR32(GtAdhocObject) *out_slot); /* 0x278e50 */
u32 gt_value_convert_class(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocObject) *src_slot); /* 0x28e2dc */
void *gt_global_class_meta(void); /* 0x28e19c */
void gt_adhoc_holder_get(void *out_slot);
void *gt_adhoc_root(void *self);
u32 gt_module_find_path(GtAdhocObject *scope, GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocSymbol) *name_slot);
u32 gt_hmodule_lookup_by_name(GtAdhocObject *scope, GT_PTR32(GtAdhocString) *path_slot);
extern GT_PTR32(GtAdhocSymbol) gt_global_symbol_004f2fe0;
extern GT_PTR32(GtAdhocSymbol) gt_global_symbol_004f2ff0;

extern const GtAdhocValueVtbl gt_value_vtable_004b2b88;
extern const GtAdhocValueVtbl gt_value_int_vtable_004b4578;
extern const GtAdhocValueVtbl gt_value_float_vtable_004b7f20;
extern const GtAdhocValueVtbl gt_value_bool_vtable_004b8c00;
extern const GtAdhocValueVtbl gt_value_long_vtable_004b4688;
void gt_construct_int_002814cc(GtAdhocValue *self, u32 value); /* 0x2814cc */
void gt_construct_float_00283708(GtAdhocFloatValue *self, float value); /* 0x283708 */
void gt_construct_bool_002933bc(GtAdhocBoolValue *self, u8 value); /* 0x2933bc */
void gt_construct_long_002597a0(GtAdhocLongValue *self, u64 value); /* 0x2597a0 */
extern const GtAdhocValueVtbl gt_hvalue_vtable_004cba70;

/* Rewritten subsystem function prototypes. */
u32 adhoc_exec_array_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_array_const_old(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_array_push(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_assign(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_assign_old(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_assign_pop(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_attribute_define(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_attribute_eval(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_attribute_push(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_binary_assign_operator(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_binary_operator(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_bool_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_call(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_call_old(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_class_define(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_double_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_element_eval(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_element_push(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_eval(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_float_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_function_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_function_define(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_import(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_int_const(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_jump(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_jump_if_false(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_jump_if_true(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_leave(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_list_assign(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_list_assign_old(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_local_define(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_logical_and(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_logical_and_old(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_logical_or(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_logical_or_old(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_long_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_map_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_map_const_old(GtAdhocInstr *instr, GtAdhocThread *f);
void *adhoc_exec_map_insert(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_method_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_method_define(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_module_constructor(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_module_define(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_nil_const(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_nop(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_object_selector(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_pop(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_pop_old(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_print(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_set_state(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_set_state_old(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_source_file(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_static_define(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_string_const(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_string_push(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_symbol_const(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_throw(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_try_catch(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_uint_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_ulong_const(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_unary_assign_operator(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_unary_operator(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_undef(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_variable_eval(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_variable_push(GtAdhocInstr *instr, GtAdhocThread *f);
u32 adhoc_exec_require(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_exec_void_const(GtAdhocInstr *instr, GtAdhocThread *f);
void adhoc_read_array_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_array_const_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_array_push(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_assign(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_assign_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_assign_pop(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_attribute_eval(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_attribute_push(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_binary_assign_operator(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_binary_operator(GtAdhocInstr *instr, GtAdhocReader *reader);
GtAdhocReader *adhoc_read_bool_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_call(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_call_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_class_define(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_double_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_element_eval(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_element_push(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_eval(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_float_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_import(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_int_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_jump(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_jump_if_false(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_jump_if_true(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_leave(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_list_assign(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_list_assign_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_logical_and(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_logical_and_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_logical_or(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_logical_or_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_long_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_map_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_map_const_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_map_insert(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_module_constructor(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_module_define(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_nil_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_nop(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_object_selector(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_pop(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_pop_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_print(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_require(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_set_state(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_set_state_old(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_source_file(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_string_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_string_push(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_symbol_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_throw(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_try_catch(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_uint_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_ulong_const(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_unary_assign_operator(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_unary_operator(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_undef(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_variable_eval(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_variable_push(GtAdhocInstr *instr, GtAdhocReader *reader);
void adhoc_read_void_const(GtAdhocInstr *instr, GtAdhocReader *reader);

/* ------------------------------------------------------------------------------ */
/* Adapted game natives (Cycle 5): helpers, result shapes and prototypes          */
/* ------------------------------------------------------------------------------ */

/* 16-byte temporary symbol handle filled by Object.toSymbol (vtable slot 0x5c). */
typedef struct GtAdhocSymbolRef {
    GT_PTR32(GtAdhocSymbol) symbol;
    u32 pad[3];
} GtAdhocSymbolRef;
#ifdef GT_ADHOC_32BIT_LAYOUT
_Static_assert(sizeof(GtAdhocSymbolRef) == 0x10, "GtAdhocSymbolRef size");
#endif

extern const char s_HObject_004ace38[];
extern const char s_HClass_004acf18[];
extern const char s_HString_004ac754[];
extern const char s_HObject_004ac6b8[];
extern const char s_HObject_004aad38[];
extern const char s_basic_string__substr_004ac7a8[];

void adhoc_as_class_00268410(void *out_slot, void *source_slot);
void adhoc_as_class_0028e548(void *out_slot, void *source_slot);
u32 gt_object_get_attribute_002734b0(GtAdhocObject *self, GT_PTR32(GtAdhocObject) *result, void *symbol);
u32 gt_object_set_attribute_0027361c(GtAdhocObject *self, void *symbol, GT_PTR32(GtAdhocObject) *value);
s32 gt_string_to_int_base_00268228(GtAdhocObject *string, s32 base);
u64 gt_string_to_long_base_00268248(GtAdhocObject *string, s32 base);
u64 gt_string_to_ulong_base_00267fbc(GtAdhocObject *string, s32 base);
void gt_string_upcase_0026b888(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocObject *string);
void gt_string_substr_0038996c(GT_PTR32(GtAdhocString) *out, GT_PTR32(GtAdhocString) *self, u32 pos, u32 count);
void gt_throw_out_of_range_00356edc(const char *what) __attribute__((__noreturn__));
u64 gt_ascii_string_hash_00318e38(const char *text);
void gt_value_new_long_0027f160(GT_PTR32(GtAdhocObject) *out_slot, u64);

/* Object natives. */
void adhoc_object_to_int(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_object_to_float(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_object_is_instance_of(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                 u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_object_get_object_attribute(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                       u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_object_set_object_attribute(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                       u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_object_to_bool(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_object_to_ulong(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_object_defined(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                          u32 argc, GT_PTR32(GtAdhocObject) *argv);

/* String natives. */
void adhoc_string_to_int(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                         u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_string_to_long(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                          u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_string_to_ulong(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                           u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_string_upcase(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_string_substr(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                         u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_string_ascii_string_hash(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);


/* Text/native helpers. */
extern const char s_HObject_00497d48[];
extern const char s_HObject_004a72d8[];
extern const char s_no_such_car_0048421c[];
extern const char s_no_such_course_00484440[];
extern const char s_no_such_car_00484f94[];
extern const char s_tuner_format_0049849c[];
extern const char s_tuner_label_format_00498478[];
extern const char s_default_nickname_0048a644[];
extern GT_PTR32(const char) const s_course_length_keywords_004dabbc[];
extern GT_PTR32(const char) const s_course_height_keywords_004dabb0[];
extern GT_PTR32(const char) const s_power_keywords_004dabd8[];
extern u32 gt_current_language_00565524;
extern u32 gt_length_unit_0056550c;
extern u32 gt_power_unit_00565510;

void gt_label_of_code_0012bfe0(s32, s32, char *buffer, u32 size);
void gt_short_name_of_code_0012ca9c(u32, u32, char *buffer, u32 size);
u64 gt_car_code_00037848(GT_PTR32(GtAdhocObject) *argv);
const char *gt_tuner_name_000377f8(s32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 gt_snprintf_0033367c(char *buffer, u32 size, const char *format, ...);
void *gt_string_class_00267f34(void);
const char *gt_language_name_00345634(u32 language);
s32 gt_system_param_string_0032ad6c(u32 id, char *buffer, u32 size);
const char *gt_version_branch_002b99b8(void);
const char *gt_product_number_short_002b9c6c(void);
void gt_money_string_002ba53c(u32, s32, char *buffer, u32 size);

static __inline__ __attribute__((unused)) void gt_adhoc_return_text(GT_PTR32(GtAdhocObject) *result, const char *text)
{
    GtAdhocString *chars = 0;
    GtAdhocObject *value = 0;
    u8 tmp[16];

    gt_string_from_cstr(&chars, text, tmp);
    gt_new_string_object_002692d4((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocString) *) &chars);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    gt_string_drop_cow(chars, tmp);
}

/* Text natives. */
void adhoc_mspecdb_get_car_label(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mspecdb_get_course_label(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mspecdb_get_car_short_name(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mcar_parameter_get_car_label(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mspecdb_get_tuner_code(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mspecdb_get_tuner_label(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mlocale_get_language(GT_PTR32(GtAdhocObject) *result);
void adhoc_msystem_utility_get_nickname(GT_PTR32(GtAdhocObject) *result);
void adhoc_mproduct_information_get_version_branch(GT_PTR32(GtAdhocObject) *result);
void adhoc_mproduct_information_get_game_product_number_short(GT_PTR32(GtAdhocObject) *result);
void adhoc_munit_get_unit_keyword_of_course_length(GT_PTR32(GtAdhocObject) *result);
void adhoc_munit_get_unit_keyword_of_course_height(GT_PTR32(GtAdhocObject) *result);
void adhoc_munit_get_unit_keyword_of_power(GT_PTR32(GtAdhocObject) *result);
void adhoc_mmisc_get_money_string(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_object_to_string(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);


/* Module, array, STStructure, MManager, MRandom, MSystemBGM and try_cast helpers. */
extern const char s_HModule_004ad360[];
extern const char s_HObject_004ad350[];
extern const char s_STStructure_004ab5a0[];
extern const char s_HObject_004ab520[];
extern const char s_HArray_004ae3cc[];
extern const char s_HObject_004ae328[];
extern const char s_MManager_004a23a0[];
extern const char s_HInt_004a9294[];
extern const char s_HObject_004a9260[];

void adhoc_as_class_002783a4(void *out_slot, void *source_slot);
void adhoc_as_class_0024ea18(void *out_slot, void *source_slot);
void adhoc_as_class_0024f34c(void *out_slot, void *source_slot);
void adhoc_as_class_00294674(void *out_slot, void *source_slot);
void adhoc_as_class_001c1850(void *out_slot, void *source_slot);
void adhoc_as_class_00281940(void *out_slot, void *source_slot);

void gt_module_clear_statics_0027924c(GtAdhocObject *module);
void gt_module_remove_static_00279e18(GtAdhocObject *module, void *symbol);
void gt_module_define_00278e50(GtAdhocObject *module, GT_PTR32(GtAdhocObject) *other_module);
void gt_module_define_named_00278ba8(GtAdhocObject *module, void *symbol,
                                    GT_PTR32(GtAdhocObject) *other_module);
void gt_attribute_define_0041c3c8(GtAdhocObject *module, void *symbol,
                                  GT_PTR32(GtAdhocObject) *value);

void gt_vector_erase_holder_00381798(void *vec, void *first, void *last);
void gt_vector_fill_insert_holder_00381f30(void *vec, void *pos, u32 count, void *value);

void gt_structure_define_004197a4(GtAdhocObject *structure, void *symbol,
                                  GT_PTR32(GtAdhocObject) *type);
void gt_structure_define_array_0024f5a4(GtAdhocObject *structure, void *symbol,
                                        GT_PTR32(GtAdhocObject) *type, u32 count, u32 zero);

void gt_mmanager_register_class_001c3cd4(GtAdhocObject *manager, GT_PTR32(GtAdhocObject) *cls);

s32 gt_integer_value_002815e8(GtAdhocObject *object);
float gt_random_float_0031acfc(float span);
float gt_random_float_between_003b5130(float lo, float hi, s32 *state);

u32 gt_bgm_context_size_002bf29c(void);
u32 gt_bgm_play_or_stop_0021c2f0(GT_PTR32(GtAdhocObject) *result, s32 argc,
                                  GT_PTR32(GtAdhocObject) *argv, u32 play);

void *gt_module_class_getter_00277c88(void);
void *gt_class_meta_getter_0028e1a8(void);

/* Module natives. */
u32 adhoc_module_clear_static(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_module_remove_static(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_module_define_module(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_module_define_attribute(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv);

/* Array / STStructure / MManager / MRandom / MSystemBGM natives. */
void adhoc_array_resize(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                        u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_ststructure_define(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                              u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mmanager_register_class(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mrandom_get_value(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_msystembgm_get_context_size(GT_PTR32(GtAdhocObject) *result);
u32 adhoc_msystembgm_stop(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);


/* Shared 32-bit truncation matching Allegrex trunc.w.s. */
static __inline__ __attribute__((unused)) s32 gt_adhoc_trunc_w_s(float value)
{
    if (!(value > -2147483648.0f && value < 2147483648.0f))
        return 0x7FFFFFFF;
    return (s32)value;
}

/* UI helpers used by the adapted UI natives. */
extern const char s_MRootWindow_004a0d28[];
extern const char s_MNode_004a1cb0[];
extern const char s_MRenderContext_004a10c4[];
extern const char s_MComposite_004a4b14[];
extern const char s_MUpdateContext_0049ef94[];
extern const char s_HObject_0049ef84[];
extern const char s_MTextFace_0049f9f0[];
extern const char s_MToolTipFace_0049f400[];
extern const char s_MMovieFace_004a1eb4[];
extern const char s_MOptionMenu_004a1920[];
extern const char s_HObject_004a1908[];
extern const char s_MIconBox_004a3a10[];
extern const char s_HObject_004a38d8[];
extern const char s_MListBox_004a29b8[];
extern const char s_HObject_004a297c[];
extern const char s_HObject_004a4b0c[];
extern const char s_HObject_004a10bc[];
extern const char s_MEvent_004a4818[];
extern const char s_MImageFace_004a37a4[];
extern const char s_HObject_004a3770[];
extern const char s_MToolTipFace_0049f400[];

void adhoc_as_class_0019f54c(void *out_slot, void *source_slot);
void adhoc_as_class_001b73a8(void *out_slot, void *source_slot);
void adhoc_as_class_001a7370(void *out_slot, void *source_slot);
void adhoc_as_class_001fd338(void *out_slot, void *source_slot);
void adhoc_as_class_00174000(void *out_slot, void *source_slot);
void adhoc_as_class_001856cc(void *out_slot, void *source_slot);
void adhoc_as_class_0017a844(void *out_slot, void *source_slot);
void adhoc_as_class_001bae4c(void *out_slot, void *source_slot);
void adhoc_as_class_001b2204(void *out_slot, void *source_slot);
void adhoc_as_class_001e1e50(void *out_slot, void *source_slot);
void adhoc_as_class_001c962c(void *out_slot, void *source_slot);
void adhoc_as_class_001f9b7c(void *out_slot, void *source_slot);
void adhoc_as_class_00165244(void *out_slot, void *source_slot);
void adhoc_as_class_001dd104(void *out_slot, void *source_slot);

void gt_holder_copy_00165188(void *dst_slot, void *src_slot);
void gt_holder_copy_001a7244(void *dst_slot, void *src_slot);
void gt_holder_copy_00173ae4(void *dst_slot, void *src_slot);
void gt_holder_copy_00272aac(void *dst_slot, void *src_slot);

void gt_root_window_set_focus_0019f01c(GtAdhocObject *root, GtAdhocObject *widget);
void *gt_node_copy_001b76c0(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocObject *node,
                            u32 argc, GT_PTR32(GtAdhocObject) *argv);
void gt_push_event_0017383c(void *update_context, GT_PTR32(GtAdhocObject) *event);
void *gt_update_context_render_00173260(void *update_context);
void gt_text_face_adjust_scale_0018530c(GtAdhocObject *face);
void gt_tooltip_remove_0017a3d0(GtAdhocObject *face);
void gt_movie_face_unload_001bd0c8(GtAdhocObject *face);
void *gt_root_window_focused_0019f130(GtAdhocObject *root);
u32 gt_option_menu_count_001b1828(GtAdhocObject *menu);
void gt_option_menu_current_001b1e18(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocObject *menu);
void gt_option_menu_item_001b1db4(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocObject *menu, u32 index);
void gt_option_menu_set_index_001b3c80(GtAdhocObject *menu, GtAdhocObject *context, u32 index);
s32 gt_icon_box_count_001e2b00(GtAdhocObject *box);
u32 gt_icon_box_item_visible_001e3700(GtAdhocObject *box, s32 index);
void gt_list_box_set_item_count_001cc27c(GtAdhocObject *box, u32 count);
void *gt_composite_child_001fcbf4(GtAdhocObject *composite, u32 index);
void gt_composite_clear_children_001b4ba0(void *child_list);

/* First UI native batch (20 functions). */
void adhoc_mroot_window_set_focus(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_mnode_do_copy(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                         u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mrender_context_push_event(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                      u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mcomposite_append_child(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_mupdate_context_get_render_context(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mrender_context_get_update_context(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mtext_face_adjust_scale(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mtooltip_face_remove(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mmovie_face_unload(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mroot_window_get_focused_widget(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mcomposite_count_child(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_moption_menu_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_moption_menu_get_item(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                 u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_moption_menu_set_index(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_micon_box_get_item_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                    u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_micon_box_get_item_visible(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                      u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mlist_box_set_item_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                    u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mcomposite_get_child(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_mcomposite_remove_child(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mcomposite_clear_window(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv);


/* Second UI native batch helpers. */
extern const char s_node_path_separator_004a1da8[];

u32 gt_update_context_sync_001c0558(s32 frames);
void gt_render_context_finish_00177b68(void *update_context);
void gt_render_context_close_page_001abc78(GtAdhocObject *render_context, GtAdhocObject *page);
GtAdhocObject *gt_render_context_common_page_001a7b0c(GtAdhocObject *render_context,
                                                       GtAdhocString *name);
void gt_update_context_set_key_filter_00177b18(void *update_context, void *filter);
void *gt_key_filter_001d1b30(void);
u32 gt_update_context_pad_button_00173270(GtAdhocObject *update_context, u32 button);
u32 gt_list_box_item_count_001c9ff0(GtAdhocObject *list_box);
void gt_list_box_item_widget_001cb584(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocObject *list_box,
                                      u32 index, GtAdhocObject *item_template);
void gt_icon_box_item_widget_001e3af4(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocObject *icon_box,
                                      u32 index, GtAdhocObject *item_template);
void gt_icon_box_set_item_count_001e4848(GtAdhocObject *icon_box, u32 columns, u32 rows);
void gt_icon_box_set_item_template_001e2050(GtAdhocObject *icon_box, GtAdhocObject *context,
                                            GtAdhocObject *item_template);
void gt_list_box_set_item_template_001c9c0c(GtAdhocObject *list_box, GtAdhocObject *context,
                                            GtAdhocObject *item_template);
void gt_icon_box_set_item_widget_001e378c(GtAdhocObject *icon_box, u32 index,
                                          GtAdhocObject *context, GT_PTR32(GtAdhocObject) *widget_holder);
void gt_node_path_001b8e20(GT_PTR32(GtAdhocString) *path, GtAdhocObject *node, u32 arg,
                           const char *separator);
GT_PTR32(GtAdhocString) *gt_image_face_path_001dba28(GtAdhocObject *face);
void gt_image_face_set_path_001df200(GtAdhocObject *face, GT_PTR32(GtAdhocString) *text);
void gt_image_face_set_texcoord_001dc428(float u, float v, GtAdhocObject *face, u32 corner);

/* Second UI native batch (20 functions). */
u32 adhoc_mupdate_context_sync(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mrender_context_finish(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mnode_do_initialize(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                               u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mlist_box_get_item_widget(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                     u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_micon_box_get_item_widget(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                     u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mrender_context_close_page(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                      u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_micon_box_set_item_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                    u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_micon_box_set_item_template(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                       u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_micon_box_set_item_widget(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                     u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mlist_box_set_item_template(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                       u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mcomposite_clear_child(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mrender_context_get_common_page(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                           u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_mrender_context_filter_key_event(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
u32 adhoc_mevent_dispatch_event(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mupdate_context_get_pad_button_state(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                                u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_moption_menu_apply_append(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                     u32 argc, GT_PTR32(GtAdhocObject) *argv);
u32 adhoc_mnode_get_node_path(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self);
void adhoc_mimage_face_get_image_path(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                      u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mimage_face_texcoord(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                u32 argc, GT_PTR32(GtAdhocObject) *argv);
void adhoc_mlist_box_get_item_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                    u32 argc, GT_PTR32(GtAdhocObject) *argv);

#endif /* GT_ADHOC_H */
