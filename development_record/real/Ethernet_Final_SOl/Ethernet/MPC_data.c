/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MPC_data.c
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

/* Invariant block signals (default storage) */
const ConstB_MPC_T MPC_ConstB = {
  0.0,                                 /* '<S2>/Math Function' */
  0.0,                                 /* '<S2>/Math Function1' */
  0.0                                  /* '<S2>/Math Function2' */
};

/* Constant parameters (default storage) */
const ConstP_MPC_T MPC_ConstP = {
  /* Computed Parameter: StateSpace_A_pr
   * Referenced by: '<Root>/State-Space'
   */
  { -4.0, 1.0 },

  /* Computed Parameter: StateSpace_A_ir
   * Referenced by: '<Root>/State-Space'
   */
  { 1U, 0U }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
