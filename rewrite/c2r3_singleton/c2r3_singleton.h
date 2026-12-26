/* GT PSP EBOOT hot_leaves singleton_forward wrappers: obtain a type's guarded static descriptor
 * through its getter and hand it to the script-name registration worker. */
#ifndef C2R3_SINGLETON_H
#define C2R3_SINGLETON_H
#include "../include/gt_types.h"

typedef struct R3StaticClass R3StaticClass;

extern R3StaticClass *static_class_003ec630(void);
extern void register_names_00186958(R3StaticClass *type);
extern R3StaticClass *static_class_003ec8a8(void);
extern void register_names_0018c8d8(R3StaticClass *type);
extern R3StaticClass *static_class_003ec9b0(void);
extern void register_names_001900bc(R3StaticClass *type);
extern R3StaticClass *static_class_003eca98(void);
extern void register_names_001918a0(R3StaticClass *type);
extern R3StaticClass *static_class_003ed9d4(void);
extern void register_names_00193794(R3StaticClass *type);
extern R3StaticClass *static_class_003ef384(void);
extern void register_names_00196660(R3StaticClass *type);
extern R3StaticClass *static_class_003ef7c0(void);
extern void register_names_0019704c(R3StaticClass *type);
extern R3StaticClass *static_class_003f0318(void);
extern void register_names_0019a074(R3StaticClass *type);
extern R3StaticClass *static_class_003f0b68(void);
extern void register_names_0019d440(R3StaticClass *type);
extern R3StaticClass *static_class_003f0be8(void);
extern void register_names_0019d31c(R3StaticClass *type);
extern R3StaticClass *static_class_003f2dc0(void);
extern void register_names_001a0ae4(R3StaticClass *type);
extern R3StaticClass *static_class_003f9278(void);
extern void register_names_001b0258(R3StaticClass *type);
extern R3StaticClass *static_class_003fa51c(void);
extern void register_names_001b4580(R3StaticClass *type);
extern R3StaticClass *static_class_003fa5f4(void);
extern void register_names_001b5b48(R3StaticClass *type);
extern R3StaticClass *static_class_003fb624(void);
extern void register_names_001b8cdc(R3StaticClass *type);
extern R3StaticClass *static_class_003fbce4(void);
extern void register_names_001bcf84(R3StaticClass *type);
extern R3StaticClass *static_class_003fc754(void);
extern void register_names_001befac(R3StaticClass *type);
extern R3StaticClass *static_class_003fe1d0(void);
extern void register_names_001c6f8c(R3StaticClass *type);
extern R3StaticClass *static_class_003ff524(void);
extern void register_names_001cca5c(R3StaticClass *type);

void r3sl_00186b10_singleton_forward(void);
void r3sl_0018c9fc_singleton_forward(void);
void r3sl_00190274_singleton_forward(void);
void r3sl_00191a58_singleton_forward(void);
void r3sl_0019394c_singleton_forward(void);
void r3sl_00196818_singleton_forward(void);
void r3sl_00197204_singleton_forward(void);
void r3sl_0019a22c_singleton_forward(void);
void r3sl_0019d608_singleton_forward(void);
void r3sl_0019d6ac_singleton_forward(void);
void r3sl_001a0c9c_singleton_forward(void);
void r3sl_001b037c_singleton_forward(void);
void r3sl_001b46a4_singleton_forward(void);
void r3sl_001b5d00_singleton_forward(void);
void r3sl_001b8e00_singleton_forward(void);
void r3sl_001bd0a8_singleton_forward(void);
void r3sl_001bf0d0_singleton_forward(void);
void r3sl_001c7144_singleton_forward(void);
void r3sl_001ccb80_singleton_forward(void);
#endif
