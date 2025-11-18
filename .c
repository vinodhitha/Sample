/**********************************************************/
/* VIVAS 1.1.2 generated file! DO NOT EDIT !!!!         */
/* Date of creation: 26.06.2025 17:15:49                  */
/* Unit name: StcItasCalc                          */
/**********************************************************/

#define VIVAS_StcItasCalc_GEN

#include "vivas_StcItasCalc_gen.h"

#if !(defined VIVAS_FaInT_Generic_GEN_H || defined VIVAS_FaInT_Active_GEN_H)
#ifdef __ghs__
HWL_ASIL_SDATA /*AddInSectDef*/
/* ghsautoimport variable needed to force linking of WEAK */
tUI8 __ghsautoimport_StcItasCalc = 0;
HWL_END_SDATA /*AddInSectDef*/
#endif
#endif

/************************************************************************************************************************/
/* variable name          : mAncI_TbtCompOffset_gdf32                                                                   */
/* used codesyntax        : AsilRamflRo                                                                                 */
/* used conversion        : TORQ_REAL                                                                                   */
/* description            : Torque offset calculated by the torque harmonics compensation (1st, 3rd, 6th and 9th order) */
/************************************************************************************************************************/
/* Codesyntax version     : 10                                                                                          */
/* variable range         : -2 .. 2                                                                                     */
/************************************************************************************************************************/
/* Read-only access, no definition/initialization here!                                                                 */
/* For Astree unit analysis, when not the owner, initialize the variable...                                             */
#ifdef AI_MODULE
__ASTREE_initialize((mAncI_TbtCompOffset_gdf32));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : mHwConfI_TbtCompOffsetLimitAbs_GDF32                                                        */
/* used codesyntax        : AsilRomDrivefl                                                                              */
/* used conversion        : TORQ_REAL                                                                                   */
/* description            : Torsion bar torque harmonics compensation safety limit.                                     */
/************************************************************************************************************************/
/* Codesyntax version     : 18                                                                                          */
/* variable range         : 0.0 .. 0.7                                                                                  */
/************************************************************************************************************************/
/* not the owner of this data object, no definition/initialization here!                                                */
/* For Astree unit analysis, when not the owner, initialize the variable...                                             */
#ifdef AI_MODULE
__ASTREE_initialize((mHwConfI_TbtCompOffsetLimitAbs_GDF32));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : mStcItasCalcI_TorsionBarTorque_gds16                                                        */
/* used codesyntax        : AsilRamRedWsw                                                                               */
/* used conversion        : TORQ_INT                                                                                    */
/* description            : Calculated torsion bar torque.                                                              */
/************************************************************************************************************************/
/* Codesyntax version     : 15                                                                                          */
/* possible phys. range   : -25.5 .. 25.5                                                                               */
/* variable range         : -26112 .. 26112                                                                             */
/************************************************************************************************************************/
HWL_ASIL_LOC_SDATA
AI_VOLATILE tSI16 mStcItasCalcI_TorsionBarTorque_gds16 = 0;
HWL_END_SDATA
HWL_ASIL_LOC_SDATA
AI_VOLATILE tUI32 zRedErrStcItasCalc_TorsionBarTorque_gdu32 = 0; /* always 32 bit for runtime optimization! */
HWL_END_SDATA
HWL_ASIL_RED_SDATA
AI_VOLATILE tSI16 mStcItasCalc_Red_TorsionBarTorque_gds16 = 0;
AI_VOLATILE tUI32 zRedErr2StcItasCalc_TorsionBarTorque_gdu32 = 0; /* always 32 bit for runtime optimization! */
HWL_END_SDATA
#ifdef __ASTREE__
   __ASTREE_volatile_input((zRedErrStcItasCalc_TorsionBarTorque_gdu32;[0,1000])); __ASTREE_volatile_input((zRedErr2StcItasCalc_TorsionBarTorque_gdu32;[0,1000]));
