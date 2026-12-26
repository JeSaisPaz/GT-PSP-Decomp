/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 8u readable helpers (hand written). */
#ifndef GT_R8U_T33_H
#define GT_R8U_T33_H

#include "../include/gt_types.h"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#define R8U_A(x) ((u32)(__UINTPTR_TYPE__)(x))
#define R8U_P(x) ((void *)(__UINTPTR_TYPE__)(x))

typedef void (*R8uT33Fn)(void);

struct R8uT33SubInit {
    u8 pad_0[0x18];
    GT_FNPTR32(R8uT33Fn) f_18;
    u32 f_1c;
};

struct R8uT33CtorA {
    u8 pad_0[0x18];
    GT_FNPTR32(R8uT33Fn) f_18;
    u32 f_1c;
};

struct R8uT33CtorB {
    u8 pad_0[0x54];
    GT_PTR32(struct R8uT33SubInit) f_54;
    u8 pad_58[0x14];
    GT_PTR32(const void) f_6c;
    u32 f_70;
    GT_PTR32(const void) f_74;
    u32 f_78;
    u8 pad_7c[0x7c];
    struct R8uT33SubInit f_f8;
};

struct R8uT33Node;

struct R8uT33Vt0 {
    GT_FNPTR32(R8uT33Fn) f_0;
};

typedef void (*GtFn_R8uT33VtC_f_c)(void *, u32);
struct R8uT33VtC {
    u8 pad_0[0xc];
    GT_FNPTR32(GtFn_R8uT33VtC_f_c) f_c;
};

typedef void (*GtFn_R8uT33Vt0Call_f_0)(void *, u32);
struct R8uT33Vt0Call {
    GT_FNPTR32(GtFn_R8uT33Vt0Call_f_0) f_0;
};

struct R8uT33Obj0 {
    GT_PTR32(struct R8uT33Vt0) f_0;
};

struct R8uT33ObjC {
    GT_PTR32(struct R8uT33VtC) f_0;
};

struct R8uT33Obj0Call {
    GT_PTR32(struct R8uT33Vt0Call) f_0;
};

struct R8uT33Node {
    GT_PTR32(struct R8uT33Node) f_0;
    GT_PTR32(struct R8uT33ObjC) f_4;
};

typedef s32 (*GtFn_R8uT33Vt30_f_30)(void *, void *, void *);
struct R8uT33Vt30 {
    u8 pad_0[0x30];
    GT_FNPTR32(GtFn_R8uT33Vt30_f_30) f_30;
};

struct R8uT33Stream {
    GT_PTR32(struct R8uT33Vt30) f_0;
};

struct R8uT33IosBase {
    u8 pad_0[0x14];
    u32 f_14;
    u8 pad_18[0x60];
    GT_PTR32(struct R8uT33Stream) f_78;
};

struct R8uT33IosObject {
    GT_PTR32(const s32) f_0;
};

struct R8uT33Pair {
    u32 key;
    float value;
};

typedef void (*R8uT33CallFn)(void *arg);

struct R8uT33Cb {
    u32 entry;
    u32 mode;
};

struct R8uT33DecodeNode;
struct R8uT33DecodeObj;

typedef u32 (*GtFn_R8uT33DecodeVt_f_8)(struct R8uT33DecodeObj *, u32, u32, void *);
struct R8uT33DecodeVt {
    u8 pad_0[8];
    GT_FNPTR32(GtFn_R8uT33DecodeVt_f_8) f_8;
};

struct R8uT33DecodeObj {
    GT_PTR32(struct R8uT33DecodeVt) f_0;
};

struct R8uT33DecodeNode {
    u32 f_0;
    u8 pad_4[8];
    u8 state;
    u8 pad_d[3];
    GT_PTR32(const u8) base;
    u32 f_14;
    union {
        GT_PTR32(struct R8uT33DecodeNode) child;
        GT_PTR32(const u8) bytes;
        GT_PTR32(struct R8uT33DecodeObj) obj;
    } f_18;
    GT_PTR32(struct R8uT33DecodeNode) next;
};

