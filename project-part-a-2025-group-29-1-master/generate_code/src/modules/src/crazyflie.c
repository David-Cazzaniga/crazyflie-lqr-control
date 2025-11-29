/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: crazyflie.c
 *
 * Code generated for Simulink model 'crazyflie'.
 *
 * Model version                  : 11.52
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Thu May 15 16:43:52 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "crazyflie.h"
#include <math.h>
#include "rtwtypes.h"

/* Block signals and states (default storage) */
DW_crazyflie_T crazyflie_DW;

/* External inputs (root inport signals with default storage) */
ExtU_crazyflie_T crazyflie_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_crazyflie_T crazyflie_Y;

/* Model step function */
void crazyflie_step(void)
{
  real_T rtb_Sum1_0[5];
  real_T rtb_Add[4];
  real_T denAccum;
  real_T denAccum_0;
  real_T tmp;
  int32_T i;
  int32_T i_0;

  /* DiscreteTransferFcn: '<S2>/Highpass' incorporates:
   *  DiscreteIntegrator: '<S2>/Discrete-Time Integrator'
   */
  denAccum = crazyflie_DW.DiscreteTimeIntegrator_DSTATE - -0.65143905753105547 *
    crazyflie_DW.Highpass_states;

  /* DiscreteTransferFcn: '<S2>/Highpass1' incorporates:
   *  DiscreteIntegrator: '<S2>/Discrete-Time Integrator1'
   */
  denAccum_0 = crazyflie_DW.DiscreteTimeIntegrator1_DSTATE -
    -0.65143905753105547 * crazyflie_DW.Highpass1_states;

  /* SignalConversion generated from: '<S1>/Gain3' incorporates:
   *  Constant: '<Root>/Constant3'
   *  DiscreteTransferFcn: '<S2>/Highpass'
   *  DiscreteTransferFcn: '<S2>/Highpass1'
   *  DiscreteTransferFcn: '<S2>/Lowpass'
   *  DiscreteTransferFcn: '<S2>/Lowpass1'
   *  Gain: '<S1>/Gain4'
   *  Gain: '<S1>/Gain5'
   *  Inport: '<Root>/Gyro_x'
   *  Inport: '<Root>/Gyro_y'
   *  Inport: '<Root>/Gyro_z'
   *  Sum: '<S1>/Sum1'
   *  Sum: '<S1>/Sum2'
   *  Sum: '<S1>/Sum3'
   *  Sum: '<S2>/Sum10'
   *  Sum: '<S2>/Sum11'
   */
  rtb_Sum1_0[0] = 0.0 - (0.34856094246894453 * crazyflie_DW.Lowpass_states +
    (denAccum - crazyflie_DW.Highpass_states));
  rtb_Sum1_0[1] = 0.0 - (0.34856094246894453 * crazyflie_DW.Lowpass1_states +
    (denAccum_0 - crazyflie_DW.Highpass1_states));
  rtb_Sum1_0[2] = -crazyflie_U.Gyro_x;
  rtb_Sum1_0[3] = -crazyflie_U.Gyro_y;
  rtb_Sum1_0[4] = 0.0 - crazyflie_U.Gyro_z;
  for (i = 0; i < 4; i++) {
    /* Gain: '<S1>/Gain3' */
    tmp = 0.0;
    for (i_0 = 0; i_0 < 5; i_0++) {
      tmp += crazyflie_ConstP.Gain3_Gain[(i_0 << 2) + i] * rtb_Sum1_0[i_0];
    }

    /* Sum: '<S1>/Add' incorporates:
     *  Constant: '<Root>/Constant2'
     *  Gain: '<S1>/Gain3'
     *  Gain: '<S1>/Thrust converter'
     */
    rtb_Add[i] = 445368.67142371729 * tmp + 1000.0;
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

  /* Update for DiscreteTransferFcn: '<S2>/Lowpass' incorporates:
   *  Inport: '<Root>/Acc_y'
   *  Inport: '<Root>/Acc_z'
   *  MATLAB Function: '<S2>/MATLAB Function7'
   */
  /* MATLAB Function 'Subsystem/MATLAB Function6': '<S3>:1' */
  /* '<S3>:1:2' theta = atan2(-fx,sqrt(fy^2 +fz^2))*180/pi; */
  /* MATLAB Function 'Subsystem/MATLAB Function7': '<S4>:1' */
  /* '<S4>:1:2' phi = atan2(fy,fz)*180/pi; */
  crazyflie_DW.Lowpass_states = atan2(crazyflie_U.Acc_y, crazyflie_U.Acc_z) *
    180.0 / 3.1415926535897931 - -0.65143905753105547 *
    crazyflie_DW.Lowpass_states;

  /* Update for DiscreteIntegrator: '<S2>/Discrete-Time Integrator' incorporates:
   *  Inport: '<Root>/Gyro_y'
   */
  crazyflie_DW.DiscreteTimeIntegrator_DSTATE += 0.001 * crazyflie_U.Gyro_y;

  /* Update for DiscreteTransferFcn: '<S2>/Highpass' */
  crazyflie_DW.Highpass_states = denAccum;

  /* Update for DiscreteTransferFcn: '<S2>/Lowpass1' incorporates:
   *  Inport: '<Root>/Acc_x'
   *  Inport: '<Root>/Acc_y'
   *  Inport: '<Root>/Acc_z'
   *  MATLAB Function: '<S2>/MATLAB Function6'
   */
  crazyflie_DW.Lowpass1_states = atan2(-crazyflie_U.Acc_x, sqrt
    (crazyflie_U.Acc_y * crazyflie_U.Acc_y + crazyflie_U.Acc_z *
     crazyflie_U.Acc_z)) * 180.0 / 3.1415926535897931 - -0.65143905753105547 *
    crazyflie_DW.Lowpass1_states;

  /* Update for DiscreteIntegrator: '<S2>/Discrete-Time Integrator1' incorporates:
   *  Inport: '<Root>/Gyro_x'
   */
  crazyflie_DW.DiscreteTimeIntegrator1_DSTATE += 0.001 * crazyflie_U.Gyro_x;

  /* Update for DiscreteTransferFcn: '<S2>/Highpass1' */
  crazyflie_DW.Highpass1_states = denAccum_0;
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
