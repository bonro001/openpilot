#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3155080755332201564);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7140681236974773007);
void pose_H_mod_fun(double *state, double *out_4209820754244777954);
void pose_f_fun(double *state, double dt, double *out_2263301953707737938);
void pose_F_fun(double *state, double dt, double *out_7257766148590477576);
void pose_h_4(double *state, double *unused, double *out_7633018624863773614);
void pose_H_4(double *state, double *unused, double *out_1638261052507180767);
void pose_h_10(double *state, double *unused, double *out_230669297667663845);
void pose_H_10(double *state, double *unused, double *out_8628795544118898032);
void pose_h_13(double *state, double *unused, double *out_9003270586824435589);
void pose_H_13(double *state, double *unused, double *out_1574012772825152034);
void pose_h_14(double *state, double *unused, double *out_3572350949994399888);
void pose_H_14(double *state, double *unused, double *out_2324979803832303762);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}