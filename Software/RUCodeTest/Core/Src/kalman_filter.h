/*
 * kalman_filter.h
 *
 *  Created on: Dec 11, 2026
 *      Author: ahaan
 */

#ifndef SRC_KALMAN_FILTER_H_
#define SRC_KALMAN_FILTER_H_

#ifndef KALMAN_H
#define KALMAN_H

#include "arm_math.h"

/* State: x = [ h (m), v (m/s), a (m/s^2), b (m/s^2) ]
 * Meas : z = [ baro altitude (m), upward accel with gravity removed (m/s^2) ] */
typedef struct {
    float32_t x[4];       /* latest estimate                  */
    float32_t P[16];      /* latest error covariance (row-wise) */
    float32_t F[16];      /* state transition                 */
    float32_t Ft[16];     /* F transposed                     */
    float32_t Q[16];      /* process noise covariance         */
    float32_t r_baro;     /* barometer noise variance         */
    float32_t r_acc;      /* accelerometer noise variance     */
} KalmanFilter;

/* dt         : sample period (s)
 * q_jerk     : PSD of the white jerk, (m/s^3)^2/Hz
 * q_bias     : PSD driving the bias random walk, (m/s^2)^2/s
 * sigma_baro : barometer noise std dev (m)
 * sigma_acc  : accelerometer noise std dev (m/s^2)
 * h0         : first barometer altitude (m) */
void KF_Init(KalmanFilter *kf, float32_t dt,
             float32_t q_jerk, float32_t q_bias,
             float32_t sigma_baro, float32_t sigma_acc,
             float32_t h0);

void KF_Predict(KalmanFilter *kf);
void KF_Correct(KalmanFilter *kf, float32_t baro_alt, float32_t accel_up);

/* Call exactly once every dt */
void KF_Step(KalmanFilter *kf, float32_t baro_alt, float32_t accel_up);

#endif

#endif /* SRC_KALMAN_FILTER_H_ */
