/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MPC_sub.c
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

#include "MPC_sub.h"
#include "MPC_sub_private.h"

/* Named constants for MATLAB Function: '<S34>/optimizer' */
#define MPC_sub_RMDscale               (0.02)
#define MPC_sub_RMVscale               (0.2)

/* Block states (default storage) */
DW_MPC_sub_T MPC_sub_DW;

/* External inputs (root inport signals with default storage) */
ExtU_MPC_sub_T MPC_sub_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_MPC_sub_T MPC_sub_Y;

/* Real-time model */
static RT_MODEL_MPC_sub_T MPC_sub_M_;
RT_MODEL_MPC_sub_T *const MPC_sub_M = &MPC_sub_M_;

/* Forward declaration for local functions */
static void MPC_sub_Unconstrained(const real_T b_Hinv[25], const real_T f[5],
  real_T x[5], int16_T n);
static real_T MPC_sub_norm(const real_T x[5]);
static void MPC_sub_abs(const real_T x[5], real_T y[5]);
static real_T MPC_sub_maximum(const real_T x[5]);
static void MPC_sub_abs_a(const real_T x[128], real_T y[128]);
static void MPC_sub_maximum2(const real_T x[128], real_T y, real_T ex[128]);
static real_T MPC_sub_xnrm2(int32_T n, const real_T x[25], int32_T ix0);
static void MPC_sub_xgemv(int32_T b_m, int32_T n, const real_T b_A[25], int32_T
  ia0, const real_T x[25], int32_T ix0, real_T y[5]);
static void MPC_sub_xgerc(int32_T b_m, int32_T n, real_T alpha1, int32_T ix0,
  const real_T y[5], real_T b_A[25], int32_T ia0);
static void MPC_sub_qr(const real_T b_A[25], real_T Q[25], real_T R[25]);
static real_T MPC_sub_KWIKfactor(const real_T b_Ac[640], const int16_T iC[128],
  int16_T nA, const real_T b_Linv[25], real_T RLinv[25], real_T D[25], real_T
  b_H[25], int16_T n);
static real_T MPC_sub_mtimes(const real_T b_A[5], const real_T B[5]);
static void MPC_sub_DropConstraint(int16_T kDrop, int16_T iA[128], int16_T *nA,
  int16_T iC[128]);
static void MPC_sub_qpkwik(const real_T b_Linv[25], const real_T b_Hinv[25],
  const real_T f[5], const real_T b_Ac[640], const real_T b[128], int16_T iA[128],
  int16_T maxiter, real_T FeasTol, real_T x[5], real_T lambda[128], real_T
  *status);

/*
 * Output and update for atomic system:
 *    '<S1>/DataTypeConversion_L0'
 *    '<S1>/DataTypeConversion_amax'
 *    '<S1>/DataTypeConversion_amin'
 *    '<S1>/DataTypeConversion_atrack'
 */
void MPC_sub_DataTypeConversion_L0(real_T rtu_u, real_T *rty_y)
{
  *rty_y = rtu_u;
}

/*
 * Output and update for atomic system:
 *    '<S1>/DataTypeConversion_dmin'
 *    '<S1>/DataTypeConversion_reldist'
 *    '<S1>/DataTypeConversion_vego'
 *    '<S1>/DataTypeConversion_vlead'
 *    '<S1>/DataTypeConversion_vset'
 */
