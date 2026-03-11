/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: mpc_p1.h
 *
 * Code generated for Simulink model 'mpc_p1'.
 *
 * Model version                  : 1.2
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Mon Dec 15 11:03:44 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef mpc_p1_h_
#define mpc_p1_h_
#ifndef mpc_p1_COMMON_INCLUDES_
#define mpc_p1_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                                 /* mpc_p1_COMMON_INCLUDES_ */

#include "mpc_p1_types.h"
#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

#ifndef rtmGetTStart
#define rtmGetTStart(rtm)              ((rtm)->Timing.tStart)
#endif

/* Block signals (default storage) */
typedef struct {
  real_T Step;                         /* '<Root>/Step' */
  real_T xk1[3];                       /* '<S22>/optimizer' */
  real_T u;                            /* '<S22>/optimizer' */
  boolean_T iAout;                     /* '<S22>/optimizer' */
} B_mpc_p1_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T last_mv_DSTATE;               /* '<S2>/last_mv' */
  real_T last_x_PreviousInput[3];      /* '<S2>/last_x' */
  boolean_T Memory_PreviousInput;      /* '<S2>/Memory' */
} DW_mpc_p1_T;

/* Continuous states (default storage) */
typedef struct {
  real_T StateSpace_CSTATE[2];         /* '<Root>/State-Space' */
} X_mpc_p1_T;

/* State derivatives (default storage) */
typedef struct {
  real_T StateSpace_CSTATE[2];         /* '<Root>/State-Space' */
} XDot_mpc_p1_T;

/* State disabled  */
typedef struct {
  boolean_T StateSpace_CSTATE[2];      /* '<Root>/State-Space' */
} XDis_mpc_p1_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real_T MathFunction;           /* '<S2>/Math Function' */
  const real_T MathFunction1;          /* '<S2>/Math Function1' */
  const real_T MathFunction2;          /* '<S2>/Math Function2' */
} ConstB_mpc_p1_T;

#ifndef ODE3_INTG
#define ODE3_INTG

/* ODE3 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[3];                        /* derivatives */
} ODE3_IntgData;

#endif

/* Constant parameters (default storage) */
typedef struct {
  /* Computed Parameter: StateSpace_A_pr
   * Referenced by: '<Root>/State-Space'
   */
  real_T StateSpace_A_pr[2];

  /* Computed Parameter: StateSpace_A_ir
   * Referenced by: '<Root>/State-Space'
   */
  uint32_T StateSpace_A_ir[2];
} ConstP_mpc_p1_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T In1;                          /* '<Root>/In1' */
} ExtU_mpc_p1_T;

/* Real-time Model Data Structure */
struct tag_RTM_mpc_p1_T {
  const char_T *errorStatus;
  RTWSolverInfo solverInfo;
  X_mpc_p1_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_mpc_p1_T *contStateDisabled;
  boolean_T zCCacheNeedsReset;
  boolean_T derivCacheNeedsReset;
  boolean_T CTOutputIncnstWithState;
  real_T odeY[2];
  real_T odeF[3][2];
  ODE3_IntgData intgData;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    int_T numContStates;
    int_T numPeriodicContStates;
    int_T numSampTimes;
  } Sizes;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    time_T stepSize0;
    uint32_T clockTick1;
    time_T tStart;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[2];
  } Timing;
};

/* Block signals (default storage) */
extern B_mpc_p1_T mpc_p1_B;

/* Continuous states (default storage) */
extern X_mpc_p1_T mpc_p1_X;

/* Disabled states (default storage) */
extern XDis_mpc_p1_T mpc_p1_XDis;

/* Block states (default storage) */
extern DW_mpc_p1_T mpc_p1_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_mpc_p1_T mpc_p1_U;
extern const ConstB_mpc_p1_T mpc_p1_ConstB;/* constant block i/o */

/* Constant parameters (default storage) */
extern const ConstP_mpc_p1_T mpc_p1_ConstP;

/* Model entry point functions */
extern void mpc_p1_initialize(void);
extern void mpc_p1_step(void);
extern void mpc_p1_terminate(void);

