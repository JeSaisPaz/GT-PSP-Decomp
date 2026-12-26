#ifndef R8_CONSTRUCT_NODE_H
#define R8_CONSTRUCT_NODE_H

#include "../include/gt_types.h"

typedef struct R8CnVtbl { u32 slot[1]; } R8CnVtbl;
typedef struct R8CnOwner { GT_PTR32(const R8CnVtbl) vtbl; } R8CnOwner;
typedef struct R8CnPair { u32 first, second; } R8CnPair;
typedef struct R8CnNode {
    GT_PTR32(const u8) vtable;
    u32 word4, word8, wordc, word10;
    u32 first_lo;
    u32 first_hi;
    u32 second_lo;
    u32 second_hi;
} R8CnNode;
_Static_assert(sizeof(R8CnPair) == 8, "R8CnPair size");
#ifdef __mips__
_Static_assert(sizeof(R8CnOwner) == 4, "R8CnOwner size");
_Static_assert(sizeof(R8CnNode) == 0x24, "R8CnNode size");
#endif
extern const R8CnVtbl r8_cn_vtbl_0047724c[];
extern R8CnNode *r8_cn_alloc_00257c20(u32 size, u32 align);
extern void r8_cn_base_0027c214(R8CnNode *node, const char *name);
extern void r8_cn_wrap_00259414(GT_PTR32(R8CnNode) *out, GT_PTR32(R8CnNode) *in);
extern void r8_cn_add_002785c8(R8CnOwner *owner, GT_PTR32(R8CnNode) *wrapped);
extern u32 r8_cn_release_002579ec(GT_PTR32(R8CnNode) *wrapped);

extern const u8 r8_cn_vt_004cdeb0[];
extern const u8 r8_cn_vt_004cf6e0[];
extern const u8 r8_cn_vt_004cf948[];
extern const u8 r8_cn_vt_004cf9d0[];
extern const u8 r8_cn_vt_004d0180[];
extern const u8 r8_cn_vt_004d01e0[];
extern const u8 r8_cn_vt_004d0270[];
extern const u8 r8_cn_vt_004d0300[];
extern const u8 r8_cn_vt_004d0348[];
extern const u8 r8_cn_vt_004d0390[];
extern const u8 r8_cn_vt_004d04f0[];
extern const u8 r8_cn_vt_004d0538[];
extern const u8 r8_cn_vt_004d06e8[];
extern const u8 r8_cn_vt_004d0800[];
extern const u8 r8_cn_vt_004d16d8[];
extern const u8 r8_cn_vt_004d1720[];

u32 r8_construct_node_00418790(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
void r8_construct_node_00420358(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_004208ec(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00420da8(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00424418(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00425a14(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_004261d0(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00426444(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_004266f4(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00426924(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00429124(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_0042968c(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00429a9c(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
void r8_construct_node_0042b54c(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00433704(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);
u32 r8_construct_node_00433934(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second);

#endif
