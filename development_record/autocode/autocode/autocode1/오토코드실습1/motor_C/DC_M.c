/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: DC_M.c
 *
 * Code generated for Simulink model 'DC_M'.
 *
 * Model version                  : 1.0
 * Simulink Coder version         : 8.11 (R2016b) 25-Aug-2016
 * C/C++ source code generated on : Mon Apr 30 17:46:13 2018
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Infineon->TriCore
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "DC_M.h"
#include "DC_M_private.h"

/* Continuous states */
X_DC_M_T DC_M_X;

/* External inputs (root inport signals with auto storage) */
ExtU_DC_M_T DC_M_U;

/* External outputs (root outports fed by signals with auto storage) */
ExtY_DC_M_T DC_M_Y;

/* Real-time model */
RT_MODEL_DC_M_T DC_M_M_;
RT_MODEL_DC_M_T *const DC_M_M = &DC_M_M_;

/*
 * This function updates continuous states using the ODE1 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE1_IntgData *id = (ODE1_IntgData *)rtsiGetSolverData(si);
  real_T *f0 = id->f[0];
  int_T i;
  int_T nXc = 1;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);
  rtsiSetdX(si, f0);
  DC_M_derivatives();
  rtsiSetT(si, tnew);
  for (i = 0; i < nXc; ++i) {
    x[i] += h * f0[i];
  }

  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

/* Model step function */
void DC_M_step(void)
{
  if (rtmIsMajorTimeStep(DC_M_M)) {
    /* set solver stop time */
    rtsiSetSolverStopTime(&DC_M_M->solverInfo,((DC_M_M->Timing.clockTick0+1)*
      DC_M_M->Timing.stepSize0));
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(DC_M_M)) {
    DC_M_M->Timing.t[0] = rtsiGetT(&DC_M_M->solverInfo);
  }

  /* Outport: '<Root>/Out1' incorporates:
   *  TransferFcn: '<S1>/Transfer Fcn'
   */
  DC_M_Y.Out1 = 13.154362416107382 * DC_M_X.TransferFcn_CSTATE;
  if (rtmIsMajorTimeStep(DC_M_M)) {
    rt_ertODEUpdateContinuousStates(&DC_M_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     */
    ++DC_M_M->Timing.clockTick0;
    DC_M_M->Timing.t[0] = rtsiGetSolverStopTime(&DC_M_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.01s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.01, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       */
      DC_M_M->Timing.clockTick1++;
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void DC_M_derivatives(void)
{
  XDot_DC_M_T *_rtXdot;
  _rtXdot = ((XDot_DC_M_T *) DC_M_M->derivs);

  /* Derivatives for TransferFcn: '<S1>/Transfer Fcn' incorporates:
   *  Derivatives for Inport: '<Root>/In1'
   */
  _rtXdot->TransferFcn_CSTATE = 0.0;
  _rtXdot->TransferFcn_CSTATE += -3.3557046979865772 * DC_M_X.TransferFcn_CSTATE;
  _rtXdot->TransferFcn_CSTATE += DC_M_U.In1;
}

/* Model initialize function */
void DC_M_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)DC_M_M, 0,
                sizeof(RT_MODEL_DC_M_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&DC_M_M->solverInfo, &DC_M_M->Timing.simTimeStep);
    rtsiSetTPtr(&DC_M_M->solverInfo, &rtmGetTPtr(DC_M_M));
    rtsiSetStepSizePtr(&DC_M_M->solverInfo, &DC_M_M->Timing.stepSize0);
    rtsiSetdXPtr(&DC_M_M->solverInfo, &DC_M_M->derivs);
    rtsiSetContStatesPtr(&DC_M_M->solverInfo, (real_T **) &DC_M_M->contStates);
    rtsiSetNumContStatesPtr(&DC_M_M->solverInfo, &DC_M_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&DC_M_M->solverInfo,
      &DC_M_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&DC_M_M->solverInfo,
      &DC_M_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&DC_M_M->solverInfo,
      &DC_M_M->periodicContStateRanges);
    rtsiSetErrorStatusPtr(&DC_M_M->solverInfo, (&rtmGetErrorStatus(DC_M_M)));
    rtsiSetRTModelPtr(&DC_M_M->solverInfo, DC_M_M);
  }

  rtsiSetSimTimeStep(&DC_M_M->solverInfo, MAJOR_TIME_STEP);
  DC_M_M->intgData.f[0] = DC_M_M->odeF[0];
  DC_M_M->contStates = ((X_DC_M_T *) &DC_M_X);
  rtsiSetSolverData(&DC_M_M->solverInfo, (void *)&DC_M_M->intgData);
  rtsiSetSolverName(&DC_M_M->solverInfo,"ode1");
  rtmSetTPtr(DC_M_M, &DC_M_M->Timing.tArray[0]);
  DC_M_M->Timing.stepSize0 = 0.01;

  /* states (continuous) */
  {
    (void) memset((void *)&DC_M_X, 0,
                  sizeof(X_DC_M_T));
  }

  /* external inputs */
  DC_M_U.In1 = 0.0;

  /* external outputs */
  DC_M_Y.Out1 = 0.0;

  /* InitializeConditions for TransferFcn: '<S1>/Transfer Fcn' */
  DC_M_X.TransferFcn_CSTATE = 0.0;
}

/* Model terminate function */
void DC_M_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
