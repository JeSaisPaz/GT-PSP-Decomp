/* Gran Turismo PSP EBOOT - Range 1 Adhoc network rewrites. */
#ifndef GT_R1_NET_H
#define GT_R1_NET_H
#include "../r1_core/r1_common.h"

/* Adhoc registration slots (EBOOT .bss addresses live behind these externs). */
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mracespec_slot_004dec14;
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mreplayinfo_slot_004dec38;
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mracebuildparameter_slot_004dec54;
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mgamecondition_slot_004dec8c;
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mraceparameter_slot_004deca8;
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mcarthin_slot_004decc4;
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mcardriverparameter_slot_004dece0;
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mpaintingbooth_slot_004de9cc;
extern GT_PTR32(GtAdhocClass) r1_net_adhoc_mraceoperator_slot_004deb34;

/* Static Adhoc class registration callbacks. */
GtAdhocClass *adhoc_mracespec(void);
GtAdhocClass *adhoc_mreplayinfo(void);
GtAdhocClass *adhoc_mracebuildparameter(void);
GtAdhocClass *adhoc_mgamecondition(void);
GtAdhocClass *adhoc_mraceparameter(void);
GtAdhocClass *adhoc_mcarthin(void);
GtAdhocClass *adhoc_mcardriverparameter(void);
GtAdhocClass *adhoc_mpaintingbooth(void);
GtAdhocClass *adhoc_mraceoperator(void);


/* Wrapper helpers (batch 2). */
extern void net_cleanup_0024937c(void);
void net_waitadvertisee_cleanup_000017a0(void);
u32 adhoc_init_01CC98_clearEventCallback(void);
void adhoc_waitadvertisee_callee_17b0(void);
void adhoc_waitadvertisee_caller(void);
u32 adhoc_init_01D3BC_isDevelopVersion(void *slot);

#endif
