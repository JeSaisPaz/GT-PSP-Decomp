/* GT PSP EBOOT make_instance factory wrappers: allocate, construct, then hand the object to init. */
#ifndef C2R3_MAKEINST_H
#define C2R3_MAKEINST_H
#include "../include/gt_types.h"

typedef struct R3Instance R3Instance;
typedef struct R3Holder { GT_PTR32(void) object_00; } R3Holder;
typedef struct R3FactoryBlock { GT_PTR32(void) object_00; } R3FactoryBlock;
_Static_assert(offsetof(R3Holder, object_00) == 0, "R3Holder object_00");
_Static_assert(offsetof(R3FactoryBlock, object_00) == 0, "R3FactoryBlock object_00");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3Holder) == 4, "R3Holder size");
_Static_assert(sizeof(R3FactoryBlock) == 4, "R3FactoryBlock size");
#endif

extern R3Instance *fn_00257c20(u32 size, u32 align);
extern void fn_0018d66c(R3Instance *object);
extern u32 fn_00272ab4(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_0018da20_make_instance(R3Holder *out);
extern void fn_0018db54(R3Instance *object);
extern u32 fn_001fbc94(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_0018e090_make_instance(R3Holder *out);
extern void fn_0018efc0(R3Instance *object);
extern u32 fn_00209868(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_0018f0a8_make_instance(R3Holder *out);
extern void fn_00190660(R3Instance *object);
extern u32 fn_001fd3d0(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_00190a8c_make_instance(R3Holder *out);
extern void fn_0019465c(R3Instance *object);
extern u32 fn_001908f4(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_001947e8_make_instance(R3Holder *out);
extern void fn_00196300(R3Instance *object);
extern u32 fn_001f85d0(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_001963f0_make_instance(R3Holder *out);
extern void fn_00197c2c(R3Instance *object);
extern u32 fn_0016fd98(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_00197d1c_make_instance(R3Holder *out);
extern void fn_00199908(R3Instance *object);
extern u32 fn_0019e74c(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_00199fd4_make_instance(R3Holder *out);
extern void fn_0019dda4(R3Instance *object);
extern u32 fn_001d4a60(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_0019df08_make_instance(R3Holder *out);
extern void fn_0019e564(R3Instance *object);
u32 r3mi_0019e904_make_instance(R3Holder *out);
extern void fn_001a1bcc(R3Instance *object);
u32 r3mi_001a1d80_make_instance(R3Holder *out);
extern void fn_001b0098(R3Instance *object);
u32 r3mi_001b0198_make_instance(R3Holder *out);
extern void fn_001b0a84(R3Instance *object);
extern u32 fn_001dd19c(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_001b0c70_make_instance(R3Holder *out);
extern void fn_001bac50(R3Instance *object);
u32 r3mi_001bbb20_make_instance(R3Holder *out);
extern void fn_001bdd64(R3Instance *object);
extern u32 fn_0020bd20(R3Holder *out, R3FactoryBlock *block);
u32 r3mi_001be9e8_make_instance(R3Holder *out);
extern void fn_001c7ab4(R3Instance *object);
u32 r3mi_001c7bd8_make_instance(R3Holder *out);
#endif
