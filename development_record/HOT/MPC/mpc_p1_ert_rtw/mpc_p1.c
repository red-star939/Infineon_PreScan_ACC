/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: mpc_p1.c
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

#include "mpc_p1.h"
#include <emmintrin.h>
#include "rtwtypes.h"
#include "mpc_p1_private.h"

/* Block signals (default storage) */
B_mpc_p1_T mpc_p1_B;

/* Continuous states */
X_mpc_p1_T mpc_p1_X;

/* Disabled State Vector */
XDis_mpc_p1_T mpc_p1_XDis;

/* Block states (default storage) */
DW_mpc_p1_T mpc_p1_DW;

/* External inputs (root inport signals with default storage) */
ExtU_mpc_p1_T mpc_p1_U;

/* Real-time model */
static RT_MODEL_mpc_p1_T mpc_p1_M_;
RT_MODEL_mpc_p1_T *const mpc_p1_M = &mpc_p1_M_;

/*
 * This function updates continuous states using the ODE3 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  /* Solver Matrices */
  static const real_T rt_ODE3_A[3] = {
    1.0/2.0, 3.0/4.0, 1.0
  };

  static const real_T rt_ODE3_B[3][3] = {
    { 1.0/2.0, 0.0, 0.0 },

    { 0.0, 3.0/4.0, 0.0 },

    { 2.0/9.0, 1.0/3.0, 4.0/9.0 }
  };

  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE3_IntgData *id = (ODE3_IntgData *)rtsiGetSolverData(si);
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T hB[3];
  int_T i;
  int_T nXc = 2;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  mpc_p1_derivatives();

  /* f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*)); */
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  mpc_p1_step();
  mpc_p1_derivatives();

  /* f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*)); */
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  mpc_p1_step();
  mpc_p1_derivatives();

  /* tnew = t + hA(3);
     ynew = y + f*hB(:,3); */
  for (i = 0; i <= 2; i++) {
    hB[i] = h * rt_ODE3_B[2][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1] + f2[i]*hB[2]);
  }

  rtsiSetT(si, tnew);
  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

