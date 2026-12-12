/*
 * kalman_filter.c
 *
 *  Created on: Dec 9, 2026
 *      Author: ahaan
 */
/* Assumptions:
 * Dynamical force disturbances on the rocket, during a sample period, can be taken to be Gaussian white noise.
 * The bias of the accelerometer can be modelled as a continuous random walk, with each step decided via a mean-0 Gaussian.
 * Barometer noise is white Gaussian.
 * Accelerometer noise is white Gaussian.
 * The random variable representing dynamical force disturbances at any sample instant is independent of the bias driver variable.
 */
#include "kalman_filter.h"
#include <string.h>

/* H = [1 0 0 0; 0 0 1 1] and its transpose */
static float32_t H_d[8]  = { 1, 0, 0, 0,
                             0, 0, 1, 1 };
static float32_t Ht_d[8] = { 1, 0,
                             0, 0,
                             0, 1,
                             0, 1 };

/* Wrap a plain array as a CMSIS-DSP matrix */
#define MAT(r, c, data) { (r), (c), (data) }

void KF_Init(KalmanFilter *kf, float32_t dt,
             float32_t q_jerk, float32_t q_bias,
             float32_t sigma_baro, float32_t sigma_acc,
             float32_t h0)
{
    memset(kf, 0, sizeof(*kf));

    const float32_t dt2 = dt * dt;
    const float32_t dt3 = dt2 * dt;
    const float32_t dt4 = dt3 * dt;
    const float32_t dt5 = dt4 * dt;

    const float32_t F[16] = {
        1.0f, dt,   0.5f * dt2, 0.0f,
        0.0f, 1.0f, dt,         0.0f,
        0.0f, 0.0f, 1.0f,       0.0f,
        0.0f, 0.0f, 0.0f,       1.0f };
    memcpy(kf->F, F, sizeof(F));

    arm_matrix_instance_f32 Fm  = MAT(4, 4, kf->F);
    arm_matrix_instance_f32 Ftm = MAT(4, 4, kf->Ft);
    arm_mat_trans_f32(&Fm, &Ftm);

    /* Discretised white-noise-on-jerk block + independent bias random walk */
    const float32_t Q[16] = {
        q_jerk * dt5 / 20.0f, q_jerk * dt4 / 8.0f, q_jerk * dt3 / 6.0f, 0.0f,
        q_jerk * dt4 / 8.0f,  q_jerk * dt3 / 3.0f, q_jerk * dt2 / 2.0f, 0.0f,
        q_jerk * dt3 / 6.0f,  q_jerk * dt2 / 2.0f, q_jerk * dt,         0.0f,
        0.0f,                 0.0f,                0.0f,                q_bias * dt };
    memcpy(kf->Q, Q, sizeof(Q));

    kf->r_baro = sigma_baro * sigma_baro;
    kf->r_acc  = sigma_acc * sigma_acc;

    /* Initial estimate and uncertainty (tune P0 to your start-up conditions) */
    kf->x[0]  = h0;
    kf->P[0]  = kf->r_baro;   /* altitude     */
    kf->P[5]  = 1.0f;         /* velocity     */
    kf->P[10] = 1.0f;         /* acceleration */
    kf->P[15] = 0.25f;        /* bias         */
}

/* x = F x
 * P = F P F' + Q */
void KF_Predict(KalmanFilter *kf)
{
    float32_t x_d[4], FP_d[16], FPFt_d[16];

    arm_matrix_instance_f32 F    = MAT(4, 4, kf->F);
    arm_matrix_instance_f32 Ft   = MAT(4, 4, kf->Ft);
    arm_matrix_instance_f32 Q    = MAT(4, 4, kf->Q);
    arm_matrix_instance_f32 P    = MAT(4, 4, kf->P);
    arm_matrix_instance_f32 x    = MAT(4, 1, kf->x);
    arm_matrix_instance_f32 xn   = MAT(4, 1, x_d);
    arm_matrix_instance_f32 FP   = MAT(4, 4, FP_d);
    arm_matrix_instance_f32 FPFt = MAT(4, 4, FPFt_d);

    arm_mat_mult_f32(&F, &x, &xn);       /* output must not alias input */
    memcpy(kf->x, x_d, sizeof(x_d));

    arm_mat_mult_f32(&F, &P, &FP);
    arm_mat_mult_f32(&FP, &Ft, &FPFt);
    arm_mat_add_f32(&FPFt, &Q, &P);
}

/* y = z - H x
 * S = H P H' + R
 * K = P H' S^-1
 * x = x + K y
 * P = (I-KH) P (I-KH)' + K R K'      (Joseph form) */
