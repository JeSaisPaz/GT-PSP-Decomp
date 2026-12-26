/* GT PSP EBOOT 0x00257c54..0x0046fdac - free-list push helpers. */
#ifndef C2_CONTAINERS_H
#define C2_CONTAINERS_H
#include "../include/gt_types.h"

typedef struct C2FreeNode_000c { u8 pad[12]; GT_PTR32(void) next; } C2FreeNode_000c;
typedef struct C2FreeNode_0010 { u8 pad[16]; GT_PTR32(void) next; } C2FreeNode_0010;

#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(C2FreeNode_000c, next) == 0xc, "C2FreeNode_000c next offset");
_Static_assert(sizeof(C2FreeNode_000c) == 16, "C2FreeNode_000c size");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(C2FreeNode_0010, next) == 0x10, "C2FreeNode_0010 next offset");
_Static_assert(sizeof(C2FreeNode_0010) == 20, "C2FreeNode_0010 size");
#endif

extern GT_PTR32(C2FreeNode_0010) c2_freelist_head_004fb610;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572a30;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572a60;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572a64;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572ac0;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572ae8;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572b10;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572b38;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572b60;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572b88;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572bb0;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572bd8;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572c00;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572c28;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572c58;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572c5c;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572c98;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572cc0;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572ce8;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572d10;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572d38;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572d60;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572d88;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572db0;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572dd8;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572e00;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572e28;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572e50;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572e78;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572ea0;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572ec8;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572ef0;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572f18;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572f48;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572f4c;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572f88;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572fb0;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00572fd8;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00573000;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00573030;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00573034;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00573070;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_00573098;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_005730c0;
extern GT_PTR32(C2FreeNode_000c) c2_freelist_head_005730e8;

C2FreeNode_0010 *c2_free_list_push_0028e0e0(C2FreeNode_0010 *node);
C2FreeNode_000c *c2_free_list_push_003e4de8(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003e88a8(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003e88e8(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003eaa3c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003eb030(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003ebcdc(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003ec87c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003ec960(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003eca48(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003ecbb0(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003ef334(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003ef46c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003f009c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003f0688(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003f06c8(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003f1a9c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003f91e4(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003f9edc(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003fa5a4(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003fa6bc(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003fbad0(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003fbdc0(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003fdd9c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_003fe400(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00400484(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040057c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00402438(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00403fe8(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00405670(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00406aa0(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00407428(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00407560(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040830c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040834c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040acac(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040ae58(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040af40(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040b5bc(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040c974(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040c9b4(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0040e020(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00410714(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_0041082c(C2FreeNode_000c *node);
C2FreeNode_000c *c2_free_list_push_00414e94(C2FreeNode_000c *node);

#endif
