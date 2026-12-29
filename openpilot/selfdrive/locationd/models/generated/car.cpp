#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3209271088131142409) {
   out_3209271088131142409[0] = delta_x[0] + nom_x[0];
   out_3209271088131142409[1] = delta_x[1] + nom_x[1];
   out_3209271088131142409[2] = delta_x[2] + nom_x[2];
   out_3209271088131142409[3] = delta_x[3] + nom_x[3];
   out_3209271088131142409[4] = delta_x[4] + nom_x[4];
   out_3209271088131142409[5] = delta_x[5] + nom_x[5];
   out_3209271088131142409[6] = delta_x[6] + nom_x[6];
   out_3209271088131142409[7] = delta_x[7] + nom_x[7];
   out_3209271088131142409[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8206702186338780525) {
   out_8206702186338780525[0] = -nom_x[0] + true_x[0];
   out_8206702186338780525[1] = -nom_x[1] + true_x[1];
   out_8206702186338780525[2] = -nom_x[2] + true_x[2];
   out_8206702186338780525[3] = -nom_x[3] + true_x[3];
   out_8206702186338780525[4] = -nom_x[4] + true_x[4];
   out_8206702186338780525[5] = -nom_x[5] + true_x[5];
   out_8206702186338780525[6] = -nom_x[6] + true_x[6];
   out_8206702186338780525[7] = -nom_x[7] + true_x[7];
   out_8206702186338780525[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8909768126612219508) {
   out_8909768126612219508[0] = 1.0;
   out_8909768126612219508[1] = 0.0;
   out_8909768126612219508[2] = 0.0;
   out_8909768126612219508[3] = 0.0;
   out_8909768126612219508[4] = 0.0;
   out_8909768126612219508[5] = 0.0;
   out_8909768126612219508[6] = 0.0;
   out_8909768126612219508[7] = 0.0;
   out_8909768126612219508[8] = 0.0;
   out_8909768126612219508[9] = 0.0;
   out_8909768126612219508[10] = 1.0;
   out_8909768126612219508[11] = 0.0;
   out_8909768126612219508[12] = 0.0;
   out_8909768126612219508[13] = 0.0;
   out_8909768126612219508[14] = 0.0;
   out_8909768126612219508[15] = 0.0;
   out_8909768126612219508[16] = 0.0;
   out_8909768126612219508[17] = 0.0;
   out_8909768126612219508[18] = 0.0;
   out_8909768126612219508[19] = 0.0;
   out_8909768126612219508[20] = 1.0;
   out_8909768126612219508[21] = 0.0;
   out_8909768126612219508[22] = 0.0;
   out_8909768126612219508[23] = 0.0;
   out_8909768126612219508[24] = 0.0;
   out_8909768126612219508[25] = 0.0;
   out_8909768126612219508[26] = 0.0;
   out_8909768126612219508[27] = 0.0;
   out_8909768126612219508[28] = 0.0;
   out_8909768126612219508[29] = 0.0;
   out_8909768126612219508[30] = 1.0;
   out_8909768126612219508[31] = 0.0;
   out_8909768126612219508[32] = 0.0;
   out_8909768126612219508[33] = 0.0;
   out_8909768126612219508[34] = 0.0;
   out_8909768126612219508[35] = 0.0;
   out_8909768126612219508[36] = 0.0;
   out_8909768126612219508[37] = 0.0;
   out_8909768126612219508[38] = 0.0;
   out_8909768126612219508[39] = 0.0;
   out_8909768126612219508[40] = 1.0;
   out_8909768126612219508[41] = 0.0;
   out_8909768126612219508[42] = 0.0;
   out_8909768126612219508[43] = 0.0;
   out_8909768126612219508[44] = 0.0;
   out_8909768126612219508[45] = 0.0;
   out_8909768126612219508[46] = 0.0;
   out_8909768126612219508[47] = 0.0;
   out_8909768126612219508[48] = 0.0;
   out_8909768126612219508[49] = 0.0;
   out_8909768126612219508[50] = 1.0;
   out_8909768126612219508[51] = 0.0;
   out_8909768126612219508[52] = 0.0;
   out_8909768126612219508[53] = 0.0;
   out_8909768126612219508[54] = 0.0;
   out_8909768126612219508[55] = 0.0;
   out_8909768126612219508[56] = 0.0;
   out_8909768126612219508[57] = 0.0;
   out_8909768126612219508[58] = 0.0;
   out_8909768126612219508[59] = 0.0;
   out_8909768126612219508[60] = 1.0;
   out_8909768126612219508[61] = 0.0;
   out_8909768126612219508[62] = 0.0;
   out_8909768126612219508[63] = 0.0;
   out_8909768126612219508[64] = 0.0;
   out_8909768126612219508[65] = 0.0;
   out_8909768126612219508[66] = 0.0;
   out_8909768126612219508[67] = 0.0;
   out_8909768126612219508[68] = 0.0;
   out_8909768126612219508[69] = 0.0;
   out_8909768126612219508[70] = 1.0;
   out_8909768126612219508[71] = 0.0;
   out_8909768126612219508[72] = 0.0;
   out_8909768126612219508[73] = 0.0;
   out_8909768126612219508[74] = 0.0;
   out_8909768126612219508[75] = 0.0;
   out_8909768126612219508[76] = 0.0;
   out_8909768126612219508[77] = 0.0;
   out_8909768126612219508[78] = 0.0;
   out_8909768126612219508[79] = 0.0;
   out_8909768126612219508[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3497843224392401308) {
   out_3497843224392401308[0] = state[0];
   out_3497843224392401308[1] = state[1];
   out_3497843224392401308[2] = state[2];
   out_3497843224392401308[3] = state[3];
   out_3497843224392401308[4] = state[4];
   out_3497843224392401308[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3497843224392401308[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3497843224392401308[7] = state[7];
   out_3497843224392401308[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5795939598410719719) {
   out_5795939598410719719[0] = 1;
   out_5795939598410719719[1] = 0;
   out_5795939598410719719[2] = 0;
   out_5795939598410719719[3] = 0;
   out_5795939598410719719[4] = 0;
   out_5795939598410719719[5] = 0;
   out_5795939598410719719[6] = 0;
   out_5795939598410719719[7] = 0;
   out_5795939598410719719[8] = 0;
   out_5795939598410719719[9] = 0;
   out_5795939598410719719[10] = 1;
   out_5795939598410719719[11] = 0;
   out_5795939598410719719[12] = 0;
   out_5795939598410719719[13] = 0;
   out_5795939598410719719[14] = 0;
   out_5795939598410719719[15] = 0;
   out_5795939598410719719[16] = 0;
   out_5795939598410719719[17] = 0;
   out_5795939598410719719[18] = 0;
   out_5795939598410719719[19] = 0;
   out_5795939598410719719[20] = 1;
   out_5795939598410719719[21] = 0;
   out_5795939598410719719[22] = 0;
   out_5795939598410719719[23] = 0;
   out_5795939598410719719[24] = 0;
   out_5795939598410719719[25] = 0;
   out_5795939598410719719[26] = 0;
   out_5795939598410719719[27] = 0;
   out_5795939598410719719[28] = 0;
   out_5795939598410719719[29] = 0;
   out_5795939598410719719[30] = 1;
   out_5795939598410719719[31] = 0;
   out_5795939598410719719[32] = 0;
   out_5795939598410719719[33] = 0;
   out_5795939598410719719[34] = 0;
   out_5795939598410719719[35] = 0;
   out_5795939598410719719[36] = 0;
   out_5795939598410719719[37] = 0;
   out_5795939598410719719[38] = 0;
   out_5795939598410719719[39] = 0;
   out_5795939598410719719[40] = 1;
   out_5795939598410719719[41] = 0;
   out_5795939598410719719[42] = 0;
   out_5795939598410719719[43] = 0;
   out_5795939598410719719[44] = 0;
   out_5795939598410719719[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5795939598410719719[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5795939598410719719[47] = -dt*stiffness_front*state[0]/state[1];
   out_5795939598410719719[48] = -dt*stiffness_front*state[0]/state[1];
   out_5795939598410719719[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5795939598410719719[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5795939598410719719[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5795939598410719719[52] = dt*stiffness_front*state[0]/state[1];
   out_5795939598410719719[53] = -9.8100000000000005*dt;
   out_5795939598410719719[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5795939598410719719[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5795939598410719719[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5795939598410719719[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5795939598410719719[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5795939598410719719[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5795939598410719719[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5795939598410719719[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5795939598410719719[62] = 0;
   out_5795939598410719719[63] = 0;
   out_5795939598410719719[64] = 0;
   out_5795939598410719719[65] = 0;
   out_5795939598410719719[66] = 0;
   out_5795939598410719719[67] = 0;
   out_5795939598410719719[68] = 0;
   out_5795939598410719719[69] = 0;
   out_5795939598410719719[70] = 1;
   out_5795939598410719719[71] = 0;
   out_5795939598410719719[72] = 0;
   out_5795939598410719719[73] = 0;
   out_5795939598410719719[74] = 0;
   out_5795939598410719719[75] = 0;
   out_5795939598410719719[76] = 0;
   out_5795939598410719719[77] = 0;
   out_5795939598410719719[78] = 0;
   out_5795939598410719719[79] = 0;
   out_5795939598410719719[80] = 1;
}
void h_25(double *state, double *unused, double *out_7100714493182813576) {
   out_7100714493182813576[0] = state[6];
}
void H_25(double *state, double *unused, double *out_283420099300017729) {
   out_283420099300017729[0] = 0;
   out_283420099300017729[1] = 0;
   out_283420099300017729[2] = 0;
   out_283420099300017729[3] = 0;
   out_283420099300017729[4] = 0;
   out_283420099300017729[5] = 0;
   out_283420099300017729[6] = 1;
   out_283420099300017729[7] = 0;
   out_283420099300017729[8] = 0;
}
void h_24(double *state, double *unused, double *out_8129252843070478932) {
   out_8129252843070478932[0] = state[4];
   out_8129252843070478932[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5029929426266526763) {
   out_5029929426266526763[0] = 0;
   out_5029929426266526763[1] = 0;
   out_5029929426266526763[2] = 0;
   out_5029929426266526763[3] = 0;
   out_5029929426266526763[4] = 1;
   out_5029929426266526763[5] = 0;
   out_5029929426266526763[6] = 0;
   out_5029929426266526763[7] = 0;
   out_5029929426266526763[8] = 0;
   out_5029929426266526763[9] = 0;
   out_5029929426266526763[10] = 0;
   out_5029929426266526763[11] = 0;
   out_5029929426266526763[12] = 0;
   out_5029929426266526763[13] = 0;
   out_5029929426266526763[14] = 1;
   out_5029929426266526763[15] = 0;
   out_5029929426266526763[16] = 0;
   out_5029929426266526763[17] = 0;
}
void h_30(double *state, double *unused, double *out_4575194354176387104) {
   out_4575194354176387104[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2234912859207230898) {
   out_2234912859207230898[0] = 0;
   out_2234912859207230898[1] = 0;
   out_2234912859207230898[2] = 0;
   out_2234912859207230898[3] = 0;
   out_2234912859207230898[4] = 1;
   out_2234912859207230898[5] = 0;
   out_2234912859207230898[6] = 0;
   out_2234912859207230898[7] = 0;
   out_2234912859207230898[8] = 0;
}
void h_26(double *state, double *unused, double *out_3971878469499909587) {
   out_3971878469499909587[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4024923418174073953) {
   out_4024923418174073953[0] = 0;
   out_4024923418174073953[1] = 0;
   out_4024923418174073953[2] = 0;
   out_4024923418174073953[3] = 0;
   out_4024923418174073953[4] = 0;
   out_4024923418174073953[5] = 0;
   out_4024923418174073953[6] = 0;
   out_4024923418174073953[7] = 1;
   out_4024923418174073953[8] = 0;
}
void h_27(double *state, double *unused, double *out_8268458294258955313) {
   out_8268458294258955313[0] = state[3];
}
void H_27(double *state, double *unused, double *out_60149547406805987) {
   out_60149547406805987[0] = 0;
   out_60149547406805987[1] = 0;
   out_60149547406805987[2] = 0;
   out_60149547406805987[3] = 1;
   out_60149547406805987[4] = 0;
   out_60149547406805987[5] = 0;
   out_60149547406805987[6] = 0;
   out_60149547406805987[7] = 0;
   out_60149547406805987[8] = 0;
}
void h_29(double *state, double *unused, double *out_4406774817830453661) {
   out_4406774817830453661[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2745144203521623082) {
   out_2745144203521623082[0] = 0;
   out_2745144203521623082[1] = 1;
   out_2745144203521623082[2] = 0;
   out_2745144203521623082[3] = 0;
   out_2745144203521623082[4] = 0;
   out_2745144203521623082[5] = 0;
   out_2745144203521623082[6] = 0;
   out_2745144203521623082[7] = 0;
   out_2745144203521623082[8] = 0;
}
void h_28(double *state, double *unused, double *out_752085118181521129) {
   out_752085118181521129[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2337254813547907492) {
   out_2337254813547907492[0] = 1;
   out_2337254813547907492[1] = 0;
   out_2337254813547907492[2] = 0;
   out_2337254813547907492[3] = 0;
   out_2337254813547907492[4] = 0;
   out_2337254813547907492[5] = 0;
   out_2337254813547907492[6] = 0;
   out_2337254813547907492[7] = 0;
   out_2337254813547907492[8] = 0;
}
void h_31(double *state, double *unused, double *out_5506866305099128517) {
   out_5506866305099128517[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4651131520407425429) {
   out_4651131520407425429[0] = 0;
   out_4651131520407425429[1] = 0;
   out_4651131520407425429[2] = 0;
   out_4651131520407425429[3] = 0;
   out_4651131520407425429[4] = 0;
   out_4651131520407425429[5] = 0;
   out_4651131520407425429[6] = 0;
   out_4651131520407425429[7] = 0;
   out_4651131520407425429[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_3209271088131142409) {
  err_fun(nom_x, delta_x, out_3209271088131142409);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8206702186338780525) {
  inv_err_fun(nom_x, true_x, out_8206702186338780525);
}
void car_H_mod_fun(double *state, double *out_8909768126612219508) {
  H_mod_fun(state, out_8909768126612219508);
}
void car_f_fun(double *state, double dt, double *out_3497843224392401308) {
  f_fun(state,  dt, out_3497843224392401308);
}
void car_F_fun(double *state, double dt, double *out_5795939598410719719) {
  F_fun(state,  dt, out_5795939598410719719);
}
void car_h_25(double *state, double *unused, double *out_7100714493182813576) {
  h_25(state, unused, out_7100714493182813576);
}
void car_H_25(double *state, double *unused, double *out_283420099300017729) {
  H_25(state, unused, out_283420099300017729);
}
void car_h_24(double *state, double *unused, double *out_8129252843070478932) {
  h_24(state, unused, out_8129252843070478932);
}
void car_H_24(double *state, double *unused, double *out_5029929426266526763) {
  H_24(state, unused, out_5029929426266526763);
}
void car_h_30(double *state, double *unused, double *out_4575194354176387104) {
  h_30(state, unused, out_4575194354176387104);
}
void car_H_30(double *state, double *unused, double *out_2234912859207230898) {
  H_30(state, unused, out_2234912859207230898);
}
void car_h_26(double *state, double *unused, double *out_3971878469499909587) {
  h_26(state, unused, out_3971878469499909587);
}
void car_H_26(double *state, double *unused, double *out_4024923418174073953) {
  H_26(state, unused, out_4024923418174073953);
}
void car_h_27(double *state, double *unused, double *out_8268458294258955313) {
  h_27(state, unused, out_8268458294258955313);
}
void car_H_27(double *state, double *unused, double *out_60149547406805987) {
  H_27(state, unused, out_60149547406805987);
}
void car_h_29(double *state, double *unused, double *out_4406774817830453661) {
  h_29(state, unused, out_4406774817830453661);
}
void car_H_29(double *state, double *unused, double *out_2745144203521623082) {
  H_29(state, unused, out_2745144203521623082);
}
void car_h_28(double *state, double *unused, double *out_752085118181521129) {
  h_28(state, unused, out_752085118181521129);
}
void car_H_28(double *state, double *unused, double *out_2337254813547907492) {
  H_28(state, unused, out_2337254813547907492);
}
void car_h_31(double *state, double *unused, double *out_5506866305099128517) {
  h_31(state, unused, out_5506866305099128517);
}
void car_H_31(double *state, double *unused, double *out_4651131520407425429) {
  H_31(state, unused, out_4651131520407425429);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