#endif
#ifdef AI_ASSERT
   __ASTREE_global_assert((mStcItasCalcI_TorsionBarTorque_gds16; [-26112,26112]));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : sStcItasDiagI_StiffnessAvailable_gde                                                        */
/* used codesyntax        : AsilRamRedWenRo                                                                             */
/* used conversion        : NO_UNIT                                                                                     */
/* description            : Indicates the stiffgness state                                                              */
/************************************************************************************************************************/
/* Codesyntax version     : 13                                                                                          */
/* variable range         : 0 .. 1                                                                                      */
/************************************************************************************************************************/
/* Read-only access, no definition/initialization here!                                                                 */
/* For Astree unit analysis, when not the owner, initialize the variable...                                             */
#ifdef AI_MODULE
__ASTREE_initialize((sStcItasDiagI_StiffnessAvailable_gde));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : tStcItasCalcI_SensDataTimestamp_gdu16                                                       */
/* used codesyntax        : AsilRamuw                                                                                   */
/* used conversion        : T_US                                                                                        */
/* description            : sensor data timestamp of local SCU                                                          */
/************************************************************************************************************************/
/* Codesyntax version     : 15                                                                                          */
/* possible phys. range   : 0 .. 65535                                                                                  */
/* variable range         : 0 .. 65535                                                                                  */
/************************************************************************************************************************/
HWL_ASIL_LOC_SDATA
AI_VOLATILE tUI16 tStcItasCalcI_SensDataTimestamp_gdu16 = 0U;
HWL_END_SDATA
#ifdef AI_ASSERT
   __ASTREE_global_assert((tStcItasCalcI_SensDataTimestamp_gdu16; [0,65535]));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : tStcItasCalcI_TimestampOffset_gdu16                                                         */
/* used codesyntax        : QmRamuw                                                                                     */
/* used conversion        : T_US                                                                                        */
/* description            : Remote timestamp offset between the sensor data timestamp and 0th OS valley timestamp       */
/************************************************************************************************************************/
/* Codesyntax version     : 14                                                                                          */
/* possible phys. range   : 0 .. 65535                                                                                  */
/* variable range         : 0 .. 65535                                                                                  */
/************************************************************************************************************************/
HWL_QM_LOC_SDATA
AI_VOLATILE tUI16 tStcItasCalcI_TimestampOffset_gdu16 = 0U;
HWL_END_SDATA
#ifdef AI_ASSERT
   __ASTREE_global_assert((tStcItasCalcI_TimestampOffset_gdu16; [0,65535]));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : wStcItasCalcI_FullRangeTorsionBarTwist_GDF32                                                */