/* Real-time Model object */
extern RT_MODEL_mpc_p1_T *const mpc_p1_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S2>/Constant' : Unused code path elimination
 * Block '<S2>/Floor' : Unused code path elimination
 * Block '<S2>/Floor1' : Unused code path elimination
 * Block '<S3>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S4>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S5>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S6>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S7>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S8>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S9>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S10>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S11>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S12>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S13>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S14>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S15>/Vector Dimension Check' : Unused code path elimination
 * Block '<S16>/Vector Dimension Check' : Unused code path elimination
 * Block '<S17>/Vector Dimension Check' : Unused code path elimination
 * Block '<S18>/Vector Dimension Check' : Unused code path elimination
 * Block '<S19>/Vector Dimension Check' : Unused code path elimination
 * Block '<S20>/Vector Dimension Check' : Unused code path elimination
 * Block '<S2>/Min' : Unused code path elimination
 * Block '<S2>/constant' : Unused code path elimination
 * Block '<S21>/Vector Dimension Check' : Unused code path elimination
 * Block '<S2>/umin_scale2' : Unused code path elimination
 * Block '<S2>/umin_scale3' : Unused code path elimination
 * Block '<S2>/umin_scale5' : Unused code path elimination
 * Block '<S2>/ym_zero' : Unused code path elimination
 * Block '<S1>/m_zero' : Unused code path elimination
 * Block '<S1>/p_zero' : Unused code path elimination
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<S2>/Reshape' : Reshape block reduction
 * Block '<S2>/Reshape1' : Reshape block reduction
 * Block '<S2>/Reshape2' : Reshape block reduction
 * Block '<S2>/Reshape3' : Reshape block reduction
 * Block '<S2>/Reshape4' : Reshape block reduction
 * Block '<S2>/Reshape5' : Reshape block reduction
 * Block '<S2>/ext.mv_scale' : Eliminated nontunable gain of 1
 * Block '<S2>/ext.mv_scale1' : Eliminated nontunable gain of 1
 * Block '<S2>/umin_scale1' : Eliminated nontunable gain of 1
 * Block '<S2>/umin_scale4' : Eliminated nontunable gain of 1
 * Block '<S2>/ymin_scale1' : Eliminated nontunable gain of 1
 * Block '<S2>/ymin_scale2' : Eliminated nontunable gain of 1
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
 * '<Root>' : 'mpc_p1'
 * '<S1>'   : 'mpc_p1/MPC Controller'
 * '<S2>'   : 'mpc_p1/MPC Controller/MPC'
 * '<S3>'   : 'mpc_p1/MPC Controller/MPC/MPC Matrix Signal Check'
 * '<S4>'   : 'mpc_p1/MPC Controller/MPC/MPC Matrix Signal Check1'
 * '<S5>'   : 'mpc_p1/MPC Controller/MPC/MPC Matrix Signal Check2'
 * '<S6>'   : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check'
 * '<S7>'   : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check1'
 * '<S8>'   : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check2'
 * '<S9>'   : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check3'
 * '<S10>'  : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check4'
 * '<S11>'  : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check5'
 * '<S12>'  : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check6'
 * '<S13>'  : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check7'
 * '<S14>'  : 'mpc_p1/MPC Controller/MPC/MPC Preview Signal Check8'
 * '<S15>'  : 'mpc_p1/MPC Controller/MPC/MPC Scalar Signal Check'
 * '<S16>'  : 'mpc_p1/MPC Controller/MPC/MPC Scalar Signal Check1'
 * '<S17>'  : 'mpc_p1/MPC Controller/MPC/MPC Scalar Signal Check2'
 * '<S18>'  : 'mpc_p1/MPC Controller/MPC/MPC Vector Signal Check'
 * '<S19>'  : 'mpc_p1/MPC Controller/MPC/MPC Vector Signal Check1'
 * '<S20>'  : 'mpc_p1/MPC Controller/MPC/MPC Vector Signal Check6'
 * '<S21>'  : 'mpc_p1/MPC Controller/MPC/moorx'
 * '<S22>'  : 'mpc_p1/MPC Controller/MPC/optimizer'
 * '<S23>'  : 'mpc_p1/MPC Controller/MPC/optimizer/optimizer'
 */
#endif                                 /* mpc_p1_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
