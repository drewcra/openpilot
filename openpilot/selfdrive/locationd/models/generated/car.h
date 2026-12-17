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
void car_err_fun(double *nom_x, double *delta_x, double *out_4216156038039713835);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4162387317671856383);
void car_H_mod_fun(double *state, double *out_3691509773449702031);
void car_f_fun(double *state, double dt, double *out_6390591202650895426);
void car_F_fun(double *state, double dt, double *out_3876497723705045417);
void car_h_25(double *state, double *unused, double *out_7029668273716079237);
void car_H_25(double *state, double *unused, double *out_1212182051734962809);
void car_h_24(double *state, double *unused, double *out_7026545174807795505);
void car_H_24(double *state, double *unused, double *out_6230492541253753511);
void car_h_30(double *state, double *unused, double *out_851604377037969948);
void car_H_30(double *state, double *unused, double *out_3315514278392645389);
void car_h_26(double *state, double *unused, double *out_4150068890622875697);
void car_H_26(double *state, double *unused, double *out_2529321267139093415);
void car_h_27(double *state, double *unused, double *out_7973178126617741672);
void car_H_27(double *state, double *unused, double *out_1091920207208702172);
void car_h_29(double *state, double *unused, double *out_8798830232405584528);
void car_H_29(double *state, double *unused, double *out_2805282934078253205);
void car_h_28(double *state, double *unused, double *out_7369862241941264155);
void car_H_28(double *state, double *unused, double *out_841652662512926954);
void car_h_31(double *state, double *unused, double *out_733596983104593204);
void car_H_31(double *state, double *unused, double *out_3155529369372444891);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}