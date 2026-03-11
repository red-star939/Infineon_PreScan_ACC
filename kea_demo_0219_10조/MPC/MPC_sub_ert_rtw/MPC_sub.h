/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MPC_sub.h
 *
 * Code generated for Simulink model 'MPC_sub'.
 *
 * Model version                  : 1.4
 * Simulink Coder version         : 9.6 (R2021b) 14-May-2021
 * C/C++ source code generated on : Thu Dec 18 17:17:57 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Infineon->TriCore
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_MPC_sub_h_
#define RTW_HEADER_MPC_sub_h_
#include <math.h>
#include <string.h>
#ifndef MPC_sub_COMMON_INCLUDES_
#define MPC_sub_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#endif                                 /* MPC_sub_COMMON_INCLUDES_ */

#include "MPC_sub_types.h"
#include "rt_nonfinite.h"
#include "rtGetInf.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T last_mv_DSTATE;               /* '<S14>/last_mv' */
  real_T last_x_PreviousInput[4];      /* '<S14>/last_x' */
  real_T Memory_PreviousInput;         /* '<Root>/Memory' */
  real_T Memory1_PreviousInput;        /* '<Root>/Memory1' */
  boolean_T Memory_PreviousInput_f[128];/* '<S14>/Memory' */
} DW_MPC_sub_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real_T MathFunction[2];        /* '<S14>/Math Function' */
  const real_T MathFunction1;          /* '<S14>/Math Function1' */
  const real_T MathFunction2;          /* '<S14>/Math Function2' */
} ConstB_MPC_sub_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T Egoval;                       /* '<Root>/Velocity' */
  real_T Range;                        /* '<Root>/Range' */
  real_T FC_velocity;                  /* '<Root>/FC_velocity' */
  real_T RPM;                          /* '<Root>/RPM' */
  real_T GEAR;                         /* '<Root>/GEAR' */
} ExtU_MPC_sub_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T throttle;                     /* '<Root>/throttle' */
  real_T brake;                        /* '<Root>/brake' */
  real_T drive_mode;                   /* '<Root>/drive_mode' */
  real_T target_gear;                  /* '<Root>/target_gear' */
} ExtY_MPC_sub_T;

/* Real-time Model Data Structure */
struct tag_RTM_MPC_sub_T {
  const char_T * volatile errorStatus;
};

/* Block states (default storage) */
extern DW_MPC_sub_T MPC_sub_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_MPC_sub_T MPC_sub_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_MPC_sub_T MPC_sub_Y;
extern const ConstB_MPC_sub_T MPC_sub_ConstB;/* constant block i/o */

/* Model entry point functions */
extern void MPC_sub_initialize(void);
extern void MPC_sub_step(void);
extern void MPC_sub_terminate(void);

/* Real-time Model object */
extern RT_MODEL_MPC_sub_T *const MPC_sub_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S14>/Floor' : Unused code path elimination
 * Block '<S14>/Floor1' : Unused code path elimination
 * Block '<S15>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S16>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S17>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S18>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S19>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S20>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S21>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S22>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S23>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S24>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S25>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S26>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S27>/Vector Dimension Check' : Unused code path elimination
 * Block '<S28>/Vector Dimension Check' : Unused code path elimination
 * Block '<S29>/Vector Dimension Check' : Unused code path elimination
 * Block '<S30>/Vector Dimension Check' : Unused code path elimination
 * Block '<S31>/Vector Dimension Check' : Unused code path elimination
 * Block '<S32>/Vector Dimension Check' : Unused code path elimination
 * Block '<S14>/constant' : Unused code path elimination
 * Block '<S33>/Vector Dimension Check' : Unused code path elimination
 * Block '<S14>/umin_scale2' : Unused code path elimination
 * Block '<S14>/umin_scale3' : Unused code path elimination
 * Block '<S14>/umin_scale5' : Unused code path elimination
 * Block '<S14>/ym_zero' : Unused code path elimination
 * Block '<S13>/m_zero' : Unused code path elimination
 * Block '<S13>/p_zero' : Unused code path elimination
 * Block '<S14>/Reshape' : Reshape block reduction
 * Block '<S14>/Reshape1' : Reshape block reduction
 * Block '<S14>/Reshape2' : Reshape block reduction
 * Block '<S14>/Reshape3' : Reshape block reduction
 * Block '<S14>/Reshape4' : Reshape block reduction
 * Block '<S14>/Reshape5' : Reshape block reduction
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'MPC_sub'
 * '<S1>'   : 'MPC_sub/Adaptive Cruise Control System'
 * '<S2>'   : 'MPC_sub/MATLAB Function1'
 * '<S3>'   : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_L0'
 * '<S4>'   : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_amax'
 * '<S5>'   : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_amin'
 * '<S6>'   : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_atrack'
 * '<S7>'   : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_dmin'
 * '<S8>'   : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_optsgn'
 * '<S9>'   : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_reldist'
 * '<S10>'  : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_vego'
 * '<S11>'  : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_vlead'
 * '<S12>'  : 'MPC_sub/Adaptive Cruise Control System/DataTypeConversion_vset'
 * '<S13>'  : 'MPC_sub/Adaptive Cruise Control System/MPC'
 * '<S14>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC'
 * '<S15>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Matrix Signal Check'
 * '<S16>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Matrix Signal Check1'
 * '<S17>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Matrix Signal Check2'
 * '<S18>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check'
 * '<S19>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check1'
 * '<S20>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check2'
 * '<S21>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check3'
 * '<S22>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check4'
 * '<S23>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check5'
 * '<S24>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check6'
 * '<S25>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check7'
 * '<S26>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Preview Signal Check8'
 * '<S27>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Scalar Signal Check'
 * '<S28>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Scalar Signal Check1'
 * '<S29>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Scalar Signal Check2'
 * '<S30>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Vector Signal Check'
 * '<S31>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Vector Signal Check1'
 * '<S32>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/MPC Vector Signal Check6'
 * '<S33>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/moorx'
 * '<S34>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/optimizer'
 * '<S35>'  : 'MPC_sub/Adaptive Cruise Control System/MPC/MPC/optimizer/optimizer'
 */
#endif                                 /* RTW_HEADER_MPC_sub_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
