#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_3209271088131142409);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8206702186338780525);
void car_H_mod_fun(double *state, double *out_8909768126612219508);
void car_f_fun(double *state, double dt, double *out_3497843224392401308);
void car_F_fun(double *state, double dt, double *out_5795939598410719719);
void car_h_25(double *state, double *unused, double *out_7100714493182813576);
void car_H_25(double *state, double *unused, double *out_283420099300017729);
void car_h_24(double *state, double *unused, double *out_8129252843070478932);
void car_H_24(double *state, double *unused, double *out_5029929426266526763);
void car_h_30(double *state, double *unused, double *out_4575194354176387104);
void car_H_30(double *state, double *unused, double *out_2234912859207230898);
void car_h_26(double *state, double *unused, double *out_3971878469499909587);
void car_H_26(double *state, double *unused, double *out_4024923418174073953);
void car_h_27(double *state, double *unused, double *out_8268458294258955313);
void car_H_27(double *state, double *unused, double *out_60149547406805987);
void car_h_29(double *state, double *unused, double *out_4406774817830453661);
void car_H_29(double *state, double *unused, double *out_2745144203521623082);
void car_h_28(double *state, double *unused, double *out_752085118181521129);
void car_H_28(double *state, double *unused, double *out_2337254813547907492);
void car_h_31(double *state, double *unused, double *out_5506866305099128517);
void car_H_31(double *state, double *unused, double *out_4651131520407425429);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}