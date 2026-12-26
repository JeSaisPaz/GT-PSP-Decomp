/* GT PSP EBOOT 0x001abc78 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a5314(void * p0, u32 p1);
extern void r8u_call_001a531c(void * p0, u32 p1);
extern void r8u_call_001aba10(u32 p0, u32 p1, u32 p2);
extern u32 r8u_call_001b5e60(void);
extern void r8u_call_001f982c(void * p0);
extern void r8u_call_00257970(void * p0);
extern void r8u_call_00257a28(void * p0);
extern void r8u_call_00277e84(void);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern void * r8u_call_0035e344(u32 p0);
extern void * r8u_call_003f5104(void * p0, void * p1);
extern void * r8u_call_003f59bc(void * p0, void * p1, void * p2);
extern u8 r8u_data_004caa78[];
extern u8 r8u_data_004caa88[];
extern u8 r8u_data_004cbd88[];
extern u8 r8u_data_004f0a04[];
extern u8 r8u_fnaddr_003f4a7c[];

void r8u_fn_001abc78(s32 value, R8uV001abc78_0 * other)
{
    u32 key;                       /* sp+0 */
    u32 entry[2];                  /* sp+4 */
    R8uMapMessage message = { 0 }; /* sp+12 */
    R8uV001abc78_4 *node;
    R8uV001abc78_5 *handler;

    r8u_call_003304e0(r8u_data_004f0a04);
    r8u_call_00257a28(other);
    other->f_138 = other->f_138 | 0x200;
    r8u_call_001aba10(value, value + 0x30, value + 0x18);
    GT_STORE_P(message.vtable, r8u_data_004cbd88);
    GT_STORE_P(message.leftmost, &message.color);
    GT_STORE_P(message.rightmost, &message.color);
    key = r8u_call_001b5e60();
    node = r8u_call_003f5104(message.compare, &key);
    if (((void *)&message.color == node) || (key < node->f_10)) {
        entry[0] = key;
        entry[1] = 0;
        node = r8u_call_003f59bc(message.compare, node, entry);
    }
    handler = r8u_call_0035e344(0xc);
    GT_STORE_P(handler->f_0, r8u_data_004caa88);
    GT_STORE_P(handler->f_4, r8u_fnaddr_003f4a7c);
    handler->f_8 = 0;
    GT_STORE_P(node->f_14, handler);
    GT_STORE_P(message.vtable, r8u_data_004caa78);
    GT_STORE_P(message.subject, other);
    r8u_call_001a531c(gt_ptr_from_u32((u32)value), gt_u32_from_ptr(&message));
    r8u_vcfn_001abc78_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001abc78_3, other->f_0)->f_164), other, value);
    r8u_call_001a5314(gt_ptr_from_u32((u32)value), gt_u32_from_ptr(&message));
    r8u_call_00257970(other);
    r8u_call_00277e84();
    GT_STORE_P(message.vtable, r8u_data_004caa78);
    r8u_call_001f982c(&message);
    r8u_call_0033057c(r8u_data_004f0a04);
}