#if GT_GUEST_LAYOUT
_Static_assert(offsetof(struct R8uT33CtorA, f_18) == 0x18, "CtorA.f_18");
_Static_assert(offsetof(struct R8uT33CtorB, f_54) == 0x54, "CtorB.f_54");
_Static_assert(offsetof(struct R8uT33CtorB, f_6c) == 0x6c, "CtorB.f_6c");
_Static_assert(offsetof(struct R8uT33CtorB, f_f8) == 0xf8, "CtorB.f_f8");
_Static_assert(offsetof(struct R8uT33Node, f_4) == 4, "Node.f_4");
_Static_assert(offsetof(struct R8uT33IosBase, f_14) == 0x14, "IosBase.f_14");
_Static_assert(offsetof(struct R8uT33IosBase, f_78) == 0x78, "IosBase.f_78");
#endif

extern void r8u_t33_callee_00308304(void *self);
extern void r8u_t33_callee_00309f38(void *self);
extern void r8u_t33_ext_002bc290(void);
extern const u8 r8u_t33_lab_0030c588[];
extern const u8 r8u_t33_lab_0030c590[];
extern void r8u_t33_clear_00450cfc(struct R8uT33IosBase *self, u32 flags);

void r8u_t33_0043865c(struct R8uT33CtorA *self);
void r8u_t33_004386d4(struct R8uT33CtorB *self);
u32 r8u_t33_0043b42c(GT_PTR32(struct R8uT33Node) *list, GT_PTR32(struct R8uT33Node) *end, u32 value);
u32 r8u_t33_0043b490(GT_PTR32(struct R8uT33Node) *list, GT_PTR32(struct R8uT33Node) *end, u32 value);
u32 r8u_t33_0043aacc(GT_PTR32(struct R8uT33Node) *cursor, GT_PTR32(struct R8uT33Node) *end, u32 value);
void r8u_t33_0046c078(struct R8uT33IosObject *object, u32 unused, s32 expected);
void r8u_t33_0043a7e0(struct R8uT33Pair *slot, const struct R8uT33Pair *item);
struct R8uT33Pair *r8u_t33_0043aa44(struct R8uT33Pair *first, struct R8uT33Pair *end, const struct R8uT33Pair *item);
u64 r8u_t33_0043bf20(u8 *first, u8 *last, const struct R8uT33Cb *callback);
u64 r8u_t33_0043bfd4(u8 *first, u8 *last, const struct R8uT33Cb *callback);
s32 r8u_t33_0044fed0(struct R8uT33DecodeNode *node, u32 offset);

struct R8uT33StringRec {
    GT_PTR32(u8) ptr;
    s32 len;
    u8 flag8;
    u8 flag9;
    u8 pad_a[2];
    u32 f_c;
};

extern u8 *r8u_t33_alloc_0036061c(u32 size);
struct R8uT33StringRec *r8u_t33_0044b268(struct R8uT33StringRec *first, struct R8uT33StringRec *last, struct R8uT33StringRec *out);
struct R8uT33StringRec *r8u_t33_0044c794(struct R8uT33StringRec *first, struct R8uT33StringRec *last, struct R8uT33StringRec *out);

/* Two-stage selector dispatch: fields f_18/f_14 pick a base object, the
   second selector f_20/f_1c (or f_28/f_24) picks a method on its result. */
struct R8uT33Dispatch {
    u8 pad_0[0x14];
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
    u32 f_28;
};

struct R8uT33DispatchArg {
    u32 f_0;
};

typedef u32 (*R8uT33Fn1)(u8 *target);

static inline u8 *r8u_t33_offset_target(u32 base, u32 selector)
{
    return (u8 *)R8U_P(base + (u32)((s32)selector >> 1));
}

