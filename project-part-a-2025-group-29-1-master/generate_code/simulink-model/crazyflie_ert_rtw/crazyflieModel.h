/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: crazyflieModel.h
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

#ifndef crazyflieModel_h_
#define crazyflieModel_h_
#include <stdbool.h>
#include <stdint.h>
#define EMERGENCY_STOP_TIMEOUT_DISABLED (-1)

void crazyflieModelInit(StateEstimatorType estimator);
bool crazyflieModelTest(void);

#endif                                 /* crazyflieModel_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