void MPC_sub_DataTypeConversion_dmin(real_T rtu_u, real_T *rty_y)
{
  *rty_y = rtu_u;
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_Unconstrained(const real_T b_Hinv[25], const real_T f[5],
  real_T x[5], int16_T n)
{
  int32_T i;
  int32_T i_0;
  for (i = 1; i - 1 < n; i++) {
    real_T b_Hinv_0;
    b_Hinv_0 = 0.0;
    for (i_0 = 0; i_0 < 5; i_0++) {
      b_Hinv_0 += -b_Hinv[(5 * i_0 + (int16_T)i) - 1] * f[i_0];
    }

    x[(int16_T)i - 1] = b_Hinv_0;
  }
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static real_T MPC_sub_norm(const real_T x[5])
{
  real_T scale;
  real_T y;
  int32_T k;
  y = 0.0;
  scale = 3.3121686421112381E-170;
  for (k = 0; k < 5; k++) {
    real_T absxk;
    absxk = fabs(x[k]);
    if (absxk > scale) {
      real_T t;
      t = scale / absxk;
      y = y * t * t + 1.0;
      scale = absxk;
    } else {
      real_T t;
      t = absxk / scale;
      y += t * t;
    }
  }

  return scale * sqrt(y);
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_abs(const real_T x[5], real_T y[5])
{
  int32_T k;
  for (k = 0; k < 5; k++) {
    y[k] = fabs(x[k]);
  }
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static real_T MPC_sub_maximum(const real_T x[5])
{
  real_T ex;
  int32_T idx;
  if (!rtIsNaN(x[0])) {
    idx = 1;
  } else {
    int32_T k;
    boolean_T exitg1;
    idx = 0;
    k = 2;
    exitg1 = false;
    while ((!exitg1) && (k < 6)) {
      if (!rtIsNaN(x[k - 1])) {
        idx = k;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }

  if (idx == 0) {
    ex = x[0];
  } else {
    ex = x[idx - 1];
    while (idx + 1 <= 5) {
      if (ex < x[idx]) {
        ex = x[idx];
      }

      idx++;
    }
  }

  return ex;
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_abs_a(const real_T x[128], real_T y[128])
{
  int32_T k;
  for (k = 0; k < 128; k++) {
    y[k] = fabs(x[k]);
  }
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_maximum2(const real_T x[128], real_T y, real_T ex[128])
{
  int32_T k;
  for (k = 0; k < 128; k++) {
    ex[k] = fmax(x[k], y);
  }
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static real_T MPC_sub_xnrm2(int32_T n, const real_T x[25], int32_T ix0)
{
  real_T y;
  int32_T k;
  y = 0.0;
  if (n >= 1) {
    if (n == 1) {
      y = fabs(x[ix0 - 1]);
    } else {
      real_T scale;
      int32_T kend;
      scale = 3.3121686421112381E-170;
      kend = (ix0 + n) - 1;
      for (k = ix0; k <= kend; k++) {
        real_T absxk;
        absxk = fabs(x[k - 1]);
        if (absxk > scale) {
          real_T t;
          t = scale / absxk;
          y = y * t * t + 1.0;
          scale = absxk;
        } else {
          real_T t;
          t = absxk / scale;
          y += t * t;
        }
      }

      y = scale * sqrt(y);
    }
  }

  return y;
}

real_T rt_hypotd_snf(real_T u0, real_T u1)
{
  real_T a;
  real_T y;
  a = fabs(u0);
  y = fabs(u1);
  if (a < y) {
    a /= y;
    y *= sqrt(a * a + 1.0);
  } else if (a > y) {
    y /= a;
    y = sqrt(y * y + 1.0) * a;
  } else if (!rtIsNaN(y)) {
    y = a * 1.4142135623730951;
  }

  return y;
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_xgemv(int32_T b_m, int32_T n, const real_T b_A[25], int32_T
  ia0, const real_T x[25], int32_T ix0, real_T y[5])
{
  int32_T b_iy;
  int32_T ia;
  int32_T iac;
  if ((b_m != 0) && (n != 0)) {
    int32_T b;
    for (b_iy = 0; b_iy < n; b_iy++) {
      y[b_iy] = 0.0;
    }

    b_iy = 0;
    b = (n - 1) * 5 + ia0;
    for (iac = ia0; iac <= b; iac += 5) {
      real_T c;
      int32_T d;
      int32_T ix;
      ix = ix0;
      c = 0.0;
      d = (iac + b_m) - 1;
      for (ia = iac; ia <= d; ia++) {
        c += b_A[ia - 1] * x[ix - 1];
        ix++;
      }

      y[b_iy] += c;
      b_iy++;
    }
  }
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_xgerc(int32_T b_m, int32_T n, real_T alpha1, int32_T ix0,
  const real_T y[5], real_T b_A[25], int32_T ia0)
{
  int32_T j;
  if (!(alpha1 == 0.0)) {
    int32_T jA;
    int32_T jy;
    jA = ia0 - 1;
    jy = 0;
    for (j = 0; j < n; j++) {
      if (y[jy] != 0.0) {
        real_T temp;
        int32_T b;
        int32_T ijA;
        int32_T ix;
        temp = y[jy] * alpha1;
        ix = ix0;
        ijA = jA;
        b = b_m + jA;
        while (ijA + 1 <= b) {
          b_A[ijA] += b_A[ix - 1] * temp;
          ix++;
          ijA++;
        }
      }

      jy++;
      jA += 5;
    }
  }
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_qr(const real_T b_A[25], real_T Q[25], real_T R[25])
{
  real_T c_A[25];
  real_T tau[5];
  real_T work[5];
  int32_T b_coltop;
  int32_T b_ia;
  int32_T c_lastc;
  int32_T d_i;
  int32_T exitg1;
  int32_T i;
  int32_T knt;
  boolean_T exitg2;
  memcpy(&c_A[0], &b_A[0], 25U * sizeof(real_T));
  for (i = 0; i < 5; i++) {
    tau[i] = 0.0;
    work[i] = 0.0;
  }

  for (d_i = 0; d_i < 5; d_i++) {
    i = d_i * 5 + d_i;
    if (d_i + 1 < 5) {
      real_T atmp;
      real_T beta1;
      atmp = c_A[i];
      tau[d_i] = 0.0;
      beta1 = MPC_sub_xnrm2(4 - d_i, c_A, i + 2);
      if (beta1 != 0.0) {
        beta1 = rt_hypotd_snf(c_A[i], beta1);
        if (c_A[i] >= 0.0) {
          beta1 = -beta1;
        }

        if (fabs(beta1) < 1.0020841800044864E-292) {
          knt = 0;
          c_lastc = (i - d_i) + 5;
          do {
            knt++;
            for (b_coltop = i + 1; b_coltop < c_lastc; b_coltop++) {
              c_A[b_coltop] *= 9.9792015476736E+291;
            }

            beta1 *= 9.9792015476736E+291;
            atmp *= 9.9792015476736E+291;
          } while ((fabs(beta1) < 1.0020841800044864E-292) && (knt < 20));

          beta1 = rt_hypotd_snf(atmp, MPC_sub_xnrm2(4 - d_i, c_A, i + 2));
          if (atmp >= 0.0) {
            beta1 = -beta1;
          }

          tau[d_i] = (beta1 - atmp) / beta1;
          atmp = 1.0 / (atmp - beta1);
          for (b_coltop = i + 1; b_coltop < c_lastc; b_coltop++) {
            c_A[b_coltop] *= atmp;
          }

          for (c_lastc = 0; c_lastc < knt; c_lastc++) {
            beta1 *= 1.0020841800044864E-292;
          }

          atmp = beta1;
        } else {
          tau[d_i] = (beta1 - c_A[i]) / beta1;
          atmp = 1.0 / (c_A[i] - beta1);
          knt = (i - d_i) + 5;
          for (c_lastc = i + 1; c_lastc < knt; c_lastc++) {
            c_A[c_lastc] *= atmp;
          }

          atmp = beta1;
        }
      }

      c_A[i] = atmp;
      beta1 = c_A[i];
      c_A[i] = 1.0;
      if (tau[d_i] != 0.0) {
        knt = 5 - d_i;
        c_lastc = (i - d_i) + 4;
        while ((knt > 0) && (c_A[c_lastc] == 0.0)) {
          knt--;
          c_lastc--;
        }

        c_lastc = 4 - d_i;
        exitg2 = false;
        while ((!exitg2) && (c_lastc > 0)) {
          b_coltop = ((c_lastc - 1) * 5 + i) + 5;
          b_ia = b_coltop;
          do {
            exitg1 = 0;
            if (b_ia + 1 <= b_coltop + knt) {
              if (c_A[b_ia] != 0.0) {
                exitg1 = 1;
              } else {
                b_ia++;
              }
            } else {
              c_lastc--;
              exitg1 = 2;
            }
          } while (exitg1 == 0);

          if (exitg1 == 1) {
            exitg2 = true;
          }
        }
      } else {
        knt = 0;
        c_lastc = 0;
      }

      if (knt > 0) {
        MPC_sub_xgemv(knt, c_lastc, c_A, i + 6, c_A, i + 1, work);
        MPC_sub_xgerc(knt, c_lastc, -tau[d_i], i + 1, work, c_A, i + 6);
      }

      c_A[i] = beta1;
    } else {
      tau[4] = 0.0;
    }
  }

  for (d_i = 0; d_i < 5; d_i++) {
    for (i = 0; i <= d_i; i++) {
      R[i + 5 * d_i] = c_A[5 * d_i + i];
    }

    for (i = d_i + 1; i + 1 < 6; i++) {
      R[i + 5 * d_i] = 0.0;
    }

    work[d_i] = 0.0;
  }

  for (d_i = 4; d_i >= 0; d_i--) {
    i = (d_i * 5 + d_i) + 6;
    if (d_i + 1 < 5) {
      c_A[i - 6] = 1.0;
      if (tau[d_i] != 0.0) {
        knt = 5 - d_i;
        c_lastc = i - d_i;
        while ((knt > 0) && (c_A[c_lastc - 2] == 0.0)) {
          knt--;
          c_lastc--;
        }

        c_lastc = 4 - d_i;
        exitg2 = false;
        while ((!exitg2) && (c_lastc > 0)) {
          b_coltop = (c_lastc - 1) * 5 + i;
          b_ia = b_coltop;
          do {
            exitg1 = 0;
            if (b_ia <= (b_coltop + knt) - 1) {
              if (c_A[b_ia - 1] != 0.0) {
                exitg1 = 1;
              } else {
                b_ia++;
              }
            } else {
              c_lastc--;
              exitg1 = 2;
            }
          } while (exitg1 == 0);

          if (exitg1 == 1) {
            exitg2 = true;
          }
        }
      } else {
        knt = 0;
        c_lastc = 0;
      }

      if (knt > 0) {
        MPC_sub_xgemv(knt, c_lastc, c_A, i, c_A, i - 5, work);
        MPC_sub_xgerc(knt, c_lastc, -tau[d_i], i - 5, work, c_A, i);
      }

      knt = (i - d_i) - 1;
      for (c_lastc = i - 5; c_lastc < knt; c_lastc++) {
        c_A[c_lastc] *= -tau[d_i];
      }
    }

    c_A[i - 6] = 1.0 - tau[d_i];
    for (knt = 0; knt < d_i; knt++) {
      c_A[(i - knt) - 7] = 0.0;
    }
  }

  for (d_i = 0; d_i < 5; d_i++) {
    for (i = 0; i < 5; i++) {
      Q[i + 5 * d_i] = c_A[5 * d_i + i];
    }
  }
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static real_T MPC_sub_KWIKfactor(const real_T b_Ac[640], const int16_T iC[128],
  int16_T nA, const real_T b_Linv[25], real_T RLinv[25], real_T D[25], real_T
  b_H[25], int16_T n)
{
  real_T QQ[25];
  real_T RR[25];
  real_T TL[25];
  real_T Status;
  int32_T b_i;
  int32_T c_i;
  int32_T e_i;
  int32_T i;
  int16_T b_j;
  int16_T c_k;
  Status = 1.0;
  memset(&RLinv[0], 0, 25U * sizeof(real_T));
  for (i = 1; i - 1 < nA; i++) {
    int32_T iC_0;
    iC_0 = iC[(int16_T)i - 1];
    for (b_i = 0; b_i < 5; b_i++) {
      c_i = ((int16_T)i - 1) * 5 + b_i;
      RLinv[c_i] = 0.0;
      for (e_i = 0; e_i < 5; e_i++) {
        RLinv[c_i] += b_Ac[((e_i << 7) + iC_0) - 1] * b_Linv[5 * e_i + b_i];
      }
    }
  }

  MPC_sub_qr(RLinv, QQ, RR);
  b_i = 1;
  int32_T exitg1;
  do {
    exitg1 = 0;
    if (b_i - 1 <= nA - 1) {
      if (fabs(RR[(((int16_T)b_i - 1) * 5 + (int16_T)b_i) - 1]) < 1.0E-12) {
        Status = -2.0;
        exitg1 = 1;
      } else {
        b_i++;
      }
    } else {
      for (c_i = 1; c_i - 1 < n; c_i++) {
        for (e_i = 1; e_i - 1 < n; e_i++) {
          real_T b_Linv_0;
          b_Linv_0 = 0.0;
          for (b_i = 0; b_i < 5; b_i++) {
            b_Linv_0 += b_Linv[((int16_T)c_i - 1) * 5 + b_i] * QQ[((int16_T)e_i
              - 1) * 5 + b_i];
          }

          TL[((int16_T)c_i + 5 * ((int16_T)e_i - 1)) - 1] = b_Linv_0;
        }
      }

      memset(&RLinv[0], 0, 25U * sizeof(real_T));
      for (b_j = nA; b_j > 0; b_j--) {
        b_i = (b_j - 1) * 5;
        c_i = (b_j + b_i) - 1;
        RLinv[c_i] = 1.0;
        for (c_k = b_j; c_k <= nA; c_k++) {
          e_i = ((c_k - 1) * 5 + b_j) - 1;
          RLinv[e_i] /= RR[c_i];
        }

        if (b_j > 1) {
          for (i = 1; i - 1 <= b_j - 2; i++) {
            for (c_k = b_j; c_k <= nA; c_k++) {
              c_i = (c_k - 1) * 5;
              e_i = (c_i + (int16_T)i) - 1;
              RLinv[e_i] -= RR[(b_i + (int16_T)i) - 1] * RLinv[(c_i + b_j) - 1];
            }
          }
        }
      }

      for (e_i = 1; e_i - 1 < n; e_i++) {
        for (b_j = (int16_T)e_i; b_j <= n; b_j++) {
          b_i = ((b_j - 1) * 5 + (int16_T)e_i) - 1;
          b_H[b_i] = 0.0;
          c_i = nA + 1;
          if (nA + 1 > 32767) {
            c_i = 32767;
          }

          for (c_k = (int16_T)c_i; c_k <= n; c_k++) {
            c_i = (c_k - 1) * 5;
            b_H[b_i] -= TL[(c_i + (int16_T)e_i) - 1] * TL[(c_i + b_j) - 1];
          }

          b_H[(b_j + 5 * ((int16_T)e_i - 1)) - 1] = b_H[b_i];
        }
      }

      for (e_i = 1; e_i - 1 < nA; e_i++) {
        for (i = 1; i - 1 < n; i++) {
          b_i = (((int16_T)e_i - 1) * 5 + (int16_T)i) - 1;
          D[b_i] = 0.0;
          for (b_j = (int16_T)e_i; b_j <= nA; b_j++) {
            c_i = (b_j - 1) * 5;
            D[b_i] += TL[(c_i + (int16_T)i) - 1] * RLinv[(c_i + (int16_T)e_i) -
              1];
          }
        }
      }

      exitg1 = 1;
    }
  } while (exitg1 == 0);

  return Status;
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static real_T MPC_sub_mtimes(const real_T b_A[5], const real_T B[5])
{
  real_T b_C;
  int32_T k;
  b_C = 0.0;
  for (k = 0; k < 5; k++) {
    b_C += b_A[k] * B[k];
  }

  return b_C;
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_DropConstraint(int16_T kDrop, int16_T iA[128], int16_T *nA,
  int16_T iC[128])
{
  int32_T tmp;
  int16_T i;
  iA[iC[kDrop - 1] - 1] = 0;
  if (kDrop < *nA) {
    tmp = *nA - 1;
    if (*nA - 1 < -32768) {
      tmp = -32768;
    }

    for (i = kDrop; i <= (int16_T)tmp; i++) {
      iC[i - 1] = iC[i];
    }
  }

  iC[*nA - 1] = 0;
  tmp = *nA - 1;
  if (*nA - 1 < -32768) {
    tmp = -32768;
  }

  *nA = (int16_T)tmp;
}

/* Function for MATLAB Function: '<S34>/optimizer' */
static void MPC_sub_qpkwik(const real_T b_Linv[25], const real_T b_Hinv[25],
  const real_T f[5], const real_T b_Ac[640], const real_T b[128], int16_T iA[128],
  int16_T maxiter, real_T FeasTol, real_T x[5], real_T lambda[128], real_T
  *status)
{
  real_T cTol[128];
  real_T tmp_2[128];
  real_T D[25];
  real_T RLinv[25];
  real_T U[25];
  real_T b_H[25];
  real_T Opt[10];
  real_T Rhs[10];
  real_T b_Ac_0[5];
  real_T r[5];
  real_T z[5];
  real_T Xnorm0;
  real_T rMin;
  int32_T b_k;
  int32_T c_k;
  int32_T ct;
  int32_T i;
  int16_T iC[128];
  int16_T kDrop;
  int16_T kNext;
  int16_T nA;
  boolean_T ColdReset;
  boolean_T DualFeasible;
  boolean_T cTolComputed;
  boolean_T guard1 = false;
  *status = 1.0;
  memset(&lambda[0], 0, sizeof(real_T) << 7U);
  for (i = 0; i < 5; i++) {
    x[i] = 0.0;
    r[i] = 0.0;
  }

  rMin = 0.0;
  cTolComputed = false;
  for (i = 0; i < 128; i++) {
    cTol[i] = 1.0;
    iC[i] = 0;
  }

  nA = 0;
  for (i = 0; i < 128; i++) {
    if (iA[i] == 1) {
      ct = nA + 1;
      if (nA + 1 > 32767) {
        ct = 32767;
      }

      nA = (int16_T)ct;
      iC[(int16_T)ct - 1] = (int16_T)(i + 1);
    }
  }

  guard1 = false;
  if (nA > 0) {
    int32_T exitg3;
    uint16_T c_x;
    uint16_T q;
    memset(&Opt[0], 0, 10U * sizeof(real_T));
    for (i = 0; i < 5; i++) {
      Rhs[i] = f[i];
      Rhs[i + 5] = 0.0;
    }

    DualFeasible = false;
    ct = 3 * nA;
    if (ct > 32767) {
      ct = 32767;
    }

    if ((int16_T)ct >= 50) {
      kNext = (int16_T)ct;
    } else {
      kNext = 50;
    }

    q = (uint16_T)(kNext / 10U);
    c_x = (uint16_T)((uint32_T)kNext - q * 10);
    if ((c_x > 0) && (c_x >= 5)) {
      q++;
    }

    ColdReset = false;
    do {
      exitg3 = 0;
      if ((!DualFeasible) && (nA > 0) && ((int32_T)*status <= maxiter)) {
        Xnorm0 = MPC_sub_KWIKfactor(b_Ac, iC, nA, b_Linv, RLinv, D, b_H, 5);
        if (Xnorm0 < 0.0) {
          if (ColdReset) {
            *status = -2.0;
            exitg3 = 2;
          } else {
            nA = 0;
            memset(&iA[0], 0, sizeof(int16_T) << 7U);
            memset(&iC[0], 0, sizeof(int16_T) << 7U);
            ColdReset = true;
          }
        } else {
          for (i = 1; i - 1 < nA; i++) {
            ct = (int16_T)i + 5;
            if ((int16_T)i + 5 > 32767) {
              ct = 32767;
            }

            Rhs[ct - 1] = b[iC[(int16_T)i - 1] - 1];
            for (kNext = (int16_T)i; kNext <= nA; kNext++) {
              ct = (((int16_T)i - 1) * 5 + kNext) - 1;
              U[ct] = 0.0;
              for (b_k = 1; b_k - 1 < nA; b_k++) {
                c_k = ((int16_T)b_k - 1) * 5;
                U[ct] += RLinv[(c_k + kNext) - 1] * RLinv[(c_k + (int16_T)i) - 1];
              }

              U[((int16_T)i + 5 * (kNext - 1)) - 1] = U[ct];
            }
          }

          for (i = 0; i < 5; i++) {
            Xnorm0 = 0.0;
            for (ct = 0; ct < 5; ct++) {
              Xnorm0 += b_H[5 * ct + i] * Rhs[ct];
            }

            Opt[i] = Xnorm0;
            for (b_k = 1; b_k - 1 < nA; b_k++) {
              ct = (int16_T)b_k + 5;
              if ((int16_T)b_k + 5 > 32767) {
                ct = 32767;
              }

              Opt[i] += D[((int16_T)b_k - 1) * 5 + i] * Rhs[ct - 1];
            }
          }

          for (b_k = 1; b_k - 1 < nA; b_k++) {
            Xnorm0 = 0.0;
            for (ct = 0; ct < 5; ct++) {
              Xnorm0 += D[((int16_T)b_k - 1) * 5 + ct] * Rhs[ct];
            }

            ct = (int16_T)b_k + 5;
            if ((int16_T)b_k + 5 > 32767) {
              ct = 32767;
            }

            Opt[ct - 1] = Xnorm0;
            for (c_k = 1; c_k - 1 < nA; c_k++) {
              int32_T tmp;
              ct = (int16_T)b_k + 5;
              if ((int16_T)b_k + 5 > 32767) {
                ct = 32767;
              }

              i = (int16_T)b_k + 5;
              if ((int16_T)b_k + 5 > 32767) {
                i = 32767;
              }

              tmp = (int16_T)c_k + 5;
              if ((int16_T)c_k + 5 > 32767) {
                tmp = 32767;
              }

              Opt[ct - 1] = U[(((int16_T)c_k - 1) * 5 + (int16_T)b_k) - 1] *
                Rhs[tmp - 1] + Opt[i - 1];
            }
          }

          Xnorm0 = -1.0E-12;
          kDrop = 0;
          for (i = 1; i - 1 < nA; i++) {
            ct = (int16_T)i + 5;
            if ((int16_T)i + 5 > 32767) {
              ct = 32767;
            }

            lambda[iC[(int16_T)i - 1] - 1] = Opt[ct - 1];
            ct = (int16_T)i + 5;
            if ((int16_T)i + 5 > 32767) {
              ct = 32767;
            }

            if ((Opt[ct - 1] < Xnorm0) && ((int16_T)i <= nA)) {
              kDrop = (int16_T)i;
              ct = (int16_T)i + 5;
              if ((int16_T)i + 5 > 32767) {
                ct = 32767;
              }

              Xnorm0 = Opt[ct - 1];
            }
          }

          if (kDrop <= 0) {
            DualFeasible = true;
            for (i = 0; i < 5; i++) {
              x[i] = Opt[i];
            }
          } else {
            (*status)++;
            if ((int32_T)*status > q) {
              nA = 0;
              memset(&iA[0], 0, sizeof(int16_T) << 7U);
              memset(&iC[0], 0, sizeof(int16_T) << 7U);
              ColdReset = true;
            } else {
              lambda[iC[kDrop - 1] - 1] = 0.0;
              MPC_sub_DropConstraint(kDrop, iA, &nA, iC);
            }
          }
        }
      } else {
        if (nA <= 0) {
          memset(&lambda[0], 0, sizeof(real_T) << 7U);
          MPC_sub_Unconstrained(b_Hinv, f, x, 5);
        }

        exitg3 = 1;
      }
    } while (exitg3 == 0);

    if (exitg3 == 1) {
      guard1 = true;
    }
  } else {
    MPC_sub_Unconstrained(b_Hinv, f, x, 5);
    guard1 = true;
  }

  if (guard1) {
    boolean_T exitg2;
    Xnorm0 = MPC_sub_norm(x);
    exitg2 = false;
    while ((!exitg2) && ((int32_T)*status <= maxiter)) {
      real_T cMin;
      real_T cVal;
      real_T zTa;
      cMin = -FeasTol;
      kNext = 0;
      for (i = 0; i < 128; i++) {
        zTa = cTol[i];
        if (!cTolComputed) {
          for (ct = 0; ct < 5; ct++) {
            b_Ac_0[ct] = b_Ac[(ct << 7) + i] * x[ct];
          }

          MPC_sub_abs(b_Ac_0, z);
          zTa = fmax(zTa, MPC_sub_maximum(z));
        }

        if (iA[i] == 0) {
          cVal = 0.0;
          for (ct = 0; ct < 5; ct++) {
            cVal += b_Ac[(ct << 7) + i] * x[ct];
          }

          cVal = (cVal - b[i]) / zTa;
          if (cVal < cMin) {
            cMin = cVal;
            kNext = (int16_T)(i + 1);
          }
        }

        cTol[i] = zTa;
      }

      cTolComputed = true;
      if (kNext <= 0) {
        exitg2 = true;
      } else if ((int32_T)*status == maxiter) {
        *status = 0.0;
        exitg2 = true;
      } else {
        int32_T exitg1;
        do {
          exitg1 = 0;
          if ((kNext > 0) && ((int32_T)*status <= maxiter)) {
            boolean_T guard2 = false;
            guard2 = false;
            if (nA == 0) {
              for (ct = 0; ct < 5; ct++) {
                z[ct] = 0.0;
                for (i = 0; i < 5; i++) {
                  z[ct] += b_Ac[((i << 7) + kNext) - 1] * b_Hinv[5 * i + ct];
                }
              }

              guard2 = true;
            } else {
              cMin = MPC_sub_KWIKfactor(b_Ac, iC, nA, b_Linv, RLinv, D, b_H, 5);
              if (cMin <= 0.0) {
                *status = -2.0;
                exitg1 = 1;
              } else {
                for (ct = 0; ct < 25; ct++) {
                  U[ct] = -b_H[ct];
                }

                for (ct = 0; ct < 5; ct++) {
                  z[ct] = 0.0;
                  for (i = 0; i < 5; i++) {
                    z[ct] += b_Ac[((i << 7) + kNext) - 1] * U[5 * i + ct];
                  }
                }

                for (i = 1; i - 1 < nA; i++) {
                  cVal = 0.0;
                  for (ct = 0; ct < 5; ct++) {
                    cVal += b_Ac[((ct << 7) + kNext) - 1] * D[((int16_T)i - 1) *
                      5 + ct];
                  }

                  r[(int16_T)i - 1] = cVal;
                }

                guard2 = true;
              }
            }

            if (guard2) {
              boolean_T exitg4;
              kDrop = 0;
              cMin = 0.0;
              DualFeasible = true;
              ColdReset = true;
              if (nA > 0) {
                ct = 0;
                exitg4 = false;
                while ((!exitg4) && (ct <= nA - 1)) {
                  if (r[ct] >= 1.0E-12) {
                    ColdReset = false;
                    exitg4 = true;
                  } else {
                    ct++;
                  }
                }
              }

              if ((nA != 0) && (!ColdReset)) {
                for (ct = 1; ct - 1 < nA; ct++) {
                  cVal = r[(int16_T)ct - 1];
                  if (cVal > 1.0E-12) {
                    cVal = lambda[iC[(int16_T)ct - 1] - 1] / cVal;
                    if ((kDrop == 0) || (cVal < rMin)) {
                      rMin = cVal;
                      kDrop = (int16_T)ct;
                    }
                  }
                }

                if (kDrop > 0) {
                  cMin = rMin;
                  DualFeasible = false;
                }
              }

              for (ct = 0; ct < 5; ct++) {
                b_Ac_0[ct] = b_Ac[((ct << 7) + kNext) - 1];
              }

              zTa = MPC_sub_mtimes(z, b_Ac_0);
              if (zTa <= 0.0) {
                cVal = 0.0;
                ColdReset = true;
              } else {
                cVal = 0.0;
                for (ct = 0; ct < 5; ct++) {
                  cVal += b_Ac[((ct << 7) + kNext) - 1] * x[ct];
                }

                cVal = (b[kNext - 1] - cVal) / zTa;
                ColdReset = false;
              }

              if (DualFeasible && ColdReset) {
                *status = -1.0;
                exitg1 = 1;
              } else {
                if (ColdReset) {
                  zTa = cMin;
                } else if (DualFeasible) {
                  zTa = cVal;
                } else {
                  zTa = fmin(cMin, cVal);
                }

                for (ct = 1; ct - 1 < nA; ct++) {
                  i = iC[(int16_T)ct - 1];
                  lambda[i - 1] -= r[(int16_T)ct - 1] * zTa;
                  if ((i <= 128) && (lambda[i - 1] < 0.0)) {
                    lambda[i - 1] = 0.0;
                  }
                }

                lambda[kNext - 1] += zTa;
                if (zTa == cMin) {
                  MPC_sub_DropConstraint(kDrop, iA, &nA, iC);
                }

                if (!ColdReset) {
                  for (ct = 0; ct < 5; ct++) {
                    x[ct] += zTa * z[ct];
                  }

                  if (zTa == cVal) {
                    if (nA == 5) {
                      *status = -1.0;
                      exitg1 = 1;
                    } else {
                      ct = nA + 1;
                      if (nA + 1 > 32767) {
                        ct = 32767;
                      }

                      nA = (int16_T)ct;
                      iC[(int16_T)ct - 1] = kNext;
                      kDrop = (int16_T)ct;
                      exitg4 = false;
                      while ((!exitg4) && (kDrop > 1)) {
                        int16_T tmp_0;
                        int16_T tmp_1;
                        tmp_0 = iC[kDrop - 1];
                        tmp_1 = iC[kDrop - 2];
                        if (tmp_0 > tmp_1) {
                          exitg4 = true;
                        } else {
                          iC[kDrop - 1] = tmp_1;
                          iC[kDrop - 2] = tmp_0;
                          kDrop--;
                        }
                      }

                      iA[kNext - 1] = 1;
                      kNext = 0;
                      (*status)++;
                    }
                  } else {
                    (*status)++;
                  }
                } else {
                  (*status)++;
                }
              }
            }
          } else {
            cMin = MPC_sub_norm(x);
            if (fabs(cMin - Xnorm0) > 0.001) {
              Xnorm0 = cMin;
              MPC_sub_abs_a(b, tmp_2);
              MPC_sub_maximum2(tmp_2, 1.0, cTol);
              cTolComputed = false;
            }

            exitg1 = 2;
          }
        } while (exitg1 == 0);

        if (exitg1 == 1) {
          exitg2 = true;
        }
      }
    }
  }
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

/* Model step function */
void MPC_sub_step(void)
{
  real_T Bc[128];
  real_T b_Mv[128];
  real_T vseq[82];
  real_T rseq[80];
  real_T f[5];
  real_T zopt[5];
  real_T rtb_xest[4];
  real_T xk[4];
  real_T rtb_TmpSignalConversionAtSFun_k[2];
  real_T y_innov[2];
  real_T ymax_incr[2];
  real_T ymin_incr[2];
  real_T rtb_y;
  real_T rtb_y_d;
  real_T rtb_y_ea;
  real_T rtb_y_g1;
  real_T rtb_y_j;
  real_T rtb_y_k;
  real_T rtb_y_n;
  int32_T d_i;
  int32_T i;
  int16_T iAnew[128];
  int8_T rtb_TmpSignalConversionAtSFun_p[2];
  boolean_T ymax_incr_flag[2];
  boolean_T ymin_incr_flag[2];
  boolean_T umax_incr_flag;
  boolean_T umin_incr_flag;
  static const real_T f_a[8] = { -2.7529251322709752E-20, 0.0063245553203367215,
    -1.1159380919009811E-5, -0.012649109656163445, 0.028284269046030115,
    -4.99062686434405E-6, 0.0, 1.0 };

  static const real_T e_a[8] = { -0.28621232262068785, 0.594666379611794,
    3.6636835117084039, 0.0089491794894275035, 0.0032542098114206964,
    -0.056585231827059719, -0.014209381043208132, 0.094687375766569493 };

  static const real_T b_Mlim_0[128] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, 0.6, 0.6, 0.6, 0.6, 0.4, 0.4, 0.4, 0.4 };

  static const real_T b_Mx[512] = { -0.0051781079403026339,
    -0.0042394762134830462, -0.0034709895529211579, -0.0028418058905889396,
    -0.00232667387690332, -0.0019049194554039152, -0.0015596161402757387,
    -0.0012769056970405234, -0.0010454419629475453, -0.00085593548562335961,
    -0.00070078070473057351, -0.00057375071412657346, -0.00046974735425587161,
    -0.00038459660510629148, -0.00031488106812990144, -0.00025780281403998566,
    -0.00021107109208457254, -0.00017281039417538628, -0.00014148518416290908,
    -0.00011583827137906764, -9.4840355161427835E-5, -7.7648715403491234E-5,
    -6.35733912378304E-5, -5.20494904838622E-5, -4.2614518541169891E-5,
    -3.4889816857259789E-5, -2.8565366030289315E-5, -2.3387343641919111E-5,
    -1.9147937472434125E-5, -1.5677005266688235E-5, -1.2835246327995285E-5,
    -1.0508610892053118E-5, -8.60372290944627E-6, -7.0441325369173675E-6,
    -5.7672479367236082E-6, -4.7218232464132937E-6, -3.8659019024292136E-6,
    -3.1651327758936096E-6, -2.5913915411913151E-6, -2.1216519480316139E-6,
    -0.00057322369001704034, 0.0051781079403026339, -0.0010425395534268307,
    0.0042394762134830462, -0.0014267828837077712, 0.0034709895529211579,
    -0.0017413747148738762, 0.0028418058905889396, -0.0019989407217166823,
    0.00232667387690332, -0.0022098179324663812, 0.0019049194554039152,
    -0.0023824695900304654, 0.0015596161402757387, -0.0025238248116480691,
    0.0012769056970405234, -0.002639556678694554, 0.0010454419629475453,
    -0.0027343099173566428, 0.00085593548562335961, -0.0028118873078030321,
    0.00070078070473057351, -0.002875402303105028, 0.00057375071412657346,
    -0.0029274039830403751, 0.00046974735425587161, -0.0029699793576151612,
    0.00038459660510629148, -0.0030048371261033519, 0.00031488106812990144,
    -0.0030333762531483061, 0.00025780281403998566, -0.0030567421141260084,
    0.00021107109208457254, -0.0030758724630805976, 0.00017281039417538628,
    -0.0030915350680868325, 0.00014148518416290908, -0.0031043585244787493,
    0.00011583827137906764, -0.0031148574825875649, 9.4840355161427835E-5,
    -0.0031234533024665292, 7.7648715403491234E-5, -0.0031304909645493558,
    6.35733912378304E-5, -0.0031362529149263356, 5.20494904838622E-5,
    -0.0031409704008976778, 4.2614518541169891E-5, -0.0031448327517396282,
    3.4889816857259789E-5, -0.0031479949771531096, 2.8565366030289315E-5,
    -0.0031505839883472909, 2.3387343641919111E-5, -0.0031527036914320294,
    1.9147937472434125E-5, -0.0031544391575348981, 1.5677005266688235E-5,
    -0.0031558600370042407, 1.2835246327995285E-5, -0.0031570233547222075,
    1.0508610892053118E-5, -0.0031579757987135067, 8.60372290944627E-6,
    -0.0031587555938997671, 7.0441325369173675E-6, -0.00315939403619986,
    5.7672479367236082E-6, -0.0031599167485450116, 4.7218232464132937E-6,
    -0.003160344709217, 3.8659019024292136E-6, -0.0031606950937802638,
    3.1651327758936096E-6, -0.003160981964397611, 2.5913915411913151E-6,
    -0.0031612168341941865, 2.1216519480316139E-6, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.013222333301565128, 0.013691649128446955, 0.014075892428821329,
    0.014390484235502009, 0.014648050222297844, 0.014858927416634473,
    0.015031579060760672, 0.015172934271376268, 0.01528866612941507,
    0.015383419360702295, 0.015460996745110655, 0.015524511735469131,
    0.015576513411357068, 0.015619088782618116, 0.015653946548393249,
    0.01568248567321694, 0.015705851532376025, 0.015724981879841657,
    0.015740644483628836, 0.015753467939022676, 0.015763966896314336,
    0.015772562715524272, 0.015779600377059343, 0.015785362326987861,
    0.015790079812592034, 0.015793942163133373, 0.015797104388300735,
    0.015799693399293411, 0.01580181310221317, 0.015803548568180968,
    0.015804969447539723, 0.015806132765167149, 0.015807085209084321,
    0.015807865004209894, 0.015808503446460297, 0.015809026158764772,
    0.015809454119403456, 0.015809804503939453, 0.015810091374534475,
    0.015810326244312774, 0.0012833675034005455, -0.013222333301565128,
    0.0026298482969800297, -0.013691649128446955, 0.0040188653538132408,
    -0.014075892428821329, 0.005442708157493298, -0.014390484235502009,
    0.0068950638711157784, -0.014648050222297844, 0.0083707639809678623,
    -0.014858927416634473, 0.0098655768659251623, -0.015031579060760672,
    0.011376037967637764, -0.015172934271376268, 0.01289931074563876,
    -0.01528866612941507, 0.014433072837015547, -0.015383419360702295,
    0.015975422851831764, -0.015460996745110655, 0.017524804063672926,
    -0.015524511735469131, 0.019079941932749356, -0.015576513411357068,
    0.02063979295413923, -0.015619088782618116, 0.022203502778272065,
    -0.015653946548393249, 0.023770371922880621, -0.01568248567321694,
    0.025339827700321477, -0.015705851532376025, 0.026911401233609061,
    -0.015724981879841657, 0.028484708638735867, -0.015740644483628836,
    0.030059435618059349, -0.015753467939022676, 0.031635324846433915,
    -0.015763966896314336, 0.033212165643849344, -0.015772562715524272,
    0.034789785520102208, -0.015779600377059343, 0.036368043252158352,
    -0.015785362326987861, 0.037946823216376664, -0.015790079812592034,
    0.0395260307481264, -0.015793942163133373, 0.041105588342563115,
    -0.015797104388300735, 0.042685432544087173, -0.015799693399293411,
    0.0442655113996477, -0.01580181310221317, 0.045845782373684196,
    -0.015803548568180968, 0.047426210641025222, -0.015804969447539723,
    0.049006767689231914, -0.015806132765167149, 0.050587430174293735,
    -0.015807085209084321, 0.052168178983751347, -0.015807865004209894,
    0.05374899846964655, -0.015808503446460297, 0.055329875820514719,
    -0.015809026158764772, 0.05691080054721577, -0.015809454119403456,
    0.058491764061968175, -0.015809804503939453, 0.060072759333691064,
    -0.015810091374534475, 0.061653780605822314, -0.015810326244312774, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 5.2167886576861573E-6, 5.4019542730666079E-6,
    5.5535550567911924E-6, 5.6776752806172337E-6, 5.7792963249425364E-6,
    5.8624965990915628E-6, 5.9306152222018894E-6, 5.9863860337996428E-6,
    6.032047312378842E-6, 6.0694316053764926E-6, 6.1000392757357475E-6,
    6.1250987167389431E-6, 6.1456156517432022E-6, 6.1624134973900915E-6,
    6.1761664102066576E-6, 6.18742634287398E-6, 6.1966451960263048E-6,
    6.2041929546102232E-6, 6.2103725366796848E-6, 6.2154319505611228E-6,
    6.2195742482984058E-6, 6.2229656748443252E-6, 6.2257423400542747E-6,
    6.2280156812526614E-6, 6.22987693560402E-6, 6.231400801780778E-6,
    6.2326484378832653E-6, 6.2336699159290219E-6, 6.234506231418677E-6,
    6.2351909486293334E-6, 6.23575154766686E-6, 6.2362105273390286E-6,
    6.2365863081116716E-6, 6.2368939713866492E-6, 6.2371458647714661E-6,
    6.2373520976321127E-6, 6.23752094681742E-6, 6.2376591888380631E-6,
    6.2377723718317309E-6, 6.2378650382293728E-6, 0.028284779793491491,
    -5.2167886576861573E-6, 0.028285311039041847, -5.4019542730666079E-6,
    0.028285859067008031, -5.5535550567911924E-6, 0.028286420835254164,
    -5.6776752806172337E-6, 0.028286993853090046, -5.7792963249425364E-6,
    0.028287576081311019, -5.8624965990915628E-6, 0.028288165850357511,
    -5.9306152222018894E-6, 0.028288761793309757, -5.9863860337996428E-6,
    0.028289362791028512, -6.032047312378842E-6, 0.028289967927240058,
    -6.0694316053764926E-6, 0.028290576451762924, -6.1000392757357475E-6,
    0.028291187750400466, -6.1250987167389431E-6, 0.028291801320291011,
    -6.1456156517432022E-6, 0.028292416749726233, -6.1624134973900915E-6,
    0.028293033701627869, -6.1761664102066576E-6, 0.028293651900019583,
    -6.18742634287398E-6, 0.028294271118951053, -6.1966451960263048E-6,
    0.028294891173429804, -6.2041929546102232E-6, 0.028295511911996817,
    -6.2103725366796848E-6, 0.028296133210647924, -6.2154319505611228E-6,
    0.0282967549678571, -6.2195742482984058E-6, 0.028297377100501876,
    -6.2229656748443252E-6, 0.028297999540527315, -6.2257423400542747E-6,
    0.02829862223221476, -6.2280156812526614E-6, 0.028299245129945631,
    -6.22987693560402E-6, 0.028299868196370589, -6.231400801780778E-6,
    0.028300491400910583, -6.2326484378832653E-6, 0.028301114718529606,
    -6.2336699159290219E-6, 0.028301738128729905, -6.234506231418677E-6,
    0.028302361614729345, -6.2351909486293334E-6, 0.028302985162787873,
    -6.23575154766686E-6, 0.028303608761656083, -6.2362105273390286E-6,
    0.028304232402123743, -6.2365863081116716E-6, 0.028304856076650151,
    -6.2368939713866492E-6, 0.028305479779061504, -6.2371458647714661E-6,
    0.028306103504303119, -6.2373520976321127E-6, 0.028306727248236574,
    -6.23752094681742E-6, 0.02830735100747361, -6.2376591888380631E-6,
    0.028307974779240158, -6.2377723718317309E-6, 0.028308598561265004,
    -6.2378650382293728E-6, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0, -1.0,
    -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0,
    -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0,
    -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, -1.0, 0.0,
    1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0,
    0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0,
    1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0,
    0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0,
    1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0,
    0.0, 1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };

  static const real_T b_Mu1[128] = { -0.00093653765389917546,
    -0.0035160023017821273, -0.007440581804701564, -0.012466448205861399,
    -0.018393972058572513, -0.025059710595610577, -0.032329848197080874,
    -0.0400948258997334, -0.048264944411080035, -0.056766764161831421,
    -0.065540157918117556, -0.074535897664471565, -0.083713678910717709,
    -0.093040503131261984, -0.10248935341839435, -0.11203811019891954,
    -0.12166866349801761, -0.131366186122366, -0.14111853859280973,
    -0.15091578194443825, -0.16074977884102551, -0.17061386699515513,
    -0.18050259178723346, -0.19041148735245286, -0.20033689734995622,
    -0.21027582822104005, -0.22022582904713273, -0.2301848931858263,
    -0.24015137773727102, -0.25012393760883561, -0.26010147153181717,
    -0.27008307786366115, -0.28006801840187989, -0.29005568875739479,
    -0.30004559409828035, -0.31003732929042155, -0.32003056263805929,
    -0.33002502257167493, -0.34002048674895197, -0.35001677313139817,
    -3.1731173050448786E-5, 0.00093653765389917546, -0.00024199884910899822,
    0.0035160023017821273, -0.00077970909764929551, 0.007440581804701564,
    -0.0017667758970693825, 0.012466448205861399, -0.0033030139707138206,
    0.018393972058572513, -0.0054701447021947725, 0.025059710595610577,
    -0.0083350759014595988, 0.032329848197080874, -0.011952587050133303,
    0.0400948258997334, -0.016367527794459942, 0.048264944411080035,
    -0.021616617919084195, 0.056766764161831421, -0.027729921040941068,
    0.065540157918117556, -0.03473205116776399, 0.074535897664471565,
    -0.042643160544640839, 0.083713678910717709, -0.051479748434368609,
    0.093040503131261984, -0.06125532329080232, 0.10248935341839435,
    -0.07198094490053962, 0.11203811019891954, -0.083665668250990477,
    0.12166866349801761, -0.096316906938816158, 0.131366186122366,
    -0.10994073070359416, 0.14111853859280973, -0.12454210902777976,
    0.15091578194443825, -0.14012511057948598, 0.16074977884102551,
    -0.156693066502421, 0.17061386699515513, -0.17424870410638169,
    0.18050259178723346, -0.19279425632377181, 0.19041148735245286,
    -0.21233155132501996, 0.20033689734995622, -0.23286208588947785,
    0.21027582822104005, -0.2543870854764313, 0.22022582904713273,
    -0.27690755340708428, 0.2301848931858263, -0.3004243111313617,
    0.24015137773727102, -0.32493803119557918, 0.25012393760883561,
    -0.35044926423408818, 0.26010147153181717, -0.37695846106816594,
    0.27008307786366115, -0.40446599079905632, 0.28006801840187989,
    -0.43297215562129859, 0.29005568875739479, -0.46247720295085554,
    0.30004559409828035, -0.49298133535478467, 0.31003732929042155,
    -0.52448471868096558, 0.32003056263805929, -0.55698748871415749,
    0.33002502257167493, -0.59048975662551872, 0.34002048674895197,
    -0.62499161343429532, 0.35001677313139817, -1.0, -1.0, -1.0, -1.0, 1.0, 1.0,
    1.0, 1.0 };

  static const real_T b_Mv_0[10496] = { 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    3.7269449679189215E-20, 4.4045713257223618E-20, 4.7433845046240819E-20,
    4.7433845046240819E-20, 5.082197683525802E-20, 5.7598240413292423E-20,
    5.7598240413292423E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.7762635780344027E-20, 6.7762635780344027E-20,
    7.1150767569361228E-20, 7.453889935837843E-20, 7.7927031147395631E-20,
    8.4703294725430034E-20, 8.8091426514447235E-20, 9.1479558303464437E-20,
    9.1479558303464437E-20, 9.8255821881498839E-20, 9.1479558303464437E-20,
    9.4867690092481638E-20, 9.8255821881498839E-20, 1.0164395367051604E-19, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.10000000000000019,
    -4.7433845046240819E-20, 0.10000000000000021, -4.7433845046240819E-20,
    0.10000000000000021, -5.082197683525802E-20, 0.10000000000000023,
    -5.7598240413292423E-20, 0.10000000000000024, -5.7598240413292423E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.1000000000000003, -7.1150767569361228E-20,
    0.1000000000000003, -7.453889935837843E-20, 0.10000000000000031,
    -7.7927031147395631E-20, 0.10000000000000032, -8.4703294725430034E-20,
    0.10000000000000034, -8.8091426514447235E-20, 0.10000000000000034,
    -9.1479558303464437E-20, 0.10000000000000035, -9.1479558303464437E-20,
    0.10000000000000037, -9.8255821881498839E-20, 0.10000000000000037,
    -9.1479558303464437E-20, 0.10000000000000038, -9.4867690092481638E-20,
    0.10000000000000039, -9.8255821881498839E-20, 0.10000000000000039,
    -1.0164395367051604E-19, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0,
    1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 4.4045713257223618E-20,
    4.7433845046240819E-20, 4.7433845046240819E-20, 5.082197683525802E-20,
    5.7598240413292423E-20, 5.7598240413292423E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.7762635780344027E-20,
    6.7762635780344027E-20, 7.1150767569361228E-20, 7.453889935837843E-20,
    7.7927031147395631E-20, 8.4703294725430034E-20, 8.8091426514447235E-20,
    9.1479558303464437E-20, 9.1479558303464437E-20, 9.8255821881498839E-20,
    9.1479558303464437E-20, 9.4867690092481638E-20, 9.8255821881498839E-20, 0.0,
    0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.1000000000000001, -3.3881317890172014E-20,
    0.10000000000000012, -3.3881317890172014E-20, 0.10000000000000012,
    -3.0493186101154812E-20, 0.10000000000000013, -3.7269449679189215E-20,
    0.10000000000000013, -4.0657581468206416E-20, 0.10000000000000014,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000017,
    -3.7269449679189215E-20, 0.10000000000000019, -4.4045713257223618E-20,
    0.10000000000000019, -4.7433845046240819E-20, 0.10000000000000021,
    -4.7433845046240819E-20, 0.10000000000000021, -5.082197683525802E-20,
    0.10000000000000023, -5.7598240413292423E-20, 0.10000000000000024,
    -5.7598240413292423E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000028, -6.7762635780344027E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.1000000000000003,
    -7.1150767569361228E-20, 0.1000000000000003, -7.453889935837843E-20,
    0.10000000000000031, -7.7927031147395631E-20, 0.10000000000000032,
    -8.4703294725430034E-20, 0.10000000000000034, -8.8091426514447235E-20,
    0.10000000000000034, -9.1479558303464437E-20, 0.10000000000000035,
    -9.1479558303464437E-20, 0.10000000000000037, -9.8255821881498839E-20,
    0.10000000000000037, -9.1479558303464437E-20, 0.10000000000000038,
    -9.4867690092481638E-20, 0.10000000000000039, -9.8255821881498839E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    3.7269449679189215E-20, 4.4045713257223618E-20, 4.7433845046240819E-20,
    4.7433845046240819E-20, 5.082197683525802E-20, 5.7598240413292423E-20,
    5.7598240413292423E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.7762635780344027E-20, 6.7762635780344027E-20,
    7.1150767569361228E-20, 7.453889935837843E-20, 7.7927031147395631E-20,
    8.4703294725430034E-20, 8.8091426514447235E-20, 9.1479558303464437E-20,
    9.1479558303464437E-20, 9.8255821881498839E-20, 9.1479558303464437E-20,
    9.4867690092481638E-20, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.10000000000000005, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000007, -3.0493186101154812E-20,
    0.1000000000000001, -2.7105054312137611E-20, 0.1000000000000001,
    -3.3881317890172014E-20, 0.10000000000000012, -3.3881317890172014E-20,
    0.10000000000000012, -3.0493186101154812E-20, 0.10000000000000013,
    -3.7269449679189215E-20, 0.10000000000000013, -4.0657581468206416E-20,
    0.10000000000000014, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000017, -3.7269449679189215E-20, 0.10000000000000019,
    -4.4045713257223618E-20, 0.10000000000000019, -4.7433845046240819E-20,
    0.10000000000000021, -4.7433845046240819E-20, 0.10000000000000021,
    -5.082197683525802E-20, 0.10000000000000023, -5.7598240413292423E-20,
    0.10000000000000024, -5.7598240413292423E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.10000000000000028, -6.7762635780344027E-20,
    0.1000000000000003, -7.1150767569361228E-20, 0.1000000000000003,
    -7.453889935837843E-20, 0.10000000000000031, -7.7927031147395631E-20,
    0.10000000000000032, -8.4703294725430034E-20, 0.10000000000000034,
    -8.8091426514447235E-20, 0.10000000000000034, -9.1479558303464437E-20,
    0.10000000000000035, -9.1479558303464437E-20, 0.10000000000000037,
    -9.8255821881498839E-20, 0.10000000000000037, -9.1479558303464437E-20,
    0.10000000000000038, -9.4867690092481638E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20,
    3.7269449679189215E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 3.7269449679189215E-20,
    4.4045713257223618E-20, 4.7433845046240819E-20, 4.7433845046240819E-20,
    5.082197683525802E-20, 5.7598240413292423E-20, 5.7598240413292423E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.7762635780344027E-20, 6.7762635780344027E-20, 7.1150767569361228E-20,
    7.453889935837843E-20, 7.7927031147395631E-20, 8.4703294725430034E-20,
    8.8091426514447235E-20, 9.1479558303464437E-20, 9.1479558303464437E-20,
    9.8255821881498839E-20, 9.1479558303464437E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.1, -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.10000000000000019,
    -4.7433845046240819E-20, 0.10000000000000021, -4.7433845046240819E-20,
    0.10000000000000021, -5.082197683525802E-20, 0.10000000000000023,
    -5.7598240413292423E-20, 0.10000000000000024, -5.7598240413292423E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.1000000000000003, -7.1150767569361228E-20,
    0.1000000000000003, -7.453889935837843E-20, 0.10000000000000031,
    -7.7927031147395631E-20, 0.10000000000000032, -8.4703294725430034E-20,
    0.10000000000000034, -8.8091426514447235E-20, 0.10000000000000034,
    -9.1479558303464437E-20, 0.10000000000000035, -9.1479558303464437E-20,
    0.10000000000000037, -9.8255821881498839E-20, 0.10000000000000037,
    -9.1479558303464437E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 4.4045713257223618E-20,
    4.7433845046240819E-20, 4.7433845046240819E-20, 5.082197683525802E-20,
    5.7598240413292423E-20, 5.7598240413292423E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.7762635780344027E-20,
    6.7762635780344027E-20, 7.1150767569361228E-20, 7.453889935837843E-20,
    7.7927031147395631E-20, 8.4703294725430034E-20, 8.8091426514447235E-20,
    9.1479558303464437E-20, 9.1479558303464437E-20, 9.8255821881498839E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.10000000000000005, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000007, -3.0493186101154812E-20,
    0.1000000000000001, -2.7105054312137611E-20, 0.1000000000000001,
    -3.3881317890172014E-20, 0.10000000000000012, -3.3881317890172014E-20,
    0.10000000000000012, -3.0493186101154812E-20, 0.10000000000000013,
    -3.7269449679189215E-20, 0.10000000000000013, -4.0657581468206416E-20,
    0.10000000000000014, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000017, -3.7269449679189215E-20, 0.10000000000000019,
    -4.4045713257223618E-20, 0.10000000000000019, -4.7433845046240819E-20,
    0.10000000000000021, -4.7433845046240819E-20, 0.10000000000000021,
    -5.082197683525802E-20, 0.10000000000000023, -5.7598240413292423E-20,
    0.10000000000000024, -5.7598240413292423E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.10000000000000028, -6.7762635780344027E-20,
    0.1000000000000003, -7.1150767569361228E-20, 0.1000000000000003,
    -7.453889935837843E-20, 0.10000000000000031, -7.7927031147395631E-20,
    0.10000000000000032, -8.4703294725430034E-20, 0.10000000000000034,
    -8.8091426514447235E-20, 0.10000000000000034, -9.1479558303464437E-20,
    0.10000000000000035, -9.1479558303464437E-20, 0.10000000000000037,
    -9.8255821881498839E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20,
    3.7269449679189215E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 3.7269449679189215E-20,
    4.4045713257223618E-20, 4.7433845046240819E-20, 4.7433845046240819E-20,
    5.082197683525802E-20, 5.7598240413292423E-20, 5.7598240413292423E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.7762635780344027E-20, 6.7762635780344027E-20, 7.1150767569361228E-20,
    7.453889935837843E-20, 7.7927031147395631E-20, 8.4703294725430034E-20,
    8.8091426514447235E-20, 9.1479558303464437E-20, 9.1479558303464437E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.10000000000000005, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000007, -3.0493186101154812E-20,
    0.1000000000000001, -2.7105054312137611E-20, 0.1000000000000001,
    -3.3881317890172014E-20, 0.10000000000000012, -3.3881317890172014E-20,
    0.10000000000000012, -3.0493186101154812E-20, 0.10000000000000013,
    -3.7269449679189215E-20, 0.10000000000000013, -4.0657581468206416E-20,
    0.10000000000000014, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000017, -3.7269449679189215E-20, 0.10000000000000019,
    -4.4045713257223618E-20, 0.10000000000000019, -4.7433845046240819E-20,
    0.10000000000000021, -4.7433845046240819E-20, 0.10000000000000021,
    -5.082197683525802E-20, 0.10000000000000023, -5.7598240413292423E-20,
    0.10000000000000024, -5.7598240413292423E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.10000000000000028, -6.7762635780344027E-20,
    0.1000000000000003, -7.1150767569361228E-20, 0.1000000000000003,
    -7.453889935837843E-20, 0.10000000000000031, -7.7927031147395631E-20,
    0.10000000000000032, -8.4703294725430034E-20, 0.10000000000000034,
    -8.8091426514447235E-20, 0.10000000000000034, -9.1479558303464437E-20,
    0.10000000000000035, -9.1479558303464437E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    3.7269449679189215E-20, 4.4045713257223618E-20, 4.7433845046240819E-20,
    4.7433845046240819E-20, 5.082197683525802E-20, 5.7598240413292423E-20,
    5.7598240413292423E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.7762635780344027E-20, 6.7762635780344027E-20,
    7.1150767569361228E-20, 7.453889935837843E-20, 7.7927031147395631E-20,
    8.4703294725430034E-20, 8.8091426514447235E-20, 9.1479558303464437E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.10000000000000019,
    -4.7433845046240819E-20, 0.10000000000000021, -4.7433845046240819E-20,
    0.10000000000000021, -5.082197683525802E-20, 0.10000000000000023,
    -5.7598240413292423E-20, 0.10000000000000024, -5.7598240413292423E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.1000000000000003, -7.1150767569361228E-20,
    0.1000000000000003, -7.453889935837843E-20, 0.10000000000000031,
    -7.7927031147395631E-20, 0.10000000000000032, -8.4703294725430034E-20,
    0.10000000000000034, -8.8091426514447235E-20, 0.10000000000000034,
    -9.1479558303464437E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20,
    3.7269449679189215E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 3.7269449679189215E-20,
    4.4045713257223618E-20, 4.7433845046240819E-20, 4.7433845046240819E-20,
    5.082197683525802E-20, 5.7598240413292423E-20, 5.7598240413292423E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.7762635780344027E-20, 6.7762635780344027E-20, 7.1150767569361228E-20,
    7.453889935837843E-20, 7.7927031147395631E-20, 8.4703294725430034E-20,
    8.8091426514447235E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.1000000000000001, -3.3881317890172014E-20,
    0.10000000000000012, -3.3881317890172014E-20, 0.10000000000000012,
    -3.0493186101154812E-20, 0.10000000000000013, -3.7269449679189215E-20,
    0.10000000000000013, -4.0657581468206416E-20, 0.10000000000000014,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000017,
    -3.7269449679189215E-20, 0.10000000000000019, -4.4045713257223618E-20,
    0.10000000000000019, -4.7433845046240819E-20, 0.10000000000000021,
    -4.7433845046240819E-20, 0.10000000000000021, -5.082197683525802E-20,
    0.10000000000000023, -5.7598240413292423E-20, 0.10000000000000024,
    -5.7598240413292423E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000028, -6.7762635780344027E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.1000000000000003,
    -7.1150767569361228E-20, 0.1000000000000003, -7.453889935837843E-20,
    0.10000000000000031, -7.7927031147395631E-20, 0.10000000000000032,
    -8.4703294725430034E-20, 0.10000000000000034, -8.8091426514447235E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 4.4045713257223618E-20,
    4.7433845046240819E-20, 4.7433845046240819E-20, 5.082197683525802E-20,
    5.7598240413292423E-20, 5.7598240413292423E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.7762635780344027E-20,
    6.7762635780344027E-20, 7.1150767569361228E-20, 7.453889935837843E-20,
    7.7927031147395631E-20, 8.4703294725430034E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.10000000000000019,
    -4.7433845046240819E-20, 0.10000000000000021, -4.7433845046240819E-20,
    0.10000000000000021, -5.082197683525802E-20, 0.10000000000000023,
    -5.7598240413292423E-20, 0.10000000000000024, -5.7598240413292423E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.1000000000000003, -7.1150767569361228E-20,
    0.1000000000000003, -7.453889935837843E-20, 0.10000000000000031,
    -7.7927031147395631E-20, 0.10000000000000032, -8.4703294725430034E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 4.4045713257223618E-20,
    4.7433845046240819E-20, 4.7433845046240819E-20, 5.082197683525802E-20,
    5.7598240413292423E-20, 5.7598240413292423E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.7762635780344027E-20,
    6.7762635780344027E-20, 7.1150767569361228E-20, 7.453889935837843E-20,
    7.7927031147395631E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.10000000000000005, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000007, -3.0493186101154812E-20,
    0.1000000000000001, -2.7105054312137611E-20, 0.1000000000000001,
    -3.3881317890172014E-20, 0.10000000000000012, -3.3881317890172014E-20,
    0.10000000000000012, -3.0493186101154812E-20, 0.10000000000000013,
    -3.7269449679189215E-20, 0.10000000000000013, -4.0657581468206416E-20,
    0.10000000000000014, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000017, -3.7269449679189215E-20, 0.10000000000000019,
    -4.4045713257223618E-20, 0.10000000000000019, -4.7433845046240819E-20,
    0.10000000000000021, -4.7433845046240819E-20, 0.10000000000000021,
    -5.082197683525802E-20, 0.10000000000000023, -5.7598240413292423E-20,
    0.10000000000000024, -5.7598240413292423E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.10000000000000028, -6.7762635780344027E-20,
    0.1000000000000003, -7.1150767569361228E-20, 0.1000000000000003,
    -7.453889935837843E-20, 0.10000000000000031, -7.7927031147395631E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20,
    3.7269449679189215E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 3.7269449679189215E-20,
    4.4045713257223618E-20, 4.7433845046240819E-20, 4.7433845046240819E-20,
    5.082197683525802E-20, 5.7598240413292423E-20, 5.7598240413292423E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.7762635780344027E-20, 6.7762635780344027E-20, 7.1150767569361228E-20,
    7.453889935837843E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.10000000000000005, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000007, -3.0493186101154812E-20,
    0.1000000000000001, -2.7105054312137611E-20, 0.1000000000000001,
    -3.3881317890172014E-20, 0.10000000000000012, -3.3881317890172014E-20,
    0.10000000000000012, -3.0493186101154812E-20, 0.10000000000000013,
    -3.7269449679189215E-20, 0.10000000000000013, -4.0657581468206416E-20,
    0.10000000000000014, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000017, -3.7269449679189215E-20, 0.10000000000000019,
    -4.4045713257223618E-20, 0.10000000000000019, -4.7433845046240819E-20,
    0.10000000000000021, -4.7433845046240819E-20, 0.10000000000000021,
    -5.082197683525802E-20, 0.10000000000000023, -5.7598240413292423E-20,
    0.10000000000000024, -5.7598240413292423E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.10000000000000028, -6.7762635780344027E-20,
    0.1000000000000003, -7.1150767569361228E-20, 0.1000000000000003,
    -7.453889935837843E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    3.7269449679189215E-20, 4.4045713257223618E-20, 4.7433845046240819E-20,
    4.7433845046240819E-20, 5.082197683525802E-20, 5.7598240413292423E-20,
    5.7598240413292423E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.7762635780344027E-20, 6.7762635780344027E-20,
    7.1150767569361228E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.10000000000000019,
    -4.7433845046240819E-20, 0.10000000000000021, -4.7433845046240819E-20,
    0.10000000000000021, -5.082197683525802E-20, 0.10000000000000023,
    -5.7598240413292423E-20, 0.10000000000000024, -5.7598240413292423E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.10000000000000028,
    -6.7762635780344027E-20, 0.1000000000000003, -7.1150767569361228E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20,
    3.7269449679189215E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 3.7269449679189215E-20,
    4.4045713257223618E-20, 4.7433845046240819E-20, 4.7433845046240819E-20,
    5.082197683525802E-20, 5.7598240413292423E-20, 5.7598240413292423E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.4374503991326826E-20,
    6.7762635780344027E-20, 6.7762635780344027E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.1000000000000001, -3.3881317890172014E-20,
    0.10000000000000012, -3.3881317890172014E-20, 0.10000000000000012,
    -3.0493186101154812E-20, 0.10000000000000013, -3.7269449679189215E-20,
    0.10000000000000013, -4.0657581468206416E-20, 0.10000000000000014,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000017,
    -3.7269449679189215E-20, 0.10000000000000019, -4.4045713257223618E-20,
    0.10000000000000019, -4.7433845046240819E-20, 0.10000000000000021,
    -4.7433845046240819E-20, 0.10000000000000021, -5.082197683525802E-20,
    0.10000000000000023, -5.7598240413292423E-20, 0.10000000000000024,
    -5.7598240413292423E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000028, -6.7762635780344027E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 4.4045713257223618E-20,
    4.7433845046240819E-20, 4.7433845046240819E-20, 5.082197683525802E-20,
    5.7598240413292423E-20, 5.7598240413292423E-20, 6.4374503991326826E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.7762635780344027E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.10000000000000019,
    -4.7433845046240819E-20, 0.10000000000000021, -4.7433845046240819E-20,
    0.10000000000000021, -5.082197683525802E-20, 0.10000000000000023,
    -5.7598240413292423E-20, 0.10000000000000024, -5.7598240413292423E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20,
    0.10000000000000028, -6.7762635780344027E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20,
    3.7269449679189215E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 3.7269449679189215E-20,
    4.4045713257223618E-20, 4.7433845046240819E-20, 4.7433845046240819E-20,
    5.082197683525802E-20, 5.7598240413292423E-20, 5.7598240413292423E-20,
    6.4374503991326826E-20, 6.4374503991326826E-20, 6.4374503991326826E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.10000000000000019,
    -4.7433845046240819E-20, 0.10000000000000021, -4.7433845046240819E-20,
    0.10000000000000021, -5.082197683525802E-20, 0.10000000000000023,
    -5.7598240413292423E-20, 0.10000000000000024, -5.7598240413292423E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.10000000000000026, -6.4374503991326826E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    3.7269449679189215E-20, 4.4045713257223618E-20, 4.7433845046240819E-20,
    4.7433845046240819E-20, 5.082197683525802E-20, 5.7598240413292423E-20,
    5.7598240413292423E-20, 6.4374503991326826E-20, 6.4374503991326826E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.10000000000000019,
    -4.7433845046240819E-20, 0.10000000000000021, -4.7433845046240819E-20,
    0.10000000000000021, -5.082197683525802E-20, 0.10000000000000023,
    -5.7598240413292423E-20, 0.10000000000000024, -5.7598240413292423E-20,
    0.10000000000000026, -6.4374503991326826E-20, 0.10000000000000026,
    -6.4374503991326826E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 4.4045713257223618E-20,
    4.7433845046240819E-20, 4.7433845046240819E-20, 5.082197683525802E-20,
    5.7598240413292423E-20, 5.7598240413292423E-20, 6.4374503991326826E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.1000000000000001, -3.3881317890172014E-20,
    0.10000000000000012, -3.3881317890172014E-20, 0.10000000000000012,
    -3.0493186101154812E-20, 0.10000000000000013, -3.7269449679189215E-20,
    0.10000000000000013, -4.0657581468206416E-20, 0.10000000000000014,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000017,
    -3.7269449679189215E-20, 0.10000000000000019, -4.4045713257223618E-20,
    0.10000000000000019, -4.7433845046240819E-20, 0.10000000000000021,
    -4.7433845046240819E-20, 0.10000000000000021, -5.082197683525802E-20,
    0.10000000000000023, -5.7598240413292423E-20, 0.10000000000000024,
    -5.7598240413292423E-20, 0.10000000000000026, -6.4374503991326826E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    3.7269449679189215E-20, 4.4045713257223618E-20, 4.7433845046240819E-20,
    4.7433845046240819E-20, 5.082197683525802E-20, 5.7598240413292423E-20,
    5.7598240413292423E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.10000000000000005, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000007, -3.0493186101154812E-20,
    0.1000000000000001, -2.7105054312137611E-20, 0.1000000000000001,
    -3.3881317890172014E-20, 0.10000000000000012, -3.3881317890172014E-20,
    0.10000000000000012, -3.0493186101154812E-20, 0.10000000000000013,
    -3.7269449679189215E-20, 0.10000000000000013, -4.0657581468206416E-20,
    0.10000000000000014, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000017, -3.7269449679189215E-20, 0.10000000000000019,
    -4.4045713257223618E-20, 0.10000000000000019, -4.7433845046240819E-20,
    0.10000000000000021, -4.7433845046240819E-20, 0.10000000000000021,
    -5.082197683525802E-20, 0.10000000000000023, -5.7598240413292423E-20,
    0.10000000000000024, -5.7598240413292423E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    3.7269449679189215E-20, 4.4045713257223618E-20, 4.7433845046240819E-20,
    4.7433845046240819E-20, 5.082197683525802E-20, 5.7598240413292423E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.1000000000000001, -3.3881317890172014E-20,
    0.10000000000000012, -3.3881317890172014E-20, 0.10000000000000012,
    -3.0493186101154812E-20, 0.10000000000000013, -3.7269449679189215E-20,
    0.10000000000000013, -4.0657581468206416E-20, 0.10000000000000014,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000017,
    -3.7269449679189215E-20, 0.10000000000000019, -4.4045713257223618E-20,
    0.10000000000000019, -4.7433845046240819E-20, 0.10000000000000021,
    -4.7433845046240819E-20, 0.10000000000000021, -5.082197683525802E-20,
    0.10000000000000023, -5.7598240413292423E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    3.7269449679189215E-20, 4.4045713257223618E-20, 4.7433845046240819E-20,
    4.7433845046240819E-20, 5.082197683525802E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.1000000000000001, -3.3881317890172014E-20,
    0.10000000000000012, -3.3881317890172014E-20, 0.10000000000000012,
    -3.0493186101154812E-20, 0.10000000000000013, -3.7269449679189215E-20,
    0.10000000000000013, -4.0657581468206416E-20, 0.10000000000000014,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000017,
    -3.7269449679189215E-20, 0.10000000000000019, -4.4045713257223618E-20,
    0.10000000000000019, -4.7433845046240819E-20, 0.10000000000000021,
    -4.7433845046240819E-20, 0.10000000000000021, -5.082197683525802E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 4.4045713257223618E-20,
    4.7433845046240819E-20, 4.7433845046240819E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.1000000000000001, -3.3881317890172014E-20,
    0.10000000000000012, -3.3881317890172014E-20, 0.10000000000000012,
    -3.0493186101154812E-20, 0.10000000000000013, -3.7269449679189215E-20,
    0.10000000000000013, -4.0657581468206416E-20, 0.10000000000000014,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000017,
    -3.7269449679189215E-20, 0.10000000000000019, -4.4045713257223618E-20,
    0.10000000000000019, -4.7433845046240819E-20, 0.10000000000000021,
    -4.7433845046240819E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20,
    3.7269449679189215E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 3.7269449679189215E-20,
    4.4045713257223618E-20, 4.7433845046240819E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.10000000000000005, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000007, -3.0493186101154812E-20,
    0.1000000000000001, -2.7105054312137611E-20, 0.1000000000000001,
    -3.3881317890172014E-20, 0.10000000000000012, -3.3881317890172014E-20,
    0.10000000000000012, -3.0493186101154812E-20, 0.10000000000000013,
    -3.7269449679189215E-20, 0.10000000000000013, -4.0657581468206416E-20,
    0.10000000000000014, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000016, -4.0657581468206416E-20,
    0.10000000000000017, -3.7269449679189215E-20, 0.10000000000000019,
    -4.4045713257223618E-20, 0.10000000000000019, -4.7433845046240819E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 4.4045713257223618E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20,
    0.10000000000000019, -4.4045713257223618E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 3.7269449679189215E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.10000000000000017, -3.7269449679189215E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20,
    3.7269449679189215E-20, 4.0657581468206416E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.10000000000000016,
    -4.0657581468206416E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20,
    3.0493186101154812E-20, 3.7269449679189215E-20, 4.0657581468206416E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.10000000000000014, -4.0657581468206416E-20,
    0.10000000000000016, -4.0657581468206416E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 4.0657581468206416E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.1000000000000001, -3.3881317890172014E-20,
    0.10000000000000012, -3.3881317890172014E-20, 0.10000000000000012,
    -3.0493186101154812E-20, 0.10000000000000013, -3.7269449679189215E-20,
    0.10000000000000013, -4.0657581468206416E-20, 0.10000000000000014,
    -4.0657581468206416E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20,
    4.0657581468206416E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.10000000000000013,
    -4.0657581468206416E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    3.0493186101154812E-20, 2.7105054312137611E-20, 3.3881317890172014E-20,
    3.3881317890172014E-20, 3.0493186101154812E-20, 3.7269449679189215E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20,
    0.10000000000000013, -3.7269449679189215E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 3.3881317890172014E-20, 3.0493186101154812E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.10000000000000012, -3.0493186101154812E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 3.0493186101154812E-20,
    2.7105054312137611E-20, 3.3881317890172014E-20, 3.3881317890172014E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.1000000000000001, -2.7105054312137611E-20,
    0.1000000000000001, -3.3881317890172014E-20, 0.10000000000000012,
    -3.3881317890172014E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20,
    3.3881317890172014E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.10000000000000005, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000007, -3.0493186101154812E-20,
    0.1000000000000001, -2.7105054312137611E-20, 0.1000000000000001,
    -3.3881317890172014E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 2.7105054312137611E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000007, -3.0493186101154812E-20, 0.1000000000000001,
    -2.7105054312137611E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 3.0493186101154812E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.1, -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.10000000000000007,
    -3.0493186101154812E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20, 2.0328790734103208E-20,
    2.0328790734103208E-20, 2.3716922523120409E-20, 2.3716922523120409E-20,
    2.3716922523120409E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.10000000000000006, -2.3716922523120409E-20,
    0.10000000000000006, -2.3716922523120409E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    1.6940658945086007E-20, 2.0328790734103208E-20, 2.0328790734103208E-20,
    2.3716922523120409E-20, 2.3716922523120409E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20, 0.10000000000000002,
    -2.0328790734103208E-20, 0.10000000000000003, -2.0328790734103208E-20,
    0.10000000000000005, -2.3716922523120409E-20, 0.10000000000000006,
    -2.3716922523120409E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 2.3716922523120409E-20, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1,
    -1.6940658945086007E-20, 0.10000000000000002, -2.0328790734103208E-20,
    0.10000000000000003, -2.0328790734103208E-20, 0.10000000000000005,
    -2.3716922523120409E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 2.0328790734103208E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.10000000000000003,
    -2.0328790734103208E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 1.6940658945086007E-20,
    2.0328790734103208E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.10000000000000002, -2.0328790734103208E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, 1.6940658945086007E-20, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.1, -1.6940658945086007E-20,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, -0.0, -0.0, -0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0 };

  static const uint8_T b_Mrows_0[128] = { 2U, 4U, 6U, 8U, 10U, 12U, 14U, 16U,
    18U, 20U, 22U, 24U, 26U, 28U, 30U, 32U, 34U, 36U, 38U, 40U, 42U, 44U, 46U,
    48U, 50U, 52U, 54U, 56U, 58U, 60U, 62U, 64U, 66U, 68U, 70U, 72U, 74U, 76U,
    78U, 80U, 81U, 82U, 83U, 84U, 85U, 86U, 87U, 88U, 89U, 90U, 91U, 92U, 93U,
    94U, 95U, 96U, 97U, 98U, 99U, 100U, 101U, 102U, 103U, 104U, 105U, 106U, 107U,
    108U, 109U, 110U, 111U, 112U, 113U, 114U, 115U, 116U, 117U, 118U, 119U, 120U,
    121U, 122U, 123U, 124U, 125U, 126U, 127U, 128U, 129U, 130U, 131U, 132U, 133U,
    134U, 135U, 136U, 137U, 138U, 139U, 140U, 141U, 142U, 143U, 144U, 145U, 146U,
    147U, 148U, 149U, 150U, 151U, 152U, 153U, 154U, 155U, 156U, 157U, 158U, 159U,
    160U, 161U, 162U, 163U, 164U, 201U, 202U, 203U, 204U };

  static const real_T b_Linv[25] = { 4.006996986372986, -13.342150150826965,
    -7.6307565703502176, -5.13233810631651, 0.0, 0.0, 14.510606945182914,
    -7.5499831317184452, -5.240031892631178, 0.0, 0.0, 0.0, 16.569837346403769,
    -5.3311404729221339, 0.0, 0.0, 0.0, 0.0, 17.433408558679776, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0007079457843841378 };

  static const real_T b_Hinv[25] = { 278.63833576950572, -109.09699789300437,
    -99.0791798014005, -89.47414706869661, 0.0, -109.09699789300437,
    295.01789344261556, -97.166646358457939, -91.351616844751362, 0.0,
    -99.0791798014005, -97.166646358457939, 302.98056842830556,
    -92.93994994816488, 0.0, -89.47414706869661, -91.351616844751362,
    -92.93994994816488, 303.92373397384927, 0.0, 0.0, 0.0, 0.0, 0.0,
    5.0118723362727218E-7 };

  static const real_T b_Ac[640] = { -0.00093653765389917546,
    -0.0035160023017821273, -0.007440581804701564, -0.012466448205861399,
    -0.018393972058572513, -0.025059710595610577, -0.032329848197080874,
    -0.0400948258997334, -0.048264944411080035, -0.056766764161831421,
    -0.065540157918117556, -0.074535897664471565, -0.083713678910717709,
    -0.093040503131261984, -0.10248935341839435, -0.11203811019891954,
    -0.12166866349801761, -0.131366186122366, -0.14111853859280973,
    -0.15091578194443825, -0.16074977884102551, -0.17061386699515513,
    -0.18050259178723346, -0.19041148735245286, -0.20033689734995622,
    -0.21027582822104005, -0.22022582904713273, -0.2301848931858263,
    -0.24015137773727102, -0.25012393760883561, -0.26010147153181717,
    -0.27008307786366115, -0.28006801840187989, -0.29005568875739479,
    -0.30004559409828035, -0.31003732929042155, -0.32003056263805929,
    -0.33002502257167493, -0.34002048674895197, -0.35001677313139817,
    -3.1731173050448786E-5, 0.00093653765389917546, -0.00024199884910899822,
    0.0035160023017821273, -0.00077970909764929551, 0.007440581804701564,
    -0.0017667758970693825, 0.012466448205861399, -0.0033030139707138206,
    0.018393972058572513, -0.0054701447021947725, 0.025059710595610577,
    -0.0083350759014595988, 0.032329848197080874, -0.011952587050133303,
    0.0400948258997334, -0.016367527794459942, 0.048264944411080035,
    -0.021616617919084195, 0.056766764161831421, -0.027729921040941068,
    0.065540157918117556, -0.03473205116776399, 0.074535897664471565,
    -0.042643160544640839, 0.083713678910717709, -0.051479748434368609,
    0.093040503131261984, -0.06125532329080232, 0.10248935341839435,
    -0.07198094490053962, 0.11203811019891954, -0.083665668250990477,
    0.12166866349801761, -0.096316906938816158, 0.131366186122366,
    -0.10994073070359416, 0.14111853859280973, -0.12454210902777976,
    0.15091578194443825, -0.14012511057948598, 0.16074977884102551,
    -0.156693066502421, 0.17061386699515513, -0.17424870410638169,
    0.18050259178723346, -0.19279425632377181, 0.19041148735245286,
    -0.21233155132501996, 0.20033689734995622, -0.23286208588947785,
    0.21027582822104005, -0.2543870854764313, 0.22022582904713273,
    -0.27690755340708428, 0.2301848931858263, -0.3004243111313617,
    0.24015137773727102, -0.32493803119557918, 0.25012393760883561,
    -0.35044926423408818, 0.26010147153181717, -0.37695846106816594,
    0.27008307786366115, -0.40446599079905632, 0.28006801840187989,
    -0.43297215562129859, 0.29005568875739479, -0.46247720295085554,
    0.30004559409828035, -0.49298133535478467, 0.31003732929042155,
    -0.52448471868096558, 0.32003056263805929, -0.55698748871415749,
    0.33002502257167493, -0.59048975662551872, 0.34002048674895197,
    -0.62499161343429532, 0.35001677313139817, -1.0, -1.0, -1.0, -1.0, 1.0, 1.0,
    1.0, 1.0, -0.0, -0.00093653765389917546, -0.0035160023017821273,
    -0.007440581804701564, -0.012466448205861399, -0.018393972058572513,
    -0.025059710595610577, -0.032329848197080874, -0.0400948258997334,
    -0.048264944411080035, -0.056766764161831421, -0.065540157918117556,
    -0.074535897664471565, -0.083713678910717709, -0.093040503131261984,
    -0.10248935341839435, -0.11203811019891954, -0.12166866349801761,
    -0.131366186122366, -0.14111853859280973, -0.15091578194443825,
    -0.16074977884102551, -0.17061386699515513, -0.18050259178723346,
    -0.19041148735245286, -0.20033689734995622, -0.21027582822104005,
    -0.22022582904713273, -0.2301848931858263, -0.24015137773727102,
    -0.25012393760883561, -0.26010147153181717, -0.27008307786366115,
    -0.28006801840187989, -0.29005568875739479, -0.30004559409828035,
    -0.31003732929042155, -0.32003056263805929, -0.33002502257167493,
    -0.34002048674895197, 0.0, 0.0, -3.1731173050448786E-5,
    0.00093653765389917546, -0.00024199884910899822, 0.0035160023017821273,
    -0.00077970909764929551, 0.007440581804701564, -0.0017667758970693825,
    0.012466448205861399, -0.0033030139707138206, 0.018393972058572513,
    -0.0054701447021947725, 0.025059710595610577, -0.0083350759014595988,
    0.032329848197080874, -0.011952587050133303, 0.0400948258997334,
    -0.016367527794459942, 0.048264944411080035, -0.021616617919084195,
    0.056766764161831421, -0.027729921040941068, 0.065540157918117556,
    -0.03473205116776399, 0.074535897664471565, -0.042643160544640839,
    0.083713678910717709, -0.051479748434368609, 0.093040503131261984,
    -0.06125532329080232, 0.10248935341839435, -0.07198094490053962,
    0.11203811019891954, -0.083665668250990477, 0.12166866349801761,
    -0.096316906938816158, 0.131366186122366, -0.10994073070359416,
    0.14111853859280973, -0.12454210902777976, 0.15091578194443825,
    -0.14012511057948598, 0.16074977884102551, -0.156693066502421,
    0.17061386699515513, -0.17424870410638169, 0.18050259178723346,
    -0.19279425632377181, 0.19041148735245286, -0.21233155132501996,
    0.20033689734995622, -0.23286208588947785, 0.21027582822104005,
    -0.2543870854764313, 0.22022582904713273, -0.27690755340708428,
    0.2301848931858263, -0.3004243111313617, 0.24015137773727102,
    -0.32493803119557918, 0.25012393760883561, -0.35044926423408818,
    0.26010147153181717, -0.37695846106816594, 0.27008307786366115,
    -0.40446599079905632, 0.28006801840187989, -0.43297215562129859,
    0.29005568875739479, -0.46247720295085554, 0.30004559409828035,
    -0.49298133535478467, 0.31003732929042155, -0.52448471868096558,
    0.32003056263805929, -0.55698748871415749, 0.33002502257167493,
    -0.59048975662551872, 0.34002048674895197, -0.0, -1.0, -1.0, -1.0, 0.0, 1.0,
    1.0, 1.0, -0.0, -0.0, -0.00093653765389917546, -0.0035160023017821273,
    -0.007440581804701564, -0.012466448205861399, -0.018393972058572513,
    -0.025059710595610577, -0.032329848197080874, -0.0400948258997334,
    -0.048264944411080035, -0.056766764161831421, -0.065540157918117556,
    -0.074535897664471565, -0.083713678910717709, -0.093040503131261984,
    -0.10248935341839435, -0.11203811019891954, -0.12166866349801761,
    -0.131366186122366, -0.14111853859280973, -0.15091578194443825,
    -0.16074977884102551, -0.17061386699515513, -0.18050259178723346,
    -0.19041148735245286, -0.20033689734995622, -0.21027582822104005,
    -0.22022582904713273, -0.2301848931858263, -0.24015137773727102,
    -0.25012393760883561, -0.26010147153181717, -0.27008307786366115,
    -0.28006801840187989, -0.29005568875739479, -0.30004559409828035,
    -0.31003732929042155, -0.32003056263805929, -0.33002502257167493, 0.0, 0.0,
    0.0, 0.0, -3.1731173050448786E-5, 0.00093653765389917546,
    -0.00024199884910899822, 0.0035160023017821273, -0.00077970909764929551,
    0.007440581804701564, -0.0017667758970693825, 0.012466448205861399,
    -0.0033030139707138206, 0.018393972058572513, -0.0054701447021947725,
    0.025059710595610577, -0.0083350759014595988, 0.032329848197080874,
    -0.011952587050133303, 0.0400948258997334, -0.016367527794459942,
    0.048264944411080035, -0.021616617919084195, 0.056766764161831421,
    -0.027729921040941068, 0.065540157918117556, -0.03473205116776399,
    0.074535897664471565, -0.042643160544640839, 0.083713678910717709,
    -0.051479748434368609, 0.093040503131261984, -0.06125532329080232,
    0.10248935341839435, -0.07198094490053962, 0.11203811019891954,
    -0.083665668250990477, 0.12166866349801761, -0.096316906938816158,
    0.131366186122366, -0.10994073070359416, 0.14111853859280973,
    -0.12454210902777976, 0.15091578194443825, -0.14012511057948598,
    0.16074977884102551, -0.156693066502421, 0.17061386699515513,
    -0.17424870410638169, 0.18050259178723346, -0.19279425632377181,
    0.19041148735245286, -0.21233155132501996, 0.20033689734995622,
    -0.23286208588947785, 0.21027582822104005, -0.2543870854764313,
    0.22022582904713273, -0.27690755340708428, 0.2301848931858263,
    -0.3004243111313617, 0.24015137773727102, -0.32493803119557918,
    0.25012393760883561, -0.35044926423408818, 0.26010147153181717,
    -0.37695846106816594, 0.27008307786366115, -0.40446599079905632,
    0.28006801840187989, -0.43297215562129859, 0.29005568875739479,
    -0.46247720295085554, 0.30004559409828035, -0.49298133535478467,
    0.31003732929042155, -0.52448471868096558, 0.32003056263805929,
    -0.55698748871415749, 0.33002502257167493, -0.0, -0.0, -1.0, -1.0, 0.0, 0.0,
    1.0, 1.0, -0.0, -0.0, -0.0, -0.00093653765389917546, -0.0035160023017821273,
    -0.007440581804701564, -0.012466448205861399, -0.018393972058572513,
    -0.025059710595610577, -0.032329848197080874, -0.0400948258997334,
    -0.048264944411080035, -0.056766764161831421, -0.065540157918117556,
    -0.074535897664471565, -0.083713678910717709, -0.093040503131261984,
    -0.10248935341839435, -0.11203811019891954, -0.12166866349801761,
    -0.131366186122366, -0.14111853859280973, -0.15091578194443825,
    -0.16074977884102551, -0.17061386699515513, -0.18050259178723346,
    -0.19041148735245286, -0.20033689734995622, -0.21027582822104005,
    -0.22022582904713273, -0.2301848931858263, -0.24015137773727102,
    -0.25012393760883561, -0.26010147153181717, -0.27008307786366115,
    -0.28006801840187989, -0.29005568875739479, -0.30004559409828035,
    -0.31003732929042155, -0.32003056263805929, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    -3.1731173050448786E-5, 0.00093653765389917546, -0.00024199884910899822,
    0.0035160023017821273, -0.00077970909764929551, 0.007440581804701564,
    -0.0017667758970693825, 0.012466448205861399, -0.0033030139707138206,
    0.018393972058572513, -0.0054701447021947725, 0.025059710595610577,
    -0.0083350759014595988, 0.032329848197080874, -0.011952587050133303,
    0.0400948258997334, -0.016367527794459942, 0.048264944411080035,
    -0.021616617919084195, 0.056766764161831421, -0.027729921040941068,
    0.065540157918117556, -0.03473205116776399, 0.074535897664471565,
    -0.042643160544640839, 0.083713678910717709, -0.051479748434368609,
    0.093040503131261984, -0.06125532329080232, 0.10248935341839435,
    -0.07198094490053962, 0.11203811019891954, -0.083665668250990477,
    0.12166866349801761, -0.096316906938816158, 0.131366186122366,
    -0.10994073070359416, 0.14111853859280973, -0.12454210902777976,
    0.15091578194443825, -0.14012511057948598, 0.16074977884102551,
    -0.156693066502421, 0.17061386699515513, -0.17424870410638169,
    0.18050259178723346, -0.19279425632377181, 0.19041148735245286,
    -0.21233155132501996, 0.20033689734995622, -0.23286208588947785,
    0.21027582822104005, -0.2543870854764313, 0.22022582904713273,
    -0.27690755340708428, 0.2301848931858263, -0.3004243111313617,
    0.24015137773727102, -0.32493803119557918, 0.25012393760883561,
    -0.35044926423408818, 0.26010147153181717, -0.37695846106816594,
    0.27008307786366115, -0.40446599079905632, 0.28006801840187989,
    -0.43297215562129859, 0.29005568875739479, -0.46247720295085554,
    0.30004559409828035, -0.49298133535478467, 0.31003732929042155,
    -0.52448471868096558, 0.32003056263805929, -0.0, -0.0, -0.0, -1.0, 0.0, 0.0,
    0.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };

  static const real_T b_Kr[320] = { 0.0, -3.7284235551061137E-5, 0.0,
    -0.00013997457280220669, 0.0, -0.00029621489695415753, 0.0,
    -0.00049629824220872058, 0.0, -0.00073227721714783935, 0.0,
    -0.00099764504801080271, 0.0, -0.0012870744390163955, 0.0,
    -0.0015962037692777949, 0.0, -0.001921462045641691, 0.0,
    -0.0022599255861944388, 0.0, -0.002609200682641118, 0.0,
    -0.002967327532386781, 0.0, -0.0033327015847769816, 0.0,
    -0.0037040091448460525, 0.0, -0.0040801746501254394, 0.0,
    -0.00446031750454528, 0.0, -0.0048437167370221383, 0.0,
    -0.0052297820663579249, 0.0, -0.0056180302111828008, 0.0,
    -0.00600806549417689, 0.0, -0.0063995639621501135, 0.0,
    -0.0067922603846631941, 0.0, -0.0071859376093988472, 0.0,
    -0.007580417847076807, 0.0, -0.0079755555361457516, 0.0,
    -0.008371231500887151, 0.0, -0.0087673481684752228, 0.0,
    -0.0091638256530368334, 0.0, -0.0095605985495509135, 0.0,
    -0.0099576133089153071, 0.0, -0.010354826088833279, 0.0,
    -0.010752200994268208, 0.0, -0.011149708636849725, 0.0,
    -0.011547324955415232, 0.0, -0.011945030250350956, 0.0,
    -0.012342808392977269, 0.0, -0.012740646178248161, 0.0,
    -0.013138532794786363, 0.0, -0.013536459390984823, 0.0,
    -0.013934418719760634, -0.0, -0.0, 0.0, -3.7284235551061137E-5, 0.0,
    -0.00013997457280220669, 0.0, -0.00029621489695415753, 0.0,
    -0.00049629824220872058, 0.0, -0.00073227721714783935, 0.0,
    -0.00099764504801080271, 0.0, -0.0012870744390163955, 0.0,
    -0.0015962037692777949, 0.0, -0.001921462045641691, 0.0,
    -0.0022599255861944388, 0.0, -0.002609200682641118, 0.0,
    -0.002967327532386781, 0.0, -0.0033327015847769816, 0.0,
    -0.0037040091448460525, 0.0, -0.0040801746501254394, 0.0,
    -0.00446031750454528, 0.0, -0.0048437167370221383, 0.0,
    -0.0052297820663579249, 0.0, -0.0056180302111828008, 0.0,
    -0.00600806549417689, 0.0, -0.0063995639621501135, 0.0,
    -0.0067922603846631941, 0.0, -0.0071859376093988472, 0.0,
    -0.007580417847076807, 0.0, -0.0079755555361457516, 0.0,
    -0.008371231500887151, 0.0, -0.0087673481684752228, 0.0,
    -0.0091638256530368334, 0.0, -0.0095605985495509135, 0.0,
    -0.0099576133089153071, 0.0, -0.010354826088833279, 0.0,
    -0.010752200994268208, 0.0, -0.011149708636849725, 0.0,
    -0.011547324955415232, 0.0, -0.011945030250350956, 0.0,
    -0.012342808392977269, 0.0, -0.012740646178248161, 0.0,
    -0.013138532794786363, 0.0, -0.013536459390984823, -0.0, -0.0, -0.0, -0.0,
    0.0, -3.7284235551061137E-5, 0.0, -0.00013997457280220669, 0.0,
    -0.00029621489695415753, 0.0, -0.00049629824220872058, 0.0,
    -0.00073227721714783935, 0.0, -0.00099764504801080271, 0.0,
    -0.0012870744390163955, 0.0, -0.0015962037692777949, 0.0,
    -0.001921462045641691, 0.0, -0.0022599255861944388, 0.0,
    -0.002609200682641118, 0.0, -0.002967327532386781, 0.0,
    -0.0033327015847769816, 0.0, -0.0037040091448460525, 0.0,
    -0.0040801746501254394, 0.0, -0.00446031750454528, 0.0,
    -0.0048437167370221383, 0.0, -0.0052297820663579249, 0.0,
    -0.0056180302111828008, 0.0, -0.00600806549417689, 0.0,
    -0.0063995639621501135, 0.0, -0.0067922603846631941, 0.0,
    -0.0071859376093988472, 0.0, -0.007580417847076807, 0.0,
    -0.0079755555361457516, 0.0, -0.008371231500887151, 0.0,
    -0.0087673481684752228, 0.0, -0.0091638256530368334, 0.0,
    -0.0095605985495509135, 0.0, -0.0099576133089153071, 0.0,
    -0.010354826088833279, 0.0, -0.010752200994268208, 0.0,
    -0.011149708636849725, 0.0, -0.011547324955415232, 0.0,
    -0.011945030250350956, 0.0, -0.012342808392977269, 0.0,
    -0.012740646178248161, 0.0, -0.013138532794786363, -0.0, -0.0, -0.0, -0.0,
    -0.0, -0.0, 0.0, -3.7284235551061137E-5, 0.0, -0.00013997457280220669, 0.0,
    -0.00029621489695415753, 0.0, -0.00049629824220872058, 0.0,
    -0.00073227721714783935, 0.0, -0.00099764504801080271, 0.0,
    -0.0012870744390163955, 0.0, -0.0015962037692777949, 0.0,
    -0.001921462045641691, 0.0, -0.0022599255861944388, 0.0,
    -0.002609200682641118, 0.0, -0.002967327532386781, 0.0,
    -0.0033327015847769816, 0.0, -0.0037040091448460525, 0.0,
    -0.0040801746501254394, 0.0, -0.00446031750454528, 0.0,
    -0.0048437167370221383, 0.0, -0.0052297820663579249, 0.0,
    -0.0056180302111828008, 0.0, -0.00600806549417689, 0.0,
    -0.0063995639621501135, 0.0, -0.0067922603846631941, 0.0,
    -0.0071859376093988472, 0.0, -0.007580417847076807, 0.0,
    -0.0079755555361457516, 0.0, -0.008371231500887151, 0.0,
    -0.0087673481684752228, 0.0, -0.0091638256530368334, 0.0,
    -0.0095605985495509135, 0.0, -0.0099576133089153071, 0.0,
    -0.010354826088833279, 0.0, -0.010752200994268208, 0.0,
    -0.011149708636849725, 0.0, -0.011547324955415232, 0.0,
    -0.011945030250350956, 0.0, -0.012342808392977269, 0.0,
    -0.012740646178248161 };

  static const real_T b_Kv[328] = { -1.8600506408461377E-20, 0.0,
    -1.798611589088819E-20, 0.0, -1.7387276538644944E-20, 0.0,
    -1.6803985262051061E-20, 0.0, -1.6236484034621292E-20, 0.0,
    -1.5539535241212126E-20, 0.0, -1.4903940561420337E-20, 0.0,
    -1.4234669542083851E-20, 0.0, -1.3579785159844641E-20, 0.0,
    -1.2940228927571646E-20, 0.0, -1.236557627041392E-20, 0.0,
    -1.1809691415999287E-20, 0.0, -1.1273699719124462E-20, 0.0,
    -1.0758767045500898E-20, 0.0, -1.0217532351894207E-20, 0.0,
    -9.698433399511678E-21, 0.0, -9.1541584723940844E-21, 0.0,
    -8.5846256410282866E-21, 0.0, -8.0868879801574291E-21, 0.0,
    -7.5664674254147451E-21, 0.0, -7.1204392876141554E-21, 0.0,
    -6.7029037842214341E-21, 0.0, -6.2666194056934709E-21, 0.0,
    -5.8601217791466282E-21, 0.0, -5.5332994674062627E-21, 0.0,
    -5.1431529205905964E-21, 0.0, -4.7368804648521139E-21, 0.0,
    -4.3144711939820957E-21, 0.0, -3.8759161787320638E-21, 0.0,
    -3.4697681849292558E-21, 0.0, -3.1459298073886913E-21, 0.0,
    -2.7614129846500537E-21, 0.0, -2.3634254487897844E-21, 0.0,
    -2.0490841474735102E-21, 0.0, -1.6754032345828164E-21, 0.0,
    -1.3867124089178303E-21, 0.0, -1.088586804805378E-21, 0.0,
    -7.8102513551070435E-22, 0.0, -5.125864240220648E-22, 0.0,
    -2.3605823512948687E-22, 0.0, 0.0, 0.0, -1.7767189444104992E-20, 0.0,
    -1.7184156997684457E-20, 0.0, -1.6616978127137166E-20, 0.0,
    -1.6065350421919818E-20, 0.0, -1.552927079235183E-20, 0.0,
    -1.4867346270870267E-20, 0.0, -1.4264820771512896E-20, 0.0,
    -1.3629226091721106E-20, 0.0, -1.3007166719410521E-20, 0.0,
    -1.2399493984197206E-20, 0.0, -1.1854361045976006E-20, 0.0,
    -1.1326920035844178E-20, 0.0, -1.0818246828455442E-20, 0.0,
    -1.0329466778606514E-20, 0.0, -9.81453410498295E-21, 0.0,
    -9.3205110584021569E-21, 0.0, -8.8014121060196283E-21, 0.0,
    -8.2571371789020348E-21, 0.0, -7.7820276415880309E-21, 0.0,
    -7.2842899807171735E-21, 0.0, -6.858292720026285E-21, 0.0,
    -6.4594762292515917E-21, 0.0, -6.0419407258588711E-21, 0.0,
    -5.652867994356805E-21, 0.0, -5.340793661861757E-21, 0.0,
    -4.9667597030954945E-21, 0.0, -4.5766131562798282E-21, 0.0,
    -4.1703407005413457E-21, 0.0, -3.7479314296713275E-21, 0.0,
    -3.3565880614471927E-21, 0.0, -3.0448633616961791E-21, 0.0,
    -2.6738133371297175E-21, 0.0, -2.28929651439108E-21, 0.0,
    -1.9857322725826055E-21, 0.0, -1.6241793242404339E-21, 0.0,
    -1.3449217054015347E-21, 0.0, -1.0562308797365486E-21, 0.0,
    -7.5810527562409638E-22, 0.0, -4.9775525335532007E-22, 0.0,
    -2.2931654186668052E-22, 0.0, 0.0, 0.0, -1.694425918652343E-20, 0.0,
    -1.639129019290491E-20, 0.0, -1.5854121054857711E-20, 0.0,
    -1.5332805492683754E-20, 0.0, -1.4827041095839743E-20, 0.0,
    -1.4199234849525085E-20, 0.0, -1.3629036944790192E-20, 0.0,
    -1.3026511445432821E-20, 0.0, -1.2436780074014368E-20, 0.0,
    -1.1860584010077118E-20, 0.0, -1.1344637891610475E-20, 0.0,
    -1.0845368261762612E-20, 0.0, -1.0363790560004119E-20, 0.0,
    -9.90098066098872E-21, 0.0, -9.412200611139792E-21, 0.0,
    -8.9431312458895649E-21, 0.0, -8.4491081993087716E-21, 0.0,
    -7.930009246926243E-21, 0.0, -7.4774609365553215E-21, 0.0,
    -7.0023513992413177E-21, 0.0, -6.5963403551171315E-21, 0.0,
    -6.2162064027995791E-21, 0.0, -5.8173899120248865E-21, 0.0,
    -5.4457177170055019E-21, 0.0, -5.1483716022501079E-21, 0.0,
    -4.7904339613817239E-21, 0.0, -4.4164000026154614E-21, 0.0,
    -4.0262534557997951E-21, 0.0, -3.6199810000613126E-21, 0.0,
    -3.2434350375646304E-21, 0.0, -2.9438182860871677E-21, 0.0,
    -2.586230277962818E-21, 0.0, -2.2151802533963565E-21, 0.0,
    -1.922390047404391E-21, 0.0, -1.5729624972225807E-21, 0.0,
    -1.3031361656270811E-21, 0.0, -1.0238785467881819E-21, 0.0,
    -7.3518772112319583E-22, 0.0, -4.8292542538407974E-22, 0.0,
    -2.2257540311530343E-22, 0.0, 0.0, 0.0, -1.613237775281584E-20, 0.0,
    -1.5608806767831609E-20, 0.0, -1.510035285483615E-20, 0.0,
    -1.4607698797412013E-20, 0.0, -1.4130898315861114E-20, 0.0,
    -1.3536103757770981E-20, 0.0, -1.2997327672702447E-20, 0.0,
    -1.2427129767967552E-20, 0.0, -1.1869119349233243E-20, 0.0,
    -1.1323903058437851E-20, 0.0, -1.0836737155746723E-20, 0.0,
    -1.036530611790314E-20, 0.0, -9.9105515686783371E-21, 0.0,
    -9.4734889475429053E-21, 0.0, -9.0106790485275064E-21, 0.0,
    -8.5664140793016383E-21, 0.0, -8.0973447140514112E-21, 0.0,
    -7.6033216674706179E-21, 0.0, -7.1732528763342108E-21, 0.0,
    -6.72070456596329E-21, 0.0, -6.334625189895407E-21, 0.0,
    -5.9731292263942816E-21, 0.0, -5.5929952740767292E-21, 0.0,
    -5.2386938639250974E-21, 0.0, -4.9560518301518343E-21, 0.0,
    -4.6141906347733795E-21, 0.0, -4.2562529939049956E-21, 0.0,
    -3.882219035138733E-21, 0.0, -3.4920724883230667E-21, 0.0,
    -3.130315113207645E-21, 0.0, -2.8427993119570843E-21, 0.0,
    -2.4986674798565608E-21, 0.0, -2.1410794717322112E-21, 0.0,
    -1.8590596084118708E-21, 0.0, -1.5217543217968447E-21, 0.0,
    -1.2613569328611559E-21, 0.0, -9.9153060126565638E-22, 0.0,
    -7.1227298242675714E-22, 0.0, -4.6809723738483164E-22, 0.0,
    -2.1583494164571555E-22, 0.0, 0.0, 0.0 };

  static const real_T b_Kx[16] = { 3.1318006518999737E-5, -0.004029115084296357,
    -1.5896620810323617E-6, 0.25581399458364129, 2.5616810117169321E-5,
    -0.0038116431942989688, -1.5038599110802808E-6, 0.24187957586388067,
    2.0949756573560378E-5, -0.0035999465218981876, -1.4203363170017996E-6,
    0.22834311647289585, 1.7129387534194823E-5, -0.003394118278716256,
    -1.3391280748577397E-6, 0.21520458367810949 };

  static const real_T b_Ku1[4] = { 0.059770030133573591, 0.057266707425251792,
    0.054775481505236624, 0.052298838194675505 };

  static const real_T d_a[16] = { 0.81873075307798171, 7.9960268863730558E-6,
    -0.020266516340000176, 0.0, -0.090634616406701243, 0.99998194235173521,
    0.045768433354266773, 0.0, -3.5759319333468191E-5, -7.1245318434864537E-9,
    1.0000180576482651, 0.0, 0.0, 0.0, 0.0, 1.0 };

  static const real_T c_a[4] = { -1.1168314590257729, -0.63245504018285237,
    -0.0013713976378484922, 0.0 };

  static const real_T b_a[8] = { -4.4588576235895694E-18, -0.0013949226148762242,
    3.5355336307537657, 0.0, 0.0, 0.0, 0.0, 0.0 };

  static const real_T a[8] = { -0.28835920047414421, 0.5946533266720212,
    3.6967671444930095, 0.0089491794894273752, 0.007793410548302261,
    -0.056584183908862225, -0.016865406539244589, 0.094687375766569493 };

  /* MATLAB Function: '<S1>/DataTypeConversion_reldist' incorporates:
   *  Inport: '<Root>/Range'
   */
  MPC_sub_DataTypeConversion_dmin(MPC_sub_U.Range, &rtb_y_g1);

  /* MATLAB Function: '<S1>/DataTypeConversion_vego' incorporates:
   *  Inport: '<Root>/Velocity'
   */
  MPC_sub_DataTypeConversion_dmin(MPC_sub_U.Egoval, &rtb_y_k);

  /* MATLAB Function: '<S1>/DataTypeConversion_L0' incorporates:
   *  Constant: '<S1>/Default spacing constant'
   */
  MPC_sub_DataTypeConversion_L0(0.0, &rtb_y_j);

  /* MATLAB Function: '<S1>/DataTypeConversion_vset' incorporates:
   *  Inport: '<Root>/FC_velocity'
   */
  MPC_sub_DataTypeConversion_dmin(MPC_sub_U.FC_velocity, &rtb_y);

  /* MATLAB Function: '<S1>/DataTypeConversion_vlead' incorporates:
   *  Inport: '<Root>/FC_velocity'
   *  Inport: '<Root>/Velocity'
   *  Sum: '<Root>/Add'
   *  Sum: '<S1>/Sum6'
   */
  MPC_sub_DataTypeConversion_dmin(MPC_sub_U.Egoval + (MPC_sub_U.Egoval -
    MPC_sub_U.FC_velocity), &rtb_y_n);

  /* MATLAB Function: '<S1>/DataTypeConversion_amin' incorporates:
   *  Constant: '<S1>/Minimum longitudinal acceleration constant'
   */
  MPC_sub_DataTypeConversion_L0(-2.0, &rtb_y_ea);

  /* MATLAB Function: '<S1>/DataTypeConversion_amax' incorporates:
   *  Constant: '<S1>/Maximum longitudinal acceleration constant'
   */
  MPC_sub_DataTypeConversion_L0(3.0, &rtb_y_d);

  /* SignalConversion generated from: '<S35>/ SFunction ' incorporates:
   *  Constant: '<Root>/Constant1'
   *  Constant: '<S1>/Minimum velocity constant'
   *  Inport: '<Root>/Velocity'
   *  MATLAB Function: '<S1>/DataTypeConversion_dmin'
   *  MATLAB Function: '<S34>/optimizer'
   *  Product: '<S1>/Product2'
   */
  MPC_sub_DataTypeConversion_dmin(MPC_sub_U.Egoval * 0.5,
    &rtb_TmpSignalConversionAtSFun_k[0]);
  rtb_TmpSignalConversionAtSFun_k[1] = 0.0;

  /* SignalConversion generated from: '<S35>/ SFunction ' incorporates:
   *  Constant: '<S1>/Maximum velocity constant'
   *  Constant: '<S1>/Unconstrained'
   *  MATLAB Function: '<S34>/optimizer'
   */
  rtb_TmpSignalConversionAtSFun_p[0] = 0;
  rtb_TmpSignalConversionAtSFun_p[1] = 50;

  /* MATLAB Function: '<S34>/optimizer' incorporates:
   *  Memory: '<S14>/last_x'
   *  SignalConversion generated from: '<S35>/ SFunction '
   */
  memset(&vseq[0], 0, 82U * sizeof(real_T));
  for (i = 0; i < 41; i++) {
    vseq[(i << 1) + 1] = 1.0;
  }

  for (i = 0; i < 40; i++) {
    d_i = i << 1;
    rseq[d_i] = rtb_y_j * 0.02;
    rseq[d_i + 1] = rtb_y * 0.02;
  }

  for (i = 0; i < 41; i++) {
    vseq[i << 1] = MPC_sub_RMDscale * rtb_y_n;
  }

  rtb_y_j = vseq[0];
  rtb_y = vseq[1];
  xk[0] = MPC_sub_DW.last_x_PreviousInput[0];
  xk[1] = MPC_sub_DW.last_x_PreviousInput[1];
  xk[2] = MPC_sub_DW.last_x_PreviousInput[2];
  xk[3] = MPC_sub_DW.last_x_PreviousInput[3];

  /* SignalConversion generated from: '<S35>/ SFunction ' incorporates:
   *  MATLAB Function: '<S34>/optimizer'
   */
  ymax_incr[0] = rtb_y_g1 * 0.02;
  ymax_incr[1] = rtb_y_k * 0.02;

  /* MATLAB Function: '<S34>/optimizer' incorporates:
   *  Memory: '<S14>/Memory'
   *  UnitDelay: '<S14>/last_mv'
   */
  for (i = 0; i < 2; i++) {
    y_innov[i] = ymax_incr[i] - ((((f_a[i + 2] * xk[1] + f_a[i] * xk[0]) + f_a[i
      + 4] * xk[2]) + f_a[i + 6] * xk[3]) + (0.0 * rtb_y + 0.0 * rtb_y_j));
  }

  for (i = 0; i < 4; i++) {
    rtb_xest[i] = (e_a[i + 4] * y_innov[1] + e_a[i] * y_innov[0]) + xk[i];
  }

  ymax_incr_flag[0] = false;
  ymax_incr[0] = 0.0;
  ymin_incr_flag[0] = false;
  ymin_incr[0] = 0.0;
  ymax_incr_flag[1] = false;
  ymax_incr[1] = 0.0;
  ymin_incr_flag[1] = false;
  ymin_incr[1] = 0.0;
  umax_incr_flag = false;
  rtb_y_g1 = 0.0;
  umin_incr_flag = false;
  rtb_y_k = 0.0;
  for (d_i = 0; d_i < 128; d_i++) {
    real_T b_Mlim;
    uint8_T b_Mrows;
    b_Mlim = b_Mlim_0[d_i];
    b_Mv[d_i] = 0.0;
    for (i = 0; i < 82; i++) {
      b_Mv[d_i] += b_Mv_0[(i << 7) + d_i] * vseq[i];
    }

    rtb_y_n = -((((((b_Mx[d_i + 128] * rtb_xest[1] + b_Mx[d_i] * rtb_xest[0]) +
                    b_Mx[d_i + 256] * rtb_xest[2]) + b_Mx[d_i + 384] * rtb_xest
                   [3]) + b_Mlim) + b_Mu1[d_i] * MPC_sub_DW.last_mv_DSTATE) +
                b_Mv[d_i]);
    b_Mrows = b_Mrows_0[d_i];
    if (b_Mrows <= 80) {
      boolean_T b_Del_Save_Flag0;
      i = (b_Mrows - (((b_Mrows - 1) >> 1) << 1)) - 1;
      b_Del_Save_Flag0 = ymax_incr_flag[i];
      if (!ymax_incr_flag[i]) {
        b_Mlim = -(0.02 * (real_T)rtb_TmpSignalConversionAtSFun_p[i]) - (-b_Mlim);
        b_Del_Save_Flag0 = true;
      } else {
        b_Mlim = ymax_incr[i];
      }

      ymax_incr[i] = b_Mlim;
      ymax_incr_flag[i] = b_Del_Save_Flag0;
      rtb_y_n += b_Mlim;
    } else if (b_Mrows <= 160) {
      boolean_T b_Del_Save_Flag0;
      i = (b_Mrows - (((b_Mrows - 81) >> 1) << 1)) - 81;
      b_Del_Save_Flag0 = ymin_incr_flag[i];
      if (!ymin_incr_flag[i]) {
        b_Mlim = 0.02 * rtb_TmpSignalConversionAtSFun_k[i] - (-b_Mlim);
        b_Del_Save_Flag0 = true;
      } else {
        b_Mlim = ymin_incr[i];
      }

      ymin_incr[i] = b_Mlim;
      ymin_incr_flag[i] = b_Del_Save_Flag0;
      rtb_y_n += b_Mlim;
    } else if (b_Mrows <= 200) {
      if (!umax_incr_flag) {
        rtb_y_g1 = -(MPC_sub_RMVscale * rtb_y_d) - (-b_Mlim);
        umax_incr_flag = true;
      }

      rtb_y_n += rtb_y_g1;
    } else {
      if (!umin_incr_flag) {
        rtb_y_k = MPC_sub_RMVscale * rtb_y_ea - (-b_Mlim);
        umin_incr_flag = true;
      }

      rtb_y_n += rtb_y_k;
    }

    Bc[d_i] = rtb_y_n;
  }

  for (i = 0; i < 5; i++) {
    f[i] = 0.0;
  }

  for (d_i = 0; d_i < 4; d_i++) {
    rtb_y_ea = 0.0;
    for (i = 0; i < 80; i++) {
      rtb_y_ea += b_Kr[80 * d_i + i] * rseq[i];
    }

    rtb_y_d = 0.0;
    for (i = 0; i < 82; i++) {
      rtb_y_d += b_Kv[82 * d_i + i] * vseq[i];
    }

    i = d_i << 2;
    f[d_i] = (((((b_Kx[i + 1] * rtb_xest[1] + b_Kx[i] * rtb_xest[0]) + b_Kx[i +
                 2] * rtb_xest[2]) + b_Kx[i + 3] * rtb_xest[3]) + rtb_y_ea) +
              b_Ku1[d_i] * MPC_sub_DW.last_mv_DSTATE) + rtb_y_d;
  }

  for (i = 0; i < 128; i++) {
    iAnew[i] = MPC_sub_DW.Memory_PreviousInput_f[i];
  }

  MPC_sub_qpkwik(b_Linv, b_Hinv, f, b_Ac, Bc, iAnew, 532, 1.0E-6, zopt, b_Mv,
                 &rtb_y_ea);
  for (i = 0; i < 128; i++) {
    MPC_sub_DW.Memory_PreviousInput_f[i] = (iAnew[i] != 0);
  }

  rtb_y_ea = rt_roundd_snf(rtb_y_ea);
  if (rtb_y_ea < 2.147483648E+9) {
    if (rtb_y_ea >= -2.147483648E+9) {
      i = (int32_T)rtb_y_ea;
    } else {
      i = MIN_int32_T;
    }

    if (rtb_y_ea >= -2.147483648E+9) {
      d_i = (int32_T)rtb_y_ea;
    } else {
      d_i = MIN_int32_T;
    }
  } else {
    i = MAX_int32_T;
    d_i = MAX_int32_T;
  }

  if ((i < 0) || (d_i == 0)) {
    for (i = 0; i < 5; i++) {
      zopt[i] = 0.0;
    }
  }

  MPC_sub_DW.last_mv_DSTATE += zopt[0];

  /* Gain: '<S14>/umin_scale1' incorporates:
   *  MATLAB Function: '<S34>/optimizer'
   */
  rtb_y_ea = 5.0 * MPC_sub_DW.last_mv_DSTATE;

  /* Outport: '<Root>/brake' incorporates:
   *  MATLAB Function: '<Root>/MATLAB Function1'
   */
  MPC_sub_Y.brake = 0.0;

  /* MATLAB Function: '<Root>/MATLAB Function1' incorporates:
   *  Inport: '<Root>/Range'
   *  Memory: '<Root>/Memory'
   *  Memory: '<Root>/Memory1'
   */
  MPC_sub_Y.target_gear = MPC_sub_DW.Memory1_PreviousInput;
  if ((MPC_sub_U.Range <= 45.0) && (MPC_sub_DW.Memory1_PreviousInput > 4.0)) {
    MPC_sub_Y.target_gear = 4.0;
  } else if ((MPC_sub_U.Range <= 16.0) && (MPC_sub_DW.Memory1_PreviousInput >
              3.0)) {
    MPC_sub_Y.target_gear = 3.0;
  }

  if (MPC_sub_U.Range <= 12.0) {
    /* Outport: '<Root>/brake' */
    MPC_sub_Y.brake = 40.0;

    /* Outport: '<Root>/throttle' */
    MPC_sub_Y.throttle = 0.0;
    MPC_sub_Y.target_gear = 1.0;
  } else {
    if (rtb_y_ea >= 0.0) {
      if (MPC_sub_U.Range < 20.0) {
        /* Outport: '<Root>/throttle' */
        MPC_sub_Y.throttle = 0.0;
        if ((MPC_sub_DW.Memory_PreviousInput < 3000.0) &&
            (MPC_sub_DW.Memory1_PreviousInput > 1.0)) {
          MPC_sub_Y.target_gear = MPC_sub_DW.Memory1_PreviousInput - 1.0;
        } else {
          MPC_sub_Y.target_gear = MPC_sub_DW.Memory1_PreviousInput;
        }
      } else {
        /* Outport: '<Root>/throttle' */
        MPC_sub_Y.throttle = fmin(100.0, rtb_y_ea * 18.0);
        if ((MPC_sub_DW.Memory_PreviousInput > 4200.0) &&
            (MPC_sub_DW.Memory1_PreviousInput < 6.0)) {
          MPC_sub_Y.target_gear = MPC_sub_DW.Memory1_PreviousInput + 1.0;
        } else if ((MPC_sub_DW.Memory_PreviousInput < 2000.0) &&
                   (MPC_sub_DW.Memory1_PreviousInput > 1.0)) {
          MPC_sub_Y.target_gear = MPC_sub_DW.Memory1_PreviousInput - 1.0;
        }
      }
    } else {
      /* Outport: '<Root>/throttle' */
      MPC_sub_Y.throttle = 0.0;
      rtb_y_d = (50.0 - MPC_sub_U.Range) * 20.0;
      if (rtb_y_d < 0.0) {
        rtb_y_d = 0.0;
      }

      rtb_y_d += 2500.0 - rtb_y_ea * 800.0;
      if (rtb_y_d > 5500.0) {
        rtb_y_d = 5500.0;
      }

      if ((MPC_sub_DW.Memory_PreviousInput < rtb_y_d) &&
          (MPC_sub_DW.Memory1_PreviousInput > 1.0)) {
        if (MPC_sub_DW.Memory_PreviousInput * 1.3 < 6000.0) {
          MPC_sub_Y.target_gear = MPC_sub_DW.Memory1_PreviousInput - 1.0;
        }
      } else {
        MPC_sub_Y.target_gear = MPC_sub_DW.Memory1_PreviousInput;
      }

      if (rtb_y_ea < -1.5) {
        /* Outport: '<Root>/brake' */
        MPC_sub_Y.brake = fmin(30.0, (fabs(rtb_y_ea) - 1.5) * 10.0);
      } else {
        /* Outport: '<Root>/brake' */
        MPC_sub_Y.brake = 0.0;
      }
    }

    if (MPC_sub_Y.target_gear < 1.0) {
      MPC_sub_Y.target_gear = 1.0;
    }

    if (MPC_sub_Y.target_gear > 6.0) {
      MPC_sub_Y.target_gear = 6.0;
    }
  }

  /* Outport: '<Root>/drive_mode' incorporates:
   *  MATLAB Function: '<Root>/MATLAB Function1'
   */
  MPC_sub_Y.drive_mode = 1.0;

  /* MATLAB Function: '<S1>/DataTypeConversion_atrack' incorporates:
   *  Constant: '<S1>/External control signal constant'
   */
  MPC_sub_DataTypeConversion_L0(0.0, &rtb_y_ea);
  for (i = 0; i < 4; i++) {
    /* Update for Memory: '<S14>/last_x' incorporates:
     *  MATLAB Function: '<S34>/optimizer'
     */
    MPC_sub_DW.last_x_PreviousInput[i] = (((((d_a[i + 4] * xk[1] + d_a[i] * xk[0])
      + d_a[i + 8] * xk[2]) + d_a[i + 12] * xk[3]) + c_a[i] *
      MPC_sub_DW.last_mv_DSTATE) + (0.0 * rtb_y + b_a[i] * rtb_y_j)) + (a[i + 4]
      * y_innov[1] + a[i] * y_innov[0]);
  }

  /* Update for Memory: '<Root>/Memory' incorporates:
   *  Inport: '<Root>/RPM'
   */
  MPC_sub_DW.Memory_PreviousInput = MPC_sub_U.RPM;

  /* Update for Memory: '<Root>/Memory1' incorporates:
   *  Inport: '<Root>/GEAR'
   */
  MPC_sub_DW.Memory1_PreviousInput = MPC_sub_U.GEAR;
}

/* Model initialize function */
void MPC_sub_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* InitializeConditions for Memory: '<Root>/Memory' */
  MPC_sub_DW.Memory_PreviousInput = 800.0;

  /* InitializeConditions for Memory: '<Root>/Memory1' */
  MPC_sub_DW.Memory1_PreviousInput = 1.0;
}

/* Model terminate function */
void MPC_sub_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