void KF_Correct(KalmanFilter *kf, float32_t baro_alt, float32_t accel_up)
{
    float32_t z_d[2] = { baro_alt, accel_up };
    float32_t Hx_d[2], y_d[2];
    float32_t PHt_d[8], S_d[4], Si_d[4], K_d[8], Ky_d[4], xn_d[4];
    float32_t KH_d[16], A_d[16], At_d[16], AP_d[16], APAt_d[16];
    float32_t R_d[4] = { kf->r_baro, 0.0f, 0.0f, kf->r_acc };
    float32_t KR_d[8], Kt_d[8], KRKt_d[16];

    arm_matrix_instance_f32 H    = MAT(2, 4, H_d);
    arm_matrix_instance_f32 Ht   = MAT(4, 2, Ht_d);
    arm_matrix_instance_f32 P    = MAT(4, 4, kf->P);
    arm_matrix_instance_f32 R    = MAT(2, 2, R_d);
    arm_matrix_instance_f32 x    = MAT(4, 1, kf->x);
    arm_matrix_instance_f32 z    = MAT(2, 1, z_d);
    arm_matrix_instance_f32 Hx   = MAT(2, 1, Hx_d);
    arm_matrix_instance_f32 y    = MAT(2, 1, y_d);
    arm_matrix_instance_f32 PHt  = MAT(4, 2, PHt_d);
    arm_matrix_instance_f32 S    = MAT(2, 2, S_d);
    arm_matrix_instance_f32 Si   = MAT(2, 2, Si_d);
    arm_matrix_instance_f32 K    = MAT(4, 2, K_d);
    arm_matrix_instance_f32 Ky   = MAT(4, 1, Ky_d);
    arm_matrix_instance_f32 xn   = MAT(4, 1, xn_d);
    arm_matrix_instance_f32 KH   = MAT(4, 4, KH_d);
    arm_matrix_instance_f32 A    = MAT(4, 4, A_d);
    arm_matrix_instance_f32 At   = MAT(4, 4, At_d);
    arm_matrix_instance_f32 AP   = MAT(4, 4, AP_d);
    arm_matrix_instance_f32 APAt = MAT(4, 4, APAt_d);
    arm_matrix_instance_f32 KR   = MAT(4, 2, KR_d);
    arm_matrix_instance_f32 Kt   = MAT(2, 4, Kt_d);
    arm_matrix_instance_f32 KRKt = MAT(4, 4, KRKt_d);

    /* Innovation (the "compare" step) */
    arm_mat_mult_f32(&H, &x, &Hx);
    arm_mat_sub_f32(&z, &Hx, &y);

    /* Innovation covariance */
    arm_mat_mult_f32(&P, &Ht, &PHt);
    arm_mat_mult_f32(&H, &PHt, &S);
    arm_mat_add_f32(&S, &R, &S);

    /* Closed-form 2x2 inverse */
    const float32_t det = S_d[0] * S_d[3] - S_d[1] * S_d[2];
    if (!(det > 0.0f)) {
        return;                          /* keep the prediction */
    }
    const float32_t inv = 1.0f / det;
    Si_d[0] =  S_d[3] * inv;
    Si_d[1] = -S_d[1] * inv;
    Si_d[2] = -S_d[2] * inv;
    Si_d[3] =  S_d[0] * inv;

    /* Gain and state update */
    arm_mat_mult_f32(&PHt, &Si, &K);
    arm_mat_mult_f32(&K, &y, &Ky);
    arm_mat_add_f32(&x, &Ky, &xn);
    memcpy(kf->x, xn_d, sizeof(xn_d));

    /* A = I - K H */
    arm_mat_mult_f32(&K, &H, &KH);
    for (int i = 0; i < 16; i++) {
        A_d[i] = -KH_d[i];
    }
    A_d[0]  += 1.0f;
    A_d[5]  += 1.0f;
    A_d[10] += 1.0f;
    A_d[15] += 1.0f;

    /* Covariance update */
    arm_mat_trans_f32(&A, &At);
    arm_mat_mult_f32(&A, &P, &AP);
    arm_mat_mult_f32(&AP, &At, &APAt);
    arm_mat_mult_f32(&K, &R, &KR);
    arm_mat_trans_f32(&K, &Kt);
    arm_mat_mult_f32(&KR, &Kt, &KRKt);
    arm_mat_add_f32(&APAt, &KRKt, &P);

    /* Remove round-off asymmetry */
    for (int r = 0; r < 4; r++) {
        for (int c = r + 1; c < 4; c++) {
            const float32_t m = 0.5f * (kf->P[4 * r + c] + kf->P[4 * c + r]);
            kf->P[4 * r + c] = m;
            kf->P[4 * c + r] = m;
        }
    }
}

void KF_Step(KalmanFilter *kf, float32_t baro_alt, float32_t accel_up)
{
    KF_Predict(kf);
    KF_Correct(kf, baro_alt, accel_up);
}