/* Model step function */
void mpc_p1_step(void)
{
  real_T f[2];
  real_T y_innov;
  int32_T b_i;
  int8_T rseq[10];
  static const real_T c_a[9] = { 0.98006657784124163, -0.39733866159012243, 0.0,
    0.099334665397530608, 0.98006657784124163, 0.0, 0.0, 0.0, 1.0 };

  static const real_T d_a[3] = { 0.0049833555396895934, 0.099334665397530622,
    0.0 };

  static const real_T e_a[3] = { 0.043771994764178486, 0.031274278905285766,
    0.093117641172053775 };

  __m128d tmp;
  __m128d tmp_0;
  real_T b_Kr;
  real_T rtb_xest_idx_0;
  real_T rtb_xest_idx_1;
  real_T rtb_xest_idx_2;
  real_T xk;
  real_T xk_idx_0;
  real_T xk_idx_1;
  int32_T i;
  static const real_T b_Kx[6] = { 0.31406357390799966, 5.2291844785861041,
    11.41009056632409, -0.2304367308586544, 4.0986342110021008, 8.79409346143159
  };

  static const real_T b_Kr_0[20] = { -0.036822293643683231, -0.1458211859266263,
    -0.32265123497940335, -0.56026278476576841, -0.84918301262234475,
    -1.1778935808049926, -1.533289836266452, -1.9012032518192123,
    -2.2669662806031061, -2.6159971048925024, -0.0, -0.036822293643683231,
    -0.1458211859266263, -0.32265123497940335, -0.56026278476576841,
    -0.84918301262234475, -1.1778935808049926, -1.533289836266452,
    -1.9012032518192123, -2.2669662806031061 };

  static const real_T c_a_0[9] = { 0.98006657784124163, -0.39733866159012243,
    0.0, 0.099334665397530608, 0.98006657784124163, 0.0, 0.0, 0.0, 1.0 };

  static const real_T d_a_0[3] = { 0.0049833555396895934, 0.099334665397530622,
    0.0 };

  static const real_T e_a_0[3] = { 0.043771994764178486, 0.031274278905285766,
    0.093117641172053775 };

  if (rtmIsMajorTimeStep(mpc_p1_M)) {
    /* set solver stop time */
    rtsiSetSolverStopTime(&mpc_p1_M->solverInfo,((mpc_p1_M->Timing.clockTick0+1)*
      mpc_p1_M->Timing.stepSize0));
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(mpc_p1_M)) {
    mpc_p1_M->Timing.t[0] = rtsiGetT(&mpc_p1_M->solverInfo);
  }

  /* Step: '<Root>/Step' */
  mpc_p1_B.Step = !(mpc_p1_M->Timing.t[0] < 1.0);
  if (rtmIsMajorTimeStep(mpc_p1_M)) {
    /* MATLAB Function: '<S22>/optimizer' incorporates:
     *  StateSpace: '<Root>/State-Space'
     */
    mpc_p1_B.iAout = mpc_p1_DW.Memory_PreviousInput;
    for (b_i = 0; b_i < 10; b_i++) {
      rseq[b_i] = (int8_T)mpc_p1_B.Step;
    }

    xk_idx_0 = mpc_p1_DW.last_x_PreviousInput[0];
    xk_idx_1 = mpc_p1_DW.last_x_PreviousInput[1];
    xk = mpc_p1_DW.last_x_PreviousInput[2];
    y_innov = mpc_p1_X.StateSpace_CSTATE[0U] - ((0.0 *
      mpc_p1_DW.last_x_PreviousInput[1] + mpc_p1_DW.last_x_PreviousInput[0]) +
      mpc_p1_DW.last_x_PreviousInput[2]);
    tmp_0 = _mm_set1_pd(y_innov);
    tmp = _mm_add_pd(_mm_mul_pd(_mm_set_pd(0.048043181315884483,
      0.039792849083207522), tmp_0), _mm_loadu_pd
                     (&mpc_p1_DW.last_x_PreviousInput[0]));
    _mm_storeu_pd(&f[0], tmp);

    /* MATLAB Function: '<S22>/optimizer' incorporates:
     *  UnitDelay: '<S2>/last_mv'
     */
    rtb_xest_idx_0 = f[0];
    rtb_xest_idx_1 = f[1];
    rtb_xest_idx_2 = 0.093117641172053817 * y_innov +
      mpc_p1_DW.last_x_PreviousInput[2];
    for (b_i = 0; b_i < 2; b_i++) {
      b_Kr = 0.0;
      for (i = 0; i < 10; i++) {
        b_Kr += b_Kr_0[10 * b_i + i] * (real_T)rseq[i];
      }

      f[b_i] = (((b_Kx[3 * b_i + 1] * rtb_xest_idx_1 + b_Kx[3 * b_i] *
                  rtb_xest_idx_0) + b_Kx[3 * b_i + 2] * rtb_xest_idx_2) + b_Kr)
        + (-0.517874200031462 * (real_T)b_i + 2.7740067481040231) *
        mpc_p1_DW.last_mv_DSTATE;
    }

    mpc_p1_B.u = ((0.0 - 43.96070681128343 * f[0]) - f[1] * -53.634611049947381)
      + mpc_p1_DW.last_mv_DSTATE;
    for (i = 0; i <= 0; i += 2) {
      _mm_storeu_pd(&mpc_p1_B.xk1[i], _mm_add_pd(_mm_add_pd(_mm_add_pd
        (_mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&c_a[i + 3]), _mm_set1_pd(xk_idx_1)),
                    _mm_mul_pd(_mm_loadu_pd(&c_a[i]), _mm_set1_pd(xk_idx_0))),
         _mm_mul_pd(_mm_loadu_pd(&c_a[i + 6]), _mm_set1_pd(xk))), _mm_mul_pd
        (_mm_loadu_pd(&d_a[i]), _mm_set1_pd(mpc_p1_B.u))), _mm_mul_pd
        (_mm_loadu_pd(&e_a[i]), tmp_0)));
    }

    for (i = 2; i < 3; i++) {
      mpc_p1_B.xk1[i] = (((c_a_0[i + 3] * xk_idx_1 + c_a_0[i] * xk_idx_0) +
                          c_a_0[i + 6] * xk) + d_a_0[i] * mpc_p1_B.u) + e_a_0[i]
        * y_innov;
    }
  }

  if (rtmIsMajorTimeStep(mpc_p1_M)) {
    if (rtmIsMajorTimeStep(mpc_p1_M)) {
      /* Update for Memory: '<S2>/Memory' */
      mpc_p1_DW.Memory_PreviousInput = mpc_p1_B.iAout;

      /* Update for UnitDelay: '<S2>/last_mv' */
      mpc_p1_DW.last_mv_DSTATE = mpc_p1_B.u;

      /* Update for Memory: '<S2>/last_x' */
      mpc_p1_DW.last_x_PreviousInput[0] = mpc_p1_B.xk1[0];
      mpc_p1_DW.last_x_PreviousInput[1] = mpc_p1_B.xk1[1];
      mpc_p1_DW.last_x_PreviousInput[2] = mpc_p1_B.xk1[2];
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(mpc_p1_M)) {
    rt_ertODEUpdateContinuousStates(&mpc_p1_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     */
    ++mpc_p1_M->Timing.clockTick0;
    mpc_p1_M->Timing.t[0] = rtsiGetSolverStopTime(&mpc_p1_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.1s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.1, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       */
      mpc_p1_M->Timing.clockTick1++;
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void mpc_p1_derivatives(void)
{
  XDot_mpc_p1_T *_rtXdot;
  _rtXdot = ((XDot_mpc_p1_T *) mpc_p1_M->derivs);

  /* Derivatives for StateSpace: '<Root>/State-Space' */
  _rtXdot->StateSpace_CSTATE[0] = 0.0;
  _rtXdot->StateSpace_CSTATE[1] = 0.0;
  _rtXdot->StateSpace_CSTATE[mpc_p1_ConstP.StateSpace_A_ir[0U]] =
    mpc_p1_ConstP.StateSpace_A_pr[0U] * mpc_p1_X.StateSpace_CSTATE[0U];
  _rtXdot->StateSpace_CSTATE[mpc_p1_ConstP.StateSpace_A_ir[1U]] +=
    mpc_p1_ConstP.StateSpace_A_pr[1U] * mpc_p1_X.StateSpace_CSTATE[1U];
  _rtXdot->StateSpace_CSTATE[1U] += mpc_p1_B.u;
}

/* Model initialize function */
void mpc_p1_initialize(void)
{
  /* Registration code */
  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&mpc_p1_M->solverInfo, &mpc_p1_M->Timing.simTimeStep);
    rtsiSetTPtr(&mpc_p1_M->solverInfo, &rtmGetTPtr(mpc_p1_M));
    rtsiSetStepSizePtr(&mpc_p1_M->solverInfo, &mpc_p1_M->Timing.stepSize0);
    rtsiSetdXPtr(&mpc_p1_M->solverInfo, &mpc_p1_M->derivs);
    rtsiSetContStatesPtr(&mpc_p1_M->solverInfo, (real_T **)
                         &mpc_p1_M->contStates);
    rtsiSetNumContStatesPtr(&mpc_p1_M->solverInfo,
      &mpc_p1_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&mpc_p1_M->solverInfo,
      &mpc_p1_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&mpc_p1_M->solverInfo,
      &mpc_p1_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&mpc_p1_M->solverInfo,
      &mpc_p1_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&mpc_p1_M->solverInfo, (boolean_T**)
      &mpc_p1_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&mpc_p1_M->solverInfo, (&rtmGetErrorStatus(mpc_p1_M)));
    rtsiSetRTModelPtr(&mpc_p1_M->solverInfo, mpc_p1_M);
  }

  rtsiSetSimTimeStep(&mpc_p1_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&mpc_p1_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&mpc_p1_M->solverInfo, false);
  mpc_p1_M->intgData.y = mpc_p1_M->odeY;
  mpc_p1_M->intgData.f[0] = mpc_p1_M->odeF[0];
  mpc_p1_M->intgData.f[1] = mpc_p1_M->odeF[1];
  mpc_p1_M->intgData.f[2] = mpc_p1_M->odeF[2];
  mpc_p1_M->contStates = ((X_mpc_p1_T *) &mpc_p1_X);
  mpc_p1_M->contStateDisabled = ((XDis_mpc_p1_T *) &mpc_p1_XDis);
  mpc_p1_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&mpc_p1_M->solverInfo, (void *)&mpc_p1_M->intgData);
  rtsiSetSolverName(&mpc_p1_M->solverInfo,"ode3");
  rtmSetTPtr(mpc_p1_M, &mpc_p1_M->Timing.tArray[0]);
  mpc_p1_M->Timing.stepSize0 = 0.1;

  /* InitializeConditions for StateSpace: '<Root>/State-Space' */
  mpc_p1_X.StateSpace_CSTATE[0] = 0.0;
  mpc_p1_X.StateSpace_CSTATE[1] = 0.0;
}

/* Model terminate function */
void mpc_p1_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