static inline void *r8u_t33_resolve_slot(u32 slot, u32 selector, u8 *target, u32 *residual)
{
    if ((selector & 1u) == 0u)
    {
        if (residual != 0)
            *residual = (u32)((s32)selector >> 1);
        return R8U_P(slot);
    }
    if (residual != 0)
        *residual = slot;
    return GT_LOAD_P(void, *(GT_PTR32(void) *)((const u8 *)R8U_P(slot) + *(const u32 *)target));
}

static inline u32 r8u_t33_first(struct R8uT33Dispatch *object, struct R8uT33DispatchArg *arg)
{
    u32 selector = object->f_18;
    u8 *target = r8u_t33_offset_target(arg->f_0, selector);
    void *fn = r8u_t33_resolve_slot(object->f_14, selector, target, 0);
    return ((R8uT33Fn1)fn)(target);
}

static inline u32 r8u_t33_second(struct R8uT33Dispatch *object, u8 *target)
{
    void *fn = r8u_t33_resolve_slot(object->f_1c, object->f_20, target, 0);
    return ((R8uT33Fn1)fn)(target);
}

static inline void *r8u_t33_second_fn(struct R8uT33Dispatch *object, u8 *target, u32 *residual)
{
    return r8u_t33_resolve_slot(object->f_1c, object->f_20, target, residual);
}

extern u32 r8u_t33_arru32_00570fd0[];

extern u32 r8u_t33_h_002579ec(void *object);
extern void r8u_t33_h_00257a78(void *dst, const void *src);
extern void r8u_t33_h_00257ad8(void *dst, u32 value);
extern void r8u_t33_h_00283380(void *dst, const void *src);
extern void r8u_t33_h_0029e7a4(void *out, const void *src);
extern u32 r8u_t33_h_0029e920(void *holder);
extern u32 r8u_t33_h_0029eafc(void *holder);
extern u64 r8u_t33_h_0029e854(void *holder);
extern s32 r8u_t33_h_0035c804(const void *object, s32 value);
extern void r8u_t33_h_0038142c(void *object, void *buf);
extern void r8u_t33_h_00388564(void *dst, u32 value);
extern void r8u_t33_h_003885ac(void *dst, float value);
extern void r8u_t33_h_003e5070(void *dst, const void *src);
extern void r8u_t33_h_003e5eec(void *dst, const void *src);
extern void r8u_t33_h_003efbd0(void *dst, u32 value);
extern void r8u_t33_h_0042d41c(void *dst, u32 value2, u32 low, u32 high);
extern void r8u_t33_h_0042d44c(void *dst, u32 value2, u32 low, u32 high);
extern void r8u_t33_h_0042d4d8(void *dst, u32 value);
extern void r8u_t33_h_0042d50c(void *dst, u32 value2, u32 low, u32 high);
extern void r8u_t33_h_0042d598(void *dst, u32 value);
extern void r8u_t33_h_004289c0(void *dst, const void *src);
extern void r8u_t33_h_00429c0c(void *dst, const void *src);

u32 r8u_t33_00426304(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
void r8u_t33_00426814(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, u32 value5);
void r8u_t33_00428c88(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
void r8u_t33_00428dc4(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
u32 r8u_t33_00428e7c(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg);
void r8u_t33_00429cf8(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg);
u32 r8u_t33_0042a300(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg);
void r8u_t33_0042a3d8(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
void r8u_t33_0042eafc(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
void r8u_t33_00433320(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg);
void r8u_t33_00433434(struct R8uT33Dispatch *object, struct R8uT33DispatchArg *arg, void *value3);
void r8u_t33_004335f4(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, u32 value5);
void r8u_t33_00433824(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, u32 value5);
void r8u_t33_00433e8c(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
u32 r8u_t33_00433f8c(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
void r8u_t33_00434048(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
u32 r8u_t33_00435f94(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg);
u32 r8u_t33_004360a8(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg, u32 value4, void *value5);
u32 r8u_t33_004361a4(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg);
u32 r8u_t33_00436274(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg);
u32 r8u_t33_00436340(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg);
u32 r8u_t33_004365a8(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg);
u32 r8u_t33_00436674(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg);

#endif
