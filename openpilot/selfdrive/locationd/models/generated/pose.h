#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8181974343239834075);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7890514734592212978);
void pose_H_mod_fun(double *state, double *out_4511350820853716978);
void pose_f_fun(double *state, double dt, double *out_7798990968952072689);
void pose_F_fun(double *state, double dt, double *out_1090844645560653435);
void pose_h_4(double *state, double *unused, double *out_5541669256308558196);
void pose_H_4(double *state, double *unused, double *out_4433010845204104364);
void pose_h_10(double *state, double *unused, double *out_8442308720067097339);
void pose_H_10(double *state, double *unused, double *out_633494212857391340);
void pose_h_13(double *state, double *unused, double *out_2185692630840571247);
void pose_H_13(double *state, double *unused, double *out_3177620363112596565);
void pose_h_14(double *state, double *unused, double *out_6116622353207554135);
void pose_H_14(double *state, double *unused, double *out_469769988864619835);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}