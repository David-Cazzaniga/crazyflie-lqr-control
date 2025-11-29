/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: crazyflie.c
 *
 * Code generated for Simulink model 'crazyflie'.
 *
 * Model version                  : 11.53
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Sun May 18 22:40:54 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "crazyflie.h"
#include "rtwtypes.h"
#include <math.h>

/* Block signals and states (default storage) */
DW_crazyflie_T crazyflie_DW;

/* External inputs (root inport signals with default storage) */
ExtU_crazyflie_T crazyflie_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_crazyflie_T crazyflie_Y;

/* Forward declaration for local functions */
static real_T crazyflie_norm(const real_T x[3]);

/* Function for MATLAB Function: '<S1>/MATLAB Function' */
static real_T crazyflie_norm(const real_T x[3])
{
  real_T absxk;
  real_T scale;
  real_T t;
  real_T y;
  scale = 3.3121686421112381E-170;
  absxk = fabs(x[0]);
  if (absxk > 3.3121686421112381E-170) {
    y = 1.0;
    scale = absxk;
  } else {
    t = absxk / 3.3121686421112381E-170;
    y = t * t;
  }

  absxk = fabs(x[1]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  absxk = fabs(x[2]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  return scale * sqrt(y);
}

/* Model step function */
void crazyflie_step(void)
{
  real_T tmp[5];
  real_T rtb_Add[4];
  real_T rtb_Gain1[3];
  real_T absxk;
  real_T rtb_pose_est_idx_1;
  real_T scale;
  real_T t;
  int32_T i;
  int32_T i_0;

  /* SignalConversion generated from: '<S3>/ SFunction ' incorporates:
   *  Inport: '<Root>/Acc_x'
   *  Inport: '<Root>/Acc_y'
   *  Inport: '<Root>/Acc_z'
   *  MATLAB Function: '<S1>/MATLAB Function'
   */
  rtb_Gain1[0] = crazyflie_U.Acc_x;
  rtb_Gain1[1] = crazyflie_U.Acc_y;
  rtb_Gain1[2] = crazyflie_U.Acc_z;

  /* MATLAB Function: '<S1>/MATLAB Function' incorporates:
   *  Delay: '<S1>/Delay One Step'
   *  Gain: '<S1>/Gain'
   *  Inport: '<Root>/Acc_x'
   *  Inport: '<Root>/Acc_y'
   *  Inport: '<Root>/Acc_z'
   *  Inport: '<Root>/Gyro_x'
   *  Inport: '<Root>/Gyro_y'
   *  SampleTimeMath: '<S1>/Weighted Sample Time'
   *
   * About '<S1>/Weighted Sample Time':
   *  y = K where K = ( w * Ts )
   *   */
  /* MATLAB Function 'Complementary filter/MATLAB Function': '<S3>:1' */
  /* '<S3>:1:3' pose_est = zeros(3,1); */
  /* '<S3>:1:5' gamma = alpha / ( Ts + alpha ); */
  /* '<S3>:1:7' if norm(acc) ~= 0 */
  rtb_pose_est_idx_1 = crazyflie_norm(rtb_Gain1);
  if (rtb_pose_est_idx_1 != 0.0) {
    /* '<S3>:1:8' acc = acc / norm(acc); */
    rtb_Gain1[0] = crazyflie_U.Acc_x / rtb_pose_est_idx_1;
    rtb_Gain1[1] = crazyflie_U.Acc_y / rtb_pose_est_idx_1;
    rtb_Gain1[2] = crazyflie_U.Acc_z / rtb_pose_est_idx_1;
  }

  /*  Accelerometer */
  /* '<S3>:1:12' phi = atan2(acc(2), acc(3)); */
  /* '<S3>:1:13' theta = atan2(-acc(1), norm([acc(2), acc(3)])); */
  scale = 3.3121686421112381E-170;
  absxk = fabs(rtb_Gain1[1]);
  if (absxk > 3.3121686421112381E-170) {
    rtb_pose_est_idx_1 = 1.0;
    scale = absxk;
  } else {
    t = absxk / 3.3121686421112381E-170;
    rtb_pose_est_idx_1 = t * t;
  }

  absxk = fabs(rtb_Gain1[2]);
  if (absxk > scale) {
    t = scale / absxk;
    rtb_pose_est_idx_1 = rtb_pose_est_idx_1 * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    rtb_pose_est_idx_1 += t * t;
  }

  /* '<S3>:1:14' pose_acc = [phi theta 0]'; */
  /*  Gyro */
  /* '<S3>:1:17' phi   = old_est(1); */
  /* '<S3>:1:18' theta = old_est(2); */
  /* '<S3>:1:19' psi   = old_est(3); */
  /* '<S3>:1:21' pose_gyro = old_est + Ts * gyro; */
  /*  Complementary filter */
  /* '<S3>:1:24' pose_est = (1 - gamma) * pose_acc  + gamma * pose_gyro; */
  absxk = (0.017453292519943295 * crazyflie_U.Gyro_x * 0.001 +
           crazyflie_DW.DelayOneStep_DSTATE[0]) * 0.90909090909090917 +
    0.090909090909090828 * atan2(rtb_Gain1[1], rtb_Gain1[2]);
  rtb_pose_est_idx_1 = (0.017453292519943295 * crazyflie_U.Gyro_y * 0.001 +
                        crazyflie_DW.DelayOneStep_DSTATE[1]) *
    0.90909090909090917 + atan2(-rtb_Gain1[0], scale * sqrt(rtb_pose_est_idx_1))
    * 0.090909090909090828;

  /* SignalConversion generated from: '<S2>/Gain3' incorporates:
   *  Constant: '<Root>/Constant3'
   *  Gain: '<S1>/Gain1'
   *  Gain: '<S2>/Gain4'
   *  Gain: '<S2>/Gain5'
   *  Inport: '<Root>/Gyro_x'
   *  Inport: '<Root>/Gyro_y'
   *  Inport: '<Root>/Gyro_z'
   *  Sum: '<S2>/Sum1'
   *  Sum: '<S2>/Sum2'
   *  Sum: '<S2>/Sum3'
   */
  tmp[0] = 0.0 - 57.295779513082323 * absxk;
  tmp[1] = 10.0 - 57.295779513082323 * rtb_pose_est_idx_1;
  tmp[2] = -crazyflie_U.Gyro_x;
  tmp[3] = -crazyflie_U.Gyro_y;
  tmp[4] = 0.0 - crazyflie_U.Gyro_z;
  for (i = 0; i < 4; i++) {
    /* Gain: '<S2>/Gain3' */
    scale = 0.0;
    for (i_0 = 0; i_0 < 5; i_0++) {
      scale += crazyflie_ConstP.Gain3_Gain[(i_0 << 2) + i] * tmp[i_0];
    }

    /* Sum: '<S2>/Add' incorporates:
     *  Constant: '<Root>/Constant2'
     *  Gain: '<S2>/Gain3'
     *  Gain: '<S2>/Thrust converter'
     */
    rtb_Add[i] = 445368.67142371729 * scale + 1000.0;
  }

  /* DataTypeConversion: '<Root>/ToUint16' */
  if (rtb_Add[0] < 65536.0) {
    if (rtb_Add[0] >= 0.0) {
      /* Outport: '<Root>/Motor_1' */
      crazyflie_Y.Motor_1 = (uint16_T)rtb_Add[0];
    } else {
      /* Outport: '<Root>/Motor_1' */
      crazyflie_Y.Motor_1 = 0U;
    }
  } else {
    /* Outport: '<Root>/Motor_1' */
    crazyflie_Y.Motor_1 = MAX_uint16_T;
  }

  /* End of DataTypeConversion: '<Root>/ToUint16' */

  /* DataTypeConversion: '<Root>/ToUint16_1' */
  if (rtb_Add[1] < 65536.0) {
    if (rtb_Add[1] >= 0.0) {
      /* Outport: '<Root>/Motor_2' */
      crazyflie_Y.Motor_2 = (uint16_T)rtb_Add[1];
    } else {
      /* Outport: '<Root>/Motor_2' */
      crazyflie_Y.Motor_2 = 0U;
    }
  } else {
    /* Outport: '<Root>/Motor_2' */
    crazyflie_Y.Motor_2 = MAX_uint16_T;
  }

  /* End of DataTypeConversion: '<Root>/ToUint16_1' */

  /* DataTypeConversion: '<Root>/ToUint16_2' */
  if (rtb_Add[2] < 65536.0) {
    if (rtb_Add[2] >= 0.0) {
      /* Outport: '<Root>/Motor_3' */
      crazyflie_Y.Motor_3 = (uint16_T)rtb_Add[2];
    } else {
      /* Outport: '<Root>/Motor_3' */
      crazyflie_Y.Motor_3 = 0U;
    }
  } else {
    /* Outport: '<Root>/Motor_3' */
    crazyflie_Y.Motor_3 = MAX_uint16_T;
  }

  /* End of DataTypeConversion: '<Root>/ToUint16_2' */

  /* DataTypeConversion: '<Root>/ToUint16_3' */
  if (rtb_Add[3] < 65536.0) {
    if (rtb_Add[3] >= 0.0) {
      /* Outport: '<Root>/Motor_4' */
      crazyflie_Y.Motor_4 = (uint16_T)rtb_Add[3];
    } else {
      /* Outport: '<Root>/Motor_4' */
      crazyflie_Y.Motor_4 = 0U;
    }
  } else {
    /* Outport: '<Root>/Motor_4' */
    crazyflie_Y.Motor_4 = MAX_uint16_T;
  }

  /* End of DataTypeConversion: '<Root>/ToUint16_3' */

  /* Update for Delay: '<S1>/Delay One Step' incorporates:
   *  Gain: '<S1>/Gain'
   *  Inport: '<Root>/Gyro_z'
   *  MATLAB Function: '<S1>/MATLAB Function'
   *  SampleTimeMath: '<S1>/Weighted Sample Time'
   *
   * About '<S1>/Weighted Sample Time':
   *  y = K where K = ( w * Ts )
   *   */
  crazyflie_DW.DelayOneStep_DSTATE[0] = absxk;
  crazyflie_DW.DelayOneStep_DSTATE[1] = rtb_pose_est_idx_1;
  crazyflie_DW.DelayOneStep_DSTATE[2] = (0.017453292519943295 *
    crazyflie_U.Gyro_z * 0.001 + crazyflie_DW.DelayOneStep_DSTATE[2]) *
    0.90909090909090917;
}

/* Model initialize function */
void crazyflie_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void crazyflie_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