/* used codesyntax        : AsilRomDrivefl                                                                              */
/* used conversion        : NO_UNIT                                                                                     */
/* description            : Full Twist Range (Diff-Angle)                                                               */
/************************************************************************************************************************/
/* Codesyntax version     : 18                                                                                          */
/* variable range         : 0.0 .. STC_ITAS_CALC_FULL_TWIST_RANGE                                                       */
/************************************************************************************************************************/
HWL_ASIL_ROS
const tF32 wStcItasCalcI_FullRangeTorsionBarTwist_GDF32 = STC_ITAS_CALC_FULL_TWIST_RANGE;
HWL_END_ROS
__ASTREE_global_assert((wStcItasCalcI_FullRangeTorsionBarTwist_GDF32; [0.0f,STC_ITAS_CALC_FULL_TWIST_RANGE]));
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : wStcItasCalcI_HalfRangeTorsionBarTwist_GDF32                                                */
/* used codesyntax        : AsilRomDrivefl                                                                              */
/* used conversion        : NO_UNIT                                                                                     */
/* description            : Half Twist Range (Diff-Angle)                                                               */
/************************************************************************************************************************/
/* Codesyntax version     : 18                                                                                          */
/* variable range         : 0.0 .. 7.2                                                                                  */
/************************************************************************************************************************/
HWL_ASIL_ROS
const tF32 wStcItasCalcI_HalfRangeTorsionBarTwist_GDF32 = STC_ITAS_CALC_FULL_TWIST_RANGE/2.0f;
HWL_END_ROS
__ASTREE_global_assert((wStcItasCalcI_HalfRangeTorsionBarTwist_GDF32; [0.0f,7.2f]));
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : yIfsNvShareI_DataSafe_gds                                                                   */
/* used codesyntax        : AsilNvSharestRo                                                                             */
/* used conversion        : NO_UNIT                                                                                     */
/* description            : Struct with frequently used Nv Share data                                                   */
/************************************************************************************************************************/
/* Codesyntax version     : 6                                                                                           */
/* Read-only access, no definition/initialization here!                                                                 */
/* For Astree unit analysis, when not the owner, initialize the variable...                                             */
#ifdef AI_MODULE
__ASTREE_initialize((yIfsNvShareI_DataSafe_gds));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : yStcItasCalcI_DiffAngleRawData_gds                                                          */
/* used codesyntax        : AsilRamRedWst                                                                               */
/* used conversion        : NO_UNIT                                                                                     */
/* description            : DiffAngle raw value from ITAS                                                               */
/************************************************************************************************************************/
/* Codesyntax version     : 14                                                                                          */
HWL_ASIL_LOC_SDATA
tHSL_ITAS_SENSOR_DATA_S yStcItasCalcI_DiffAngleRawData_gds = { {0u,0u,0u},{0u,0u,0u},0u };
HWL_END_SDATA
HWL_ASIL_LOC_SDATA
AI_VOLATILE tUI32 zRedErrStcItasCalc_DiffAngleRawData_gdu32 = 0; /* always 32 bit for runtime optimization! */
HWL_END_SDATA
HWL_ASIL_RED_SDATA
tHSL_ITAS_SENSOR_DATA_S yStcItasCalc_Red_DiffAngleRawData_gds = { {0u,0u,0u},{0u,0u,0u},0u };
AI_VOLATILE tUI32 zRedErr2StcItasCalc_DiffAngleRawData_gdu32 = 0; /* always 32 bit for runtime optimization! */
HWL_END_SDATA
#ifdef __ASTREE__
   __ASTREE_volatile_input((zRedErrStcItasCalc_DiffAngleRawData_gdu32;[0,1000])); __ASTREE_volatile_input((zRedErr2StcItasCalc_DiffAngleRawData_gdu32;[0,1000]));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/************************************************************************************************************************/
/* variable name          : yStcItasDiagI_TorsBarStfn_gdf32                                                             */
/* used codesyntax        : AsilRamRedRflRo                                                                             */
/* used conversion        : NO_UNIT                                                                                     */
/* description            : torsionbar stiffness value                                                                  */
/************************************************************************************************************************/
/* Codesyntax version     : 9                                                                                           */
/* variable range         : 0.0 .. 3.5                                                                                  */
/************************************************************************************************************************/
/* Read-only access, no definition/initialization here!                                                                 */
/* For Astree unit analysis, when RCHK_ is done, the redundancy parts must be defined...                                */
#ifdef AI_MODULE
   __ASTREE_initialize((yStcItasDiagI_TorsBarStfn_gdf32, yStcItasDiag_Red_TorsBarStfn_gdf32, zRedErrStcItasDiag_TorsBarStfn_gdu32, zRedErr2StcItasDiag_TorsBarStfn_gdu32));
   __ASTREE_volatile_input((zRedErrStcItasDiag_TorsBarStfn_gdu32;[0,1000])); __ASTREE_volatile_input((zRedErr2StcItasDiag_TorsBarStfn_gdu32;[0,1000]));
#endif
/*                                                                                                                      */
/* End of variable ******************************************************************************************************/


/* Number of quantities in unit StcItasCalc: 17.
VIVAS 1.1.2 EOF! DO NOT EDIT !!!! */
