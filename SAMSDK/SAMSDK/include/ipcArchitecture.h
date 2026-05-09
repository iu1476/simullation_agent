#ifndef ipcArchitecture_h
#define ipcArchitecture_h

//
// This file used to be part of typ_Architecture.h; it is now
// used only for the IPC part of the larger Architecture and
// therefore has been moved to the ipc/ facility.
//

///////////////////////////////////////////////////
// Actors and Roles
//
//
//Motif Actor
//
#define TYP_FAC_Mot	(1 << 8)
#define TYP_FAC_Mot_mmg_srvr	(TYP_FAC_Mot | 1)
#define TYP_FAC_Mot_mmg_clnt	(TYP_FAC_Mot | 2)
#define TYP_FAC_Mot_cnv_srvr	(TYP_FAC_Mot | 3)
#define TYP_FAC_Mot_cnv_clnt	(TYP_FAC_Mot | 4)
#define TYP_FAC_Mot_ses_srvr	(TYP_FAC_Mot | 5)
#define TYP_FAC_Mot_ses_clnt	(TYP_FAC_Mot | 6)
#define TYP_FAC_Mot_mdu_srvr	(TYP_FAC_Mot | 7)
#define TYP_FAC_Mot_mdu_clnt	(TYP_FAC_Mot | 8)
#define TYP_FAC_Mot_cmd_srvr	(TYP_FAC_Mot | 9)
#define TYP_FAC_Mot_cmd_clnt	(TYP_FAC_Mot | 10)
#define TYP_FAC_Mot_qry_srvr	(TYP_FAC_Mot | 11)
#define TYP_FAC_Mot_qry_clnt	(TYP_FAC_Mot | 12)
#define TYP_FAC_Mot_mdm_srvr	(TYP_FAC_Mot | 13)
#define TYP_FAC_Mot_mdm_clnt	(TYP_FAC_Mot | 14)
#define TYP_FAC_Mot_osl_srvr	(TYP_FAC_Mot | 15)
#define TYP_FAC_Mot_osl_clnt	(TYP_FAC_Mot | 16)
//
// Job Actor
//
#define TYP_FAC_Job	(2 << 8)
#define TYP_FAC_Job_mmg_srvr    (TYP_FAC_Job | 1)
#define TYP_FAC_Job_mmg_clnt    (TYP_FAC_Job | 2)
#define TYP_FAC_Job_cnv_srvr    (TYP_FAC_Job | 3)
#define TYP_FAC_Job_cnv_clnt    (TYP_FAC_Job | 4)
#define TYP_FAC_Job_ses_srvr    (TYP_FAC_Job | 5)
#define TYP_FAC_Job_ses_clnt    (TYP_FAC_Job | 6)
#define TYP_FAC_Job_mdu_srvr    (TYP_FAC_Job | 7)
#define TYP_FAC_Job_mdu_clnt    (TYP_FAC_Job | 8)
#define TYP_FAC_Job_cmd_srvr    (TYP_FAC_Job | 9)
#define TYP_FAC_Job_cmd_clnt    (TYP_FAC_Job | 10)
#define TYP_FAC_Job_qry_srvr    (TYP_FAC_Job | 11)
#define TYP_FAC_Job_qry_clnt    (TYP_FAC_Job | 12)
#define TYP_FAC_Job_mdm_srvr    (TYP_FAC_Job | 13)
#define TYP_FAC_Job_mdm_clnt    (TYP_FAC_Job | 14)
#define TYP_FAC_Job_osl_srvr    (TYP_FAC_Job | 15)
#define TYP_FAC_Job_osl_clnt    (TYP_FAC_Job | 16)
//
// Mirror Actor
//
#define TYP_FAC_Mir	(3 << 8)
#define TYP_FAC_Mir_mir_srvr    (TYP_FAC_Mir | 1)
#define TYP_FAC_Mir_mir_clnt    (TYP_FAC_Mir | 2)


#endif // ipc_Architecture_h
