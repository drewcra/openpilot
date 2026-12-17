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
void err_fun(double *nom_x, double *delta_x, double *out_4216156038039713835) {
   out_4216156038039713835[0] = delta_x[0] + nom_x[0];
   out_4216156038039713835[1] = delta_x[1] + nom_x[1];
   out_4216156038039713835[2] = delta_x[2] + nom_x[2];
   out_4216156038039713835[3] = delta_x[3] + nom_x[3];
   out_4216156038039713835[4] = delta_x[4] + nom_x[4];
   out_4216156038039713835[5] = delta_x[5] + nom_x[5];
   out_4216156038039713835[6] = delta_x[6] + nom_x[6];
   out_4216156038039713835[7] = delta_x[7] + nom_x[7];
   out_4216156038039713835[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4162387317671856383) {
   out_4162387317671856383[0] = -nom_x[0] + true_x[0];
   out_4162387317671856383[1] = -nom_x[1] + true_x[1];
   out_4162387317671856383[2] = -nom_x[2] + true_x[2];
   out_4162387317671856383[3] = -nom_x[3] + true_x[3];
   out_4162387317671856383[4] = -nom_x[4] + true_x[4];
   out_4162387317671856383[5] = -nom_x[5] + true_x[5];
   out_4162387317671856383[6] = -nom_x[6] + true_x[6];
   out_4162387317671856383[7] = -nom_x[7] + true_x[7];
   out_4162387317671856383[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3691509773449702031) {
   out_3691509773449702031[0] = 1.0;
   out_3691509773449702031[1] = 0.0;
   out_3691509773449702031[2] = 0.0;
   out_3691509773449702031[3] = 0.0;
   out_3691509773449702031[4] = 0.0;
   out_3691509773449702031[5] = 0.0;
   out_3691509773449702031[6] = 0.0;
   out_3691509773449702031[7] = 0.0;
   out_3691509773449702031[8] = 0.0;
   out_3691509773449702031[9] = 0.0;
   out_3691509773449702031[10] = 1.0;
   out_3691509773449702031[11] = 0.0;
   out_3691509773449702031[12] = 0.0;
   out_3691509773449702031[13] = 0.0;
   out_3691509773449702031[14] = 0.0;
   out_3691509773449702031[15] = 0.0;
   out_3691509773449702031[16] = 0.0;
   out_3691509773449702031[17] = 0.0;
   out_3691509773449702031[18] = 0.0;
   out_3691509773449702031[19] = 0.0;
   out_3691509773449702031[20] = 1.0;
   out_3691509773449702031[21] = 0.0;
   out_3691509773449702031[22] = 0.0;
   out_3691509773449702031[23] = 0.0;
   out_3691509773449702031[24] = 0.0;
   out_3691509773449702031[25] = 0.0;
   out_3691509773449702031[26] = 0.0;
   out_3691509773449702031[27] = 0.0;
   out_3691509773449702031[28] = 0.0;
   out_3691509773449702031[29] = 0.0;
   out_3691509773449702031[30] = 1.0;
   out_3691509773449702031[31] = 0.0;
   out_3691509773449702031[32] = 0.0;
   out_3691509773449702031[33] = 0.0;
   out_3691509773449702031[34] = 0.0;
   out_3691509773449702031[35] = 0.0;
   out_3691509773449702031[36] = 0.0;
   out_3691509773449702031[37] = 0.0;
   out_3691509773449702031[38] = 0.0;
   out_3691509773449702031[39] = 0.0;
   out_3691509773449702031[40] = 1.0;
   out_3691509773449702031[41] = 0.0;
   out_3691509773449702031[42] = 0.0;
   out_3691509773449702031[43] = 0.0;
   out_3691509773449702031[44] = 0.0;
   out_3691509773449702031[45] = 0.0;
   out_3691509773449702031[46] = 0.0;
   out_3691509773449702031[47] = 0.0;
   out_3691509773449702031[48] = 0.0;
   out_3691509773449702031[49] = 0.0;
   out_3691509773449702031[50] = 1.0;
   out_3691509773449702031[51] = 0.0;
   out_3691509773449702031[52] = 0.0;
   out_3691509773449702031[53] = 0.0;
   out_3691509773449702031[54] = 0.0;
   out_3691509773449702031[55] = 0.0;
   out_3691509773449702031[56] = 0.0;
   out_3691509773449702031[57] = 0.0;
   out_3691509773449702031[58] = 0.0;
   out_3691509773449702031[59] = 0.0;
   out_3691509773449702031[60] = 1.0;
   out_3691509773449702031[61] = 0.0;
   out_3691509773449702031[62] = 0.0;
   out_3691509773449702031[63] = 0.0;
   out_3691509773449702031[64] = 0.0;
   out_3691509773449702031[65] = 0.0;
   out_3691509773449702031[66] = 0.0;
   out_3691509773449702031[67] = 0.0;
   out_3691509773449702031[68] = 0.0;
   out_3691509773449702031[69] = 0.0;
   out_3691509773449702031[70] = 1.0;
   out_3691509773449702031[71] = 0.0;
   out_3691509773449702031[72] = 0.0;
   out_3691509773449702031[73] = 0.0;
   out_3691509773449702031[74] = 0.0;
   out_3691509773449702031[75] = 0.0;
   out_3691509773449702031[76] = 0.0;
   out_3691509773449702031[77] = 0.0;
   out_3691509773449702031[78] = 0.0;
   out_3691509773449702031[79] = 0.0;
   out_3691509773449702031[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6390591202650895426) {
   out_6390591202650895426[0] = state[0];
   out_6390591202650895426[1] = state[1];
   out_6390591202650895426[2] = state[2];
   out_6390591202650895426[3] = state[3];
   out_6390591202650895426[4] = state[4];
   out_6390591202650895426[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6390591202650895426[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6390591202650895426[7] = state[7];
   out_6390591202650895426[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3876497723705045417) {
   out_3876497723705045417[0] = 1;
   out_3876497723705045417[1] = 0;
   out_3876497723705045417[2] = 0;
   out_3876497723705045417[3] = 0;
   out_3876497723705045417[4] = 0;
   out_3876497723705045417[5] = 0;
   out_3876497723705045417[6] = 0;
   out_3876497723705045417[7] = 0;
   out_3876497723705045417[8] = 0;
   out_3876497723705045417[9] = 0;
   out_3876497723705045417[10] = 1;
   out_3876497723705045417[11] = 0;
   out_3876497723705045417[12] = 0;
   out_3876497723705045417[13] = 0;
   out_3876497723705045417[14] = 0;
   out_3876497723705045417[15] = 0;
   out_3876497723705045417[16] = 0;
   out_3876497723705045417[17] = 0;
   out_3876497723705045417[18] = 0;
   out_3876497723705045417[19] = 0;
   out_3876497723705045417[20] = 1;
   out_3876497723705045417[21] = 0;
   out_3876497723705045417[22] = 0;
   out_3876497723705045417[23] = 0;
   out_3876497723705045417[24] = 0;
   out_3876497723705045417[25] = 0;
   out_3876497723705045417[26] = 0;
   out_3876497723705045417[27] = 0;
   out_3876497723705045417[28] = 0;
   out_3876497723705045417[29] = 0;
   out_3876497723705045417[30] = 1;
   out_3876497723705045417[31] = 0;
   out_3876497723705045417[32] = 0;
   out_3876497723705045417[33] = 0;
   out_3876497723705045417[34] = 0;
   out_3876497723705045417[35] = 0;
   out_3876497723705045417[36] = 0;
   out_3876497723705045417[37] = 0;
   out_3876497723705045417[38] = 0;
   out_3876497723705045417[39] = 0;
   out_3876497723705045417[40] = 1;
   out_3876497723705045417[41] = 0;
   out_3876497723705045417[42] = 0;
   out_3876497723705045417[43] = 0;
   out_3876497723705045417[44] = 0;
   out_3876497723705045417[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3876497723705045417[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3876497723705045417[47] = -dt*stiffness_front*state[0]/state[1];
   out_3876497723705045417[48] = -dt*stiffness_front*state[0]/state[1];
   out_3876497723705045417[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3876497723705045417[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3876497723705045417[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3876497723705045417[52] = dt*stiffness_front*state[0]/state[1];
   out_3876497723705045417[53] = -9.8100000000000005*dt;
   out_3876497723705045417[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3876497723705045417[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3876497723705045417[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3876497723705045417[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3876497723705045417[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3876497723705045417[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3876497723705045417[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3876497723705045417[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3876497723705045417[62] = 0;
   out_3876497723705045417[63] = 0;
   out_3876497723705045417[64] = 0;
   out_3876497723705045417[65] = 0;
   out_3876497723705045417[66] = 0;
   out_3876497723705045417[67] = 0;
   out_3876497723705045417[68] = 0;
   out_3876497723705045417[69] = 0;
   out_3876497723705045417[70] = 1;
   out_3876497723705045417[71] = 0;
   out_3876497723705045417[72] = 0;
   out_3876497723705045417[73] = 0;
   out_3876497723705045417[74] = 0;
   out_3876497723705045417[75] = 0;
   out_3876497723705045417[76] = 0;
   out_3876497723705045417[77] = 0;
   out_3876497723705045417[78] = 0;
   out_3876497723705045417[79] = 0;
   out_3876497723705045417[80] = 1;
}
void h_25(double *state, double *unused, double *out_7029668273716079237) {
   out_7029668273716079237[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1212182051734962809) {
   out_1212182051734962809[0] = 0;
   out_1212182051734962809[1] = 0;
   out_1212182051734962809[2] = 0;
   out_1212182051734962809[3] = 0;
   out_1212182051734962809[4] = 0;
   out_1212182051734962809[5] = 0;
   out_1212182051734962809[6] = 1;
   out_1212182051734962809[7] = 0;
   out_1212182051734962809[8] = 0;
}
void h_24(double *state, double *unused, double *out_7026545174807795505) {
   out_7026545174807795505[0] = state[4];
   out_7026545174807795505[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6230492541253753511) {
   out_6230492541253753511[0] = 0;
   out_6230492541253753511[1] = 0;
   out_6230492541253753511[2] = 0;
   out_6230492541253753511[3] = 0;
   out_6230492541253753511[4] = 1;
   out_6230492541253753511[5] = 0;
   out_6230492541253753511[6] = 0;
   out_6230492541253753511[7] = 0;
   out_6230492541253753511[8] = 0;
   out_6230492541253753511[9] = 0;
   out_6230492541253753511[10] = 0;
   out_6230492541253753511[11] = 0;
   out_6230492541253753511[12] = 0;
   out_6230492541253753511[13] = 0;
   out_6230492541253753511[14] = 1;
   out_6230492541253753511[15] = 0;
   out_6230492541253753511[16] = 0;
   out_6230492541253753511[17] = 0;
}
void h_30(double *state, double *unused, double *out_851604377037969948) {
   out_851604377037969948[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3315514278392645389) {
   out_3315514278392645389[0] = 0;
   out_3315514278392645389[1] = 0;
   out_3315514278392645389[2] = 0;
   out_3315514278392645389[3] = 0;
   out_3315514278392645389[4] = 1;
   out_3315514278392645389[5] = 0;
   out_3315514278392645389[6] = 0;
   out_3315514278392645389[7] = 0;
   out_3315514278392645389[8] = 0;
}
void h_26(double *state, double *unused, double *out_4150068890622875697) {
   out_4150068890622875697[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2529321267139093415) {
   out_2529321267139093415[0] = 0;
   out_2529321267139093415[1] = 0;
   out_2529321267139093415[2] = 0;
   out_2529321267139093415[3] = 0;
   out_2529321267139093415[4] = 0;
   out_2529321267139093415[5] = 0;
   out_2529321267139093415[6] = 0;
   out_2529321267139093415[7] = 1;
   out_2529321267139093415[8] = 0;
}
void h_27(double *state, double *unused, double *out_7973178126617741672) {
   out_7973178126617741672[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1091920207208702172) {
   out_1091920207208702172[0] = 0;
   out_1091920207208702172[1] = 0;
   out_1091920207208702172[2] = 0;
   out_1091920207208702172[3] = 1;
   out_1091920207208702172[4] = 0;
   out_1091920207208702172[5] = 0;
   out_1091920207208702172[6] = 0;
   out_1091920207208702172[7] = 0;
   out_1091920207208702172[8] = 0;
}
void h_29(double *state, double *unused, double *out_8798830232405584528) {
   out_8798830232405584528[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2805282934078253205) {
   out_2805282934078253205[0] = 0;
   out_2805282934078253205[1] = 1;
   out_2805282934078253205[2] = 0;
   out_2805282934078253205[3] = 0;
   out_2805282934078253205[4] = 0;
   out_2805282934078253205[5] = 0;
   out_2805282934078253205[6] = 0;
   out_2805282934078253205[7] = 0;
   out_2805282934078253205[8] = 0;
}
void h_28(double *state, double *unused, double *out_7369862241941264155) {
   out_7369862241941264155[0] = state[0];
}
void H_28(double *state, double *unused, double *out_841652662512926954) {
   out_841652662512926954[0] = 1;
   out_841652662512926954[1] = 0;
   out_841652662512926954[2] = 0;
   out_841652662512926954[3] = 0;
   out_841652662512926954[4] = 0;
   out_841652662512926954[5] = 0;
   out_841652662512926954[6] = 0;
   out_841652662512926954[7] = 0;
   out_841652662512926954[8] = 0;
}
void h_31(double *state, double *unused, double *out_733596983104593204) {
   out_733596983104593204[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3155529369372444891) {
   out_3155529369372444891[0] = 0;
   out_3155529369372444891[1] = 0;
   out_3155529369372444891[2] = 0;
   out_3155529369372444891[3] = 0;
   out_3155529369372444891[4] = 0;
   out_3155529369372444891[5] = 0;
   out_3155529369372444891[6] = 0;
   out_3155529369372444891[7] = 0;
   out_3155529369372444891[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4216156038039713835) {
  err_fun(nom_x, delta_x, out_4216156038039713835);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4162387317671856383) {
  inv_err_fun(nom_x, true_x, out_4162387317671856383);
}
void car_H_mod_fun(double *state, double *out_3691509773449702031) {
  H_mod_fun(state, out_3691509773449702031);
}
void car_f_fun(double *state, double dt, double *out_6390591202650895426) {
  f_fun(state,  dt, out_6390591202650895426);
}
void car_F_fun(double *state, double dt, double *out_3876497723705045417) {
  F_fun(state,  dt, out_3876497723705045417);
}
void car_h_25(double *state, double *unused, double *out_7029668273716079237) {
  h_25(state, unused, out_7029668273716079237);
}
void car_H_25(double *state, double *unused, double *out_1212182051734962809) {
  H_25(state, unused, out_1212182051734962809);
}
void car_h_24(double *state, double *unused, double *out_7026545174807795505) {
  h_24(state, unused, out_7026545174807795505);
}
void car_H_24(double *state, double *unused, double *out_6230492541253753511) {
  H_24(state, unused, out_6230492541253753511);
}
void car_h_30(double *state, double *unused, double *out_851604377037969948) {
  h_30(state, unused, out_851604377037969948);
}
void car_H_30(double *state, double *unused, double *out_3315514278392645389) {
  H_30(state, unused, out_3315514278392645389);
}
void car_h_26(double *state, double *unused, double *out_4150068890622875697) {
  h_26(state, unused, out_4150068890622875697);
}
void car_H_26(double *state, double *unused, double *out_2529321267139093415) {
  H_26(state, unused, out_2529321267139093415);
}
void car_h_27(double *state, double *unused, double *out_7973178126617741672) {
  h_27(state, unused, out_7973178126617741672);
}
void car_H_27(double *state, double *unused, double *out_1091920207208702172) {
  H_27(state, unused, out_1091920207208702172);
}
void car_h_29(double *state, double *unused, double *out_8798830232405584528) {
  h_29(state, unused, out_8798830232405584528);
}
void car_H_29(double *state, double *unused, double *out_2805282934078253205) {
  H_29(state, unused, out_2805282934078253205);
}
void car_h_28(double *state, double *unused, double *out_7369862241941264155) {
  h_28(state, unused, out_7369862241941264155);
}
void car_H_28(double *state, double *unused, double *out_841652662512926954) {
  H_28(state, unused, out_841652662512926954);
}
void car_h_31(double *state, double *unused, double *out_733596983104593204) {
  h_31(state, unused, out_733596983104593204);
}
void car_H_31(double *state, double *unused, double *out_3155529369372444891) {
  H_31(state, unused, out_3155529369372444891);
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
