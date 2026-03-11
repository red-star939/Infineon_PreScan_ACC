/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MPC_sub_private.h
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

#ifndef RTW_HEADER_MPC_sub_private_h_
#define RTW_HEADER_MPC_sub_private_h_
#include "rtwtypes.h"
#include "MPC_sub.h"

extern real_T rt_hypotd_snf(real_T u0, real_T u1);
extern real_T rt_roundd_snf(real_T u);
extern void MPC_sub_DataTypeConversion_L0(real_T rtu_u, real_T *rty_y);
extern void MPC_sub_DataTypeConversion_dmin(real_T rtu_u, real_T *rty_y);

#endif                                 /* RTW_HEADER_MPC_sub_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
