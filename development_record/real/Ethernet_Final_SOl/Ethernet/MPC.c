/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MPC.c
 *
 * Code generated for Simulink model 'MPC'.
 *
 * Model version                  : 1.2
 * Simulink Coder version         : 24.1 (R2024a) 19-Nov-2023
 * C/C++ source code generated on : Tue Nov 25 14:46:56 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Infineon->TriCore
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "MPC.h"
#include "rtwtypes.h"
#include "MPC_private.h"

/* Block signals (default storage) */
B_MPC_T MPC_B;

/* Continuous states */
X_MPC_T MPC_X;

/* Disabled State Vector */
XDis_MPC_T MPC_XDis;

/* Block states (default storage) */
DW_MPC_T MPC_DW;

/* External inputs (root inport signals with default storage) */
ExtU_MPC_T MPC_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_MPC_T MPC_Y;

/* Real-time model */
static RT_MODEL_MPC_T MPC_M_;
RT_MODEL_MPC_T *const MPC_M = &MPC_M_;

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
  MPC_derivatives();

  /* f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*)); */
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  MPC_step();
  MPC_derivatives();

  /* f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*)); */
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  MPC_step();
  MPC_derivatives();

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
void MPC_step(void)
{
  real_T rseq[10];
  real_T f[2];
  real_T b_Kr;
  real_T rtb_xest_idx_0;
  real_T rtb_xest_idx_1;
  real_T rtb_xest_idx_2;
  real_T xk;
  real_T xk_idx_0;
  real_T xk_idx_1;
  real_T y_innov;
  int32_T b_i;
  int32_T i;
  static const real_T b_Kx[6] = { 0.080607800892037645, 1.3421265511073843,
    2.9285227098631794, -0.059144070380819674, 1.0519586410442237,
    2.2570988604132167 };

  static const real_T b_Kr_0[20] = { -0.0094508384957997186,
    -0.03742657887621683, -0.082811916654837975, -0.14379748163614497,
    -0.21795197179541223, -0.30231908161801541, -0.393535360671138,
    -0.48796430375854594, -0.581841326907106, -0.67142384944996247, -0.0,
    -0.0094508384957997186, -0.03742657887621683, -0.082811916654837975,
    -0.14379748163614497, -0.21795197179541223, -0.30231908161801541,
    -0.393535360671138, -0.48796430375854594, -0.581841326907106 };

  static const real_T c_a[9] = { 0.98006657784124163, -0.39733866159012243, 0.0,
    0.099334665397530608, 0.98006657784124163, 0.0, 0.0, 0.0, 1.0 };

  static const real_T d_a[3] = { 0.0049833555396895934, 0.099334665397530622,
    0.0 };

  static const real_T e_a[3] = { 0.043771994764178486, 0.031274278905285766,
    0.093117641172053775 };

  if (rtmIsMajorTimeStep(MPC_M)) {
    /* set solver stop time */
    rtsiSetSolverStopTime(&MPC_M->solverInfo,((MPC_M->Timing.clockTick0+1)*
      MPC_M->Timing.stepSize0));
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(MPC_M)) {
    MPC_M->Timing.t[0] = rtsiGetT(&MPC_M->solverInfo);
  }

  if (rtmIsMajorTimeStep(MPC_M)) {
    /* MATLAB Function: '<S22>/optimizer' incorporates:
     *  Inport: '<Root>/Input'
     *  Memory: '<S2>/Memory'
     *  Memory: '<S2>/last_x'
     *  StateSpace: '<Root>/State-Space'
     *  UnitDelay: '<S2>/last_mv'
     */
    MPC_B.iAout = MPC_DW.Memory_PreviousInput;
    for (b_i = 0; b_i < 10; b_i++) {
      rseq[b_i] = MPC_U.Input;
    }

    xk_idx_0 = MPC_DW.last_x_PreviousInput[0];
    xk_idx_1 = MPC_DW.last_x_PreviousInput[1];
    xk = MPC_DW.last_x_PreviousInput[2];
    y_innov = MPC_X.StateSpace_CSTATE[0U] - ((0.0 * MPC_DW.last_x_PreviousInput
      [1] + MPC_DW.last_x_PreviousInput[0]) + MPC_DW.last_x_PreviousInput[2]);
    rtb_xest_idx_0 = 0.039792849083207522 * y_innov +
      MPC_DW.last_x_PreviousInput[0];
    rtb_xest_idx_1 = 0.048043181315884483 * y_innov +
      MPC_DW.last_x_PreviousInput[1];
    rtb_xest_idx_2 = 0.093117641172053817 * y_innov +
      MPC_DW.last_x_PreviousInput[2];
    for (b_i = 0; b_i < 2; b_i++) {
      b_Kr = 0.0;
      for (i = 0; i < 10; i++) {
        b_Kr += b_Kr_0[10 * b_i + i] * rseq[i];
      }

      f[b_i] = (((b_Kx[3 * b_i + 1] * rtb_xest_idx_1 + b_Kx[3 * b_i] *
                  rtb_xest_idx_0) + b_Kx[3 * b_i + 2] * rtb_xest_idx_2) + b_Kr)
        + (-0.13291799454427633 * (real_T)b_i + 0.71197872724278555) *
        MPC_DW.last_mv_DSTATE;
    }

    MPC_B.u = ((0.0 - 55.492067450600594 * f[0]) - f[1] * -67.008130291168655) +
      MPC_DW.last_mv_DSTATE;
    for (i = 0; i < 3; i++) {
      MPC_B.xk1[i] = (((c_a[i + 3] * xk_idx_1 + c_a[i] * xk_idx_0) + c_a[i + 6] *
                       xk) + d_a[i] * MPC_B.u) + e_a[i] * y_innov;
    }

    /* End of MATLAB Function: '<S22>/optimizer' */
  }

  /* Outport: '<Root>/Output' incorporates:
   *  StateSpace: '<Root>/State-Space'
   */
  MPC_Y.Output = MPC_X.StateSpace_CSTATE[0U];
  if (rtmIsMajorTimeStep(MPC_M)) {
    if (rtmIsMajorTimeStep(MPC_M)) {
      /* Update for Memory: '<S2>/Memory' */
      MPC_DW.Memory_PreviousInput = MPC_B.iAout;

      /* Update for UnitDelay: '<S2>/last_mv' */
      MPC_DW.last_mv_DSTATE = MPC_B.u;

      /* Update for Memory: '<S2>/last_x' */
      MPC_DW.last_x_PreviousInput[0] = MPC_B.xk1[0];
      MPC_DW.last_x_PreviousInput[1] = MPC_B.xk1[1];
      MPC_DW.last_x_PreviousInput[2] = MPC_B.xk1[2];
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(MPC_M)) {
    rt_ertODEUpdateContinuousStates(&MPC_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     */
    ++MPC_M->Timing.clockTick0;
    MPC_M->Timing.t[0] = rtsiGetSolverStopTime(&MPC_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.1s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.1, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       */
      MPC_M->Timing.clockTick1++;
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void MPC_derivatives(void)
{
  XDot_MPC_T *_rtXdot;
  _rtXdot = ((XDot_MPC_T *) MPC_M->derivs);

  /* Derivatives for StateSpace: '<Root>/State-Space' */
  _rtXdot->StateSpace_CSTATE[0] = 0.0;
  _rtXdot->StateSpace_CSTATE[1] = 0.0;
  _rtXdot->StateSpace_CSTATE[MPC_ConstP.StateSpace_A_ir[0U]] =
    MPC_ConstP.StateSpace_A_pr[0U] * MPC_X.StateSpace_CSTATE[0U];
  _rtXdot->StateSpace_CSTATE[MPC_ConstP.StateSpace_A_ir[1U]] +=
    MPC_ConstP.StateSpace_A_pr[1U] * MPC_X.StateSpace_CSTATE[1U];
  _rtXdot->StateSpace_CSTATE[1U] += MPC_B.u;
}

/* Model initialize function */
void MPC_initialize(void)
{
  /* Registration code */
  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&MPC_M->solverInfo, &MPC_M->Timing.simTimeStep);
    rtsiSetTPtr(&MPC_M->solverInfo, &rtmGetTPtr(MPC_M));
    rtsiSetStepSizePtr(&MPC_M->solverInfo, &MPC_M->Timing.stepSize0);
    rtsiSetdXPtr(&MPC_M->solverInfo, &MPC_M->derivs);
    rtsiSetContStatesPtr(&MPC_M->solverInfo, (real_T **) &MPC_M->contStates);
    rtsiSetNumContStatesPtr(&MPC_M->solverInfo, &MPC_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&MPC_M->solverInfo,
      &MPC_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&MPC_M->solverInfo,
      &MPC_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&MPC_M->solverInfo,
      &MPC_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&MPC_M->solverInfo, (boolean_T**)
      &MPC_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&MPC_M->solverInfo, (&rtmGetErrorStatus(MPC_M)));
    rtsiSetRTModelPtr(&MPC_M->solverInfo, MPC_M);
  }

  rtsiSetSimTimeStep(&MPC_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&MPC_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&MPC_M->solverInfo, false);
  MPC_M->intgData.y = MPC_M->odeY;
  MPC_M->intgData.f[0] = MPC_M->odeF[0];
  MPC_M->intgData.f[1] = MPC_M->odeF[1];
  MPC_M->intgData.f[2] = MPC_M->odeF[2];
  MPC_M->contStates = ((X_MPC_T *) &MPC_X);
  MPC_M->contStateDisabled = ((XDis_MPC_T *) &MPC_XDis);
  MPC_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&MPC_M->solverInfo, (void *)&MPC_M->intgData);
  rtsiSetSolverName(&MPC_M->solverInfo,"ode3");
  rtmSetTPtr(MPC_M, &MPC_M->Timing.tArray[0]);
  MPC_M->Timing.stepSize0 = 0.1;

  /* InitializeConditions for StateSpace: '<Root>/State-Space' */
  MPC_X.StateSpace_CSTATE[0] = 0.0;
  MPC_X.StateSpace_CSTATE[1] = 0.0;
}

/* Model terminate function */
void MPC_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
