#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_8181974343239834075) {
   out_8181974343239834075[0] = delta_x[0] + nom_x[0];
   out_8181974343239834075[1] = delta_x[1] + nom_x[1];
   out_8181974343239834075[2] = delta_x[2] + nom_x[2];
   out_8181974343239834075[3] = delta_x[3] + nom_x[3];
   out_8181974343239834075[4] = delta_x[4] + nom_x[4];
   out_8181974343239834075[5] = delta_x[5] + nom_x[5];
   out_8181974343239834075[6] = delta_x[6] + nom_x[6];
   out_8181974343239834075[7] = delta_x[7] + nom_x[7];
   out_8181974343239834075[8] = delta_x[8] + nom_x[8];
   out_8181974343239834075[9] = delta_x[9] + nom_x[9];
   out_8181974343239834075[10] = delta_x[10] + nom_x[10];
   out_8181974343239834075[11] = delta_x[11] + nom_x[11];
   out_8181974343239834075[12] = delta_x[12] + nom_x[12];
   out_8181974343239834075[13] = delta_x[13] + nom_x[13];
   out_8181974343239834075[14] = delta_x[14] + nom_x[14];
   out_8181974343239834075[15] = delta_x[15] + nom_x[15];
   out_8181974343239834075[16] = delta_x[16] + nom_x[16];
   out_8181974343239834075[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7890514734592212978) {
   out_7890514734592212978[0] = -nom_x[0] + true_x[0];
   out_7890514734592212978[1] = -nom_x[1] + true_x[1];
   out_7890514734592212978[2] = -nom_x[2] + true_x[2];
   out_7890514734592212978[3] = -nom_x[3] + true_x[3];
   out_7890514734592212978[4] = -nom_x[4] + true_x[4];
   out_7890514734592212978[5] = -nom_x[5] + true_x[5];
   out_7890514734592212978[6] = -nom_x[6] + true_x[6];
   out_7890514734592212978[7] = -nom_x[7] + true_x[7];
   out_7890514734592212978[8] = -nom_x[8] + true_x[8];
   out_7890514734592212978[9] = -nom_x[9] + true_x[9];
   out_7890514734592212978[10] = -nom_x[10] + true_x[10];
   out_7890514734592212978[11] = -nom_x[11] + true_x[11];
   out_7890514734592212978[12] = -nom_x[12] + true_x[12];
   out_7890514734592212978[13] = -nom_x[13] + true_x[13];
   out_7890514734592212978[14] = -nom_x[14] + true_x[14];
   out_7890514734592212978[15] = -nom_x[15] + true_x[15];
   out_7890514734592212978[16] = -nom_x[16] + true_x[16];
   out_7890514734592212978[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4511350820853716978) {
   out_4511350820853716978[0] = 1.0;
   out_4511350820853716978[1] = 0.0;
   out_4511350820853716978[2] = 0.0;
   out_4511350820853716978[3] = 0.0;
   out_4511350820853716978[4] = 0.0;
   out_4511350820853716978[5] = 0.0;
   out_4511350820853716978[6] = 0.0;
   out_4511350820853716978[7] = 0.0;
   out_4511350820853716978[8] = 0.0;
   out_4511350820853716978[9] = 0.0;
   out_4511350820853716978[10] = 0.0;
   out_4511350820853716978[11] = 0.0;
   out_4511350820853716978[12] = 0.0;
   out_4511350820853716978[13] = 0.0;
   out_4511350820853716978[14] = 0.0;
   out_4511350820853716978[15] = 0.0;
   out_4511350820853716978[16] = 0.0;
   out_4511350820853716978[17] = 0.0;
   out_4511350820853716978[18] = 0.0;
   out_4511350820853716978[19] = 1.0;
   out_4511350820853716978[20] = 0.0;
   out_4511350820853716978[21] = 0.0;
   out_4511350820853716978[22] = 0.0;
   out_4511350820853716978[23] = 0.0;
   out_4511350820853716978[24] = 0.0;
   out_4511350820853716978[25] = 0.0;
   out_4511350820853716978[26] = 0.0;
   out_4511350820853716978[27] = 0.0;
   out_4511350820853716978[28] = 0.0;
   out_4511350820853716978[29] = 0.0;
   out_4511350820853716978[30] = 0.0;
   out_4511350820853716978[31] = 0.0;
   out_4511350820853716978[32] = 0.0;
   out_4511350820853716978[33] = 0.0;
   out_4511350820853716978[34] = 0.0;
   out_4511350820853716978[35] = 0.0;
   out_4511350820853716978[36] = 0.0;
   out_4511350820853716978[37] = 0.0;
   out_4511350820853716978[38] = 1.0;
   out_4511350820853716978[39] = 0.0;
   out_4511350820853716978[40] = 0.0;
   out_4511350820853716978[41] = 0.0;
   out_4511350820853716978[42] = 0.0;
   out_4511350820853716978[43] = 0.0;
   out_4511350820853716978[44] = 0.0;
   out_4511350820853716978[45] = 0.0;
   out_4511350820853716978[46] = 0.0;
   out_4511350820853716978[47] = 0.0;
   out_4511350820853716978[48] = 0.0;
   out_4511350820853716978[49] = 0.0;
   out_4511350820853716978[50] = 0.0;
   out_4511350820853716978[51] = 0.0;
   out_4511350820853716978[52] = 0.0;
   out_4511350820853716978[53] = 0.0;
   out_4511350820853716978[54] = 0.0;
   out_4511350820853716978[55] = 0.0;
   out_4511350820853716978[56] = 0.0;
   out_4511350820853716978[57] = 1.0;
   out_4511350820853716978[58] = 0.0;
   out_4511350820853716978[59] = 0.0;
   out_4511350820853716978[60] = 0.0;
   out_4511350820853716978[61] = 0.0;
   out_4511350820853716978[62] = 0.0;
   out_4511350820853716978[63] = 0.0;
   out_4511350820853716978[64] = 0.0;
   out_4511350820853716978[65] = 0.0;
   out_4511350820853716978[66] = 0.0;
   out_4511350820853716978[67] = 0.0;
   out_4511350820853716978[68] = 0.0;
   out_4511350820853716978[69] = 0.0;
   out_4511350820853716978[70] = 0.0;
   out_4511350820853716978[71] = 0.0;
   out_4511350820853716978[72] = 0.0;
   out_4511350820853716978[73] = 0.0;
   out_4511350820853716978[74] = 0.0;
   out_4511350820853716978[75] = 0.0;
   out_4511350820853716978[76] = 1.0;
   out_4511350820853716978[77] = 0.0;
   out_4511350820853716978[78] = 0.0;
   out_4511350820853716978[79] = 0.0;
   out_4511350820853716978[80] = 0.0;
   out_4511350820853716978[81] = 0.0;
   out_4511350820853716978[82] = 0.0;
   out_4511350820853716978[83] = 0.0;
   out_4511350820853716978[84] = 0.0;
   out_4511350820853716978[85] = 0.0;
   out_4511350820853716978[86] = 0.0;
   out_4511350820853716978[87] = 0.0;
   out_4511350820853716978[88] = 0.0;
   out_4511350820853716978[89] = 0.0;
   out_4511350820853716978[90] = 0.0;
   out_4511350820853716978[91] = 0.0;
   out_4511350820853716978[92] = 0.0;
   out_4511350820853716978[93] = 0.0;
   out_4511350820853716978[94] = 0.0;
   out_4511350820853716978[95] = 1.0;
   out_4511350820853716978[96] = 0.0;
   out_4511350820853716978[97] = 0.0;
   out_4511350820853716978[98] = 0.0;
   out_4511350820853716978[99] = 0.0;
   out_4511350820853716978[100] = 0.0;
   out_4511350820853716978[101] = 0.0;
   out_4511350820853716978[102] = 0.0;
   out_4511350820853716978[103] = 0.0;
   out_4511350820853716978[104] = 0.0;
   out_4511350820853716978[105] = 0.0;
   out_4511350820853716978[106] = 0.0;
   out_4511350820853716978[107] = 0.0;
   out_4511350820853716978[108] = 0.0;
   out_4511350820853716978[109] = 0.0;
   out_4511350820853716978[110] = 0.0;
   out_4511350820853716978[111] = 0.0;
   out_4511350820853716978[112] = 0.0;
   out_4511350820853716978[113] = 0.0;
   out_4511350820853716978[114] = 1.0;
   out_4511350820853716978[115] = 0.0;
   out_4511350820853716978[116] = 0.0;
   out_4511350820853716978[117] = 0.0;
   out_4511350820853716978[118] = 0.0;
   out_4511350820853716978[119] = 0.0;
   out_4511350820853716978[120] = 0.0;
   out_4511350820853716978[121] = 0.0;
   out_4511350820853716978[122] = 0.0;
   out_4511350820853716978[123] = 0.0;
   out_4511350820853716978[124] = 0.0;
   out_4511350820853716978[125] = 0.0;
   out_4511350820853716978[126] = 0.0;
   out_4511350820853716978[127] = 0.0;
   out_4511350820853716978[128] = 0.0;
   out_4511350820853716978[129] = 0.0;
   out_4511350820853716978[130] = 0.0;
   out_4511350820853716978[131] = 0.0;
   out_4511350820853716978[132] = 0.0;
   out_4511350820853716978[133] = 1.0;
   out_4511350820853716978[134] = 0.0;
   out_4511350820853716978[135] = 0.0;
   out_4511350820853716978[136] = 0.0;
   out_4511350820853716978[137] = 0.0;
   out_4511350820853716978[138] = 0.0;
   out_4511350820853716978[139] = 0.0;
   out_4511350820853716978[140] = 0.0;
   out_4511350820853716978[141] = 0.0;
   out_4511350820853716978[142] = 0.0;
   out_4511350820853716978[143] = 0.0;
   out_4511350820853716978[144] = 0.0;
   out_4511350820853716978[145] = 0.0;
   out_4511350820853716978[146] = 0.0;
   out_4511350820853716978[147] = 0.0;
   out_4511350820853716978[148] = 0.0;
   out_4511350820853716978[149] = 0.0;
   out_4511350820853716978[150] = 0.0;
   out_4511350820853716978[151] = 0.0;
   out_4511350820853716978[152] = 1.0;
   out_4511350820853716978[153] = 0.0;
   out_4511350820853716978[154] = 0.0;
   out_4511350820853716978[155] = 0.0;
   out_4511350820853716978[156] = 0.0;
   out_4511350820853716978[157] = 0.0;
   out_4511350820853716978[158] = 0.0;
   out_4511350820853716978[159] = 0.0;
   out_4511350820853716978[160] = 0.0;
   out_4511350820853716978[161] = 0.0;
   out_4511350820853716978[162] = 0.0;
   out_4511350820853716978[163] = 0.0;
   out_4511350820853716978[164] = 0.0;
   out_4511350820853716978[165] = 0.0;
   out_4511350820853716978[166] = 0.0;
   out_4511350820853716978[167] = 0.0;
   out_4511350820853716978[168] = 0.0;
   out_4511350820853716978[169] = 0.0;
   out_4511350820853716978[170] = 0.0;
   out_4511350820853716978[171] = 1.0;
   out_4511350820853716978[172] = 0.0;
   out_4511350820853716978[173] = 0.0;
   out_4511350820853716978[174] = 0.0;
   out_4511350820853716978[175] = 0.0;
   out_4511350820853716978[176] = 0.0;
   out_4511350820853716978[177] = 0.0;
   out_4511350820853716978[178] = 0.0;
   out_4511350820853716978[179] = 0.0;
   out_4511350820853716978[180] = 0.0;
   out_4511350820853716978[181] = 0.0;
   out_4511350820853716978[182] = 0.0;
   out_4511350820853716978[183] = 0.0;
   out_4511350820853716978[184] = 0.0;
   out_4511350820853716978[185] = 0.0;
   out_4511350820853716978[186] = 0.0;
   out_4511350820853716978[187] = 0.0;
   out_4511350820853716978[188] = 0.0;
   out_4511350820853716978[189] = 0.0;
   out_4511350820853716978[190] = 1.0;
   out_4511350820853716978[191] = 0.0;
   out_4511350820853716978[192] = 0.0;
   out_4511350820853716978[193] = 0.0;
   out_4511350820853716978[194] = 0.0;
   out_4511350820853716978[195] = 0.0;
   out_4511350820853716978[196] = 0.0;
   out_4511350820853716978[197] = 0.0;
   out_4511350820853716978[198] = 0.0;
   out_4511350820853716978[199] = 0.0;
   out_4511350820853716978[200] = 0.0;
   out_4511350820853716978[201] = 0.0;
   out_4511350820853716978[202] = 0.0;
   out_4511350820853716978[203] = 0.0;
   out_4511350820853716978[204] = 0.0;
   out_4511350820853716978[205] = 0.0;
   out_4511350820853716978[206] = 0.0;
   out_4511350820853716978[207] = 0.0;
   out_4511350820853716978[208] = 0.0;
   out_4511350820853716978[209] = 1.0;
   out_4511350820853716978[210] = 0.0;
   out_4511350820853716978[211] = 0.0;
   out_4511350820853716978[212] = 0.0;
   out_4511350820853716978[213] = 0.0;
   out_4511350820853716978[214] = 0.0;
   out_4511350820853716978[215] = 0.0;
   out_4511350820853716978[216] = 0.0;
   out_4511350820853716978[217] = 0.0;
   out_4511350820853716978[218] = 0.0;
   out_4511350820853716978[219] = 0.0;
   out_4511350820853716978[220] = 0.0;
   out_4511350820853716978[221] = 0.0;
   out_4511350820853716978[222] = 0.0;
   out_4511350820853716978[223] = 0.0;
   out_4511350820853716978[224] = 0.0;
   out_4511350820853716978[225] = 0.0;
   out_4511350820853716978[226] = 0.0;
   out_4511350820853716978[227] = 0.0;
   out_4511350820853716978[228] = 1.0;
   out_4511350820853716978[229] = 0.0;
   out_4511350820853716978[230] = 0.0;
   out_4511350820853716978[231] = 0.0;
   out_4511350820853716978[232] = 0.0;
   out_4511350820853716978[233] = 0.0;
   out_4511350820853716978[234] = 0.0;
   out_4511350820853716978[235] = 0.0;
   out_4511350820853716978[236] = 0.0;
   out_4511350820853716978[237] = 0.0;
   out_4511350820853716978[238] = 0.0;
   out_4511350820853716978[239] = 0.0;
   out_4511350820853716978[240] = 0.0;
   out_4511350820853716978[241] = 0.0;
   out_4511350820853716978[242] = 0.0;
   out_4511350820853716978[243] = 0.0;
   out_4511350820853716978[244] = 0.0;
   out_4511350820853716978[245] = 0.0;
   out_4511350820853716978[246] = 0.0;
   out_4511350820853716978[247] = 1.0;
   out_4511350820853716978[248] = 0.0;
   out_4511350820853716978[249] = 0.0;
   out_4511350820853716978[250] = 0.0;
   out_4511350820853716978[251] = 0.0;
   out_4511350820853716978[252] = 0.0;
   out_4511350820853716978[253] = 0.0;
   out_4511350820853716978[254] = 0.0;
   out_4511350820853716978[255] = 0.0;
   out_4511350820853716978[256] = 0.0;
   out_4511350820853716978[257] = 0.0;
   out_4511350820853716978[258] = 0.0;
   out_4511350820853716978[259] = 0.0;
   out_4511350820853716978[260] = 0.0;
   out_4511350820853716978[261] = 0.0;
   out_4511350820853716978[262] = 0.0;
   out_4511350820853716978[263] = 0.0;
   out_4511350820853716978[264] = 0.0;
   out_4511350820853716978[265] = 0.0;
   out_4511350820853716978[266] = 1.0;
   out_4511350820853716978[267] = 0.0;
   out_4511350820853716978[268] = 0.0;
   out_4511350820853716978[269] = 0.0;
   out_4511350820853716978[270] = 0.0;
   out_4511350820853716978[271] = 0.0;
   out_4511350820853716978[272] = 0.0;
   out_4511350820853716978[273] = 0.0;
   out_4511350820853716978[274] = 0.0;
   out_4511350820853716978[275] = 0.0;
   out_4511350820853716978[276] = 0.0;
   out_4511350820853716978[277] = 0.0;
   out_4511350820853716978[278] = 0.0;
   out_4511350820853716978[279] = 0.0;
   out_4511350820853716978[280] = 0.0;
   out_4511350820853716978[281] = 0.0;
   out_4511350820853716978[282] = 0.0;
   out_4511350820853716978[283] = 0.0;
   out_4511350820853716978[284] = 0.0;
   out_4511350820853716978[285] = 1.0;
   out_4511350820853716978[286] = 0.0;
   out_4511350820853716978[287] = 0.0;
   out_4511350820853716978[288] = 0.0;
   out_4511350820853716978[289] = 0.0;
   out_4511350820853716978[290] = 0.0;
   out_4511350820853716978[291] = 0.0;
   out_4511350820853716978[292] = 0.0;
   out_4511350820853716978[293] = 0.0;
   out_4511350820853716978[294] = 0.0;
   out_4511350820853716978[295] = 0.0;
   out_4511350820853716978[296] = 0.0;
   out_4511350820853716978[297] = 0.0;
   out_4511350820853716978[298] = 0.0;
   out_4511350820853716978[299] = 0.0;
   out_4511350820853716978[300] = 0.0;
   out_4511350820853716978[301] = 0.0;
   out_4511350820853716978[302] = 0.0;
   out_4511350820853716978[303] = 0.0;
   out_4511350820853716978[304] = 1.0;
   out_4511350820853716978[305] = 0.0;
   out_4511350820853716978[306] = 0.0;
   out_4511350820853716978[307] = 0.0;
   out_4511350820853716978[308] = 0.0;
   out_4511350820853716978[309] = 0.0;
   out_4511350820853716978[310] = 0.0;
   out_4511350820853716978[311] = 0.0;
   out_4511350820853716978[312] = 0.0;
   out_4511350820853716978[313] = 0.0;
   out_4511350820853716978[314] = 0.0;
   out_4511350820853716978[315] = 0.0;
   out_4511350820853716978[316] = 0.0;
   out_4511350820853716978[317] = 0.0;
   out_4511350820853716978[318] = 0.0;
   out_4511350820853716978[319] = 0.0;
   out_4511350820853716978[320] = 0.0;
   out_4511350820853716978[321] = 0.0;
   out_4511350820853716978[322] = 0.0;
   out_4511350820853716978[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7798990968952072689) {
   out_7798990968952072689[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7798990968952072689[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7798990968952072689[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7798990968952072689[3] = dt*state[12] + state[3];
   out_7798990968952072689[4] = dt*state[13] + state[4];
   out_7798990968952072689[5] = dt*state[14] + state[5];
   out_7798990968952072689[6] = state[6];
   out_7798990968952072689[7] = state[7];
   out_7798990968952072689[8] = state[8];
   out_7798990968952072689[9] = state[9];
   out_7798990968952072689[10] = state[10];
   out_7798990968952072689[11] = state[11];
   out_7798990968952072689[12] = state[12];
   out_7798990968952072689[13] = state[13];
   out_7798990968952072689[14] = state[14];
   out_7798990968952072689[15] = state[15];
   out_7798990968952072689[16] = state[16];
   out_7798990968952072689[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1090844645560653435) {
   out_1090844645560653435[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1090844645560653435[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1090844645560653435[2] = 0;
   out_1090844645560653435[3] = 0;
   out_1090844645560653435[4] = 0;
   out_1090844645560653435[5] = 0;
   out_1090844645560653435[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1090844645560653435[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1090844645560653435[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1090844645560653435[9] = 0;
   out_1090844645560653435[10] = 0;
   out_1090844645560653435[11] = 0;
   out_1090844645560653435[12] = 0;
   out_1090844645560653435[13] = 0;
   out_1090844645560653435[14] = 0;
   out_1090844645560653435[15] = 0;
   out_1090844645560653435[16] = 0;
   out_1090844645560653435[17] = 0;
   out_1090844645560653435[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1090844645560653435[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1090844645560653435[20] = 0;
   out_1090844645560653435[21] = 0;
   out_1090844645560653435[22] = 0;
   out_1090844645560653435[23] = 0;
   out_1090844645560653435[24] = 0;
   out_1090844645560653435[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1090844645560653435[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1090844645560653435[27] = 0;
   out_1090844645560653435[28] = 0;
   out_1090844645560653435[29] = 0;
   out_1090844645560653435[30] = 0;
   out_1090844645560653435[31] = 0;
   out_1090844645560653435[32] = 0;
   out_1090844645560653435[33] = 0;
   out_1090844645560653435[34] = 0;
   out_1090844645560653435[35] = 0;
   out_1090844645560653435[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1090844645560653435[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1090844645560653435[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1090844645560653435[39] = 0;
   out_1090844645560653435[40] = 0;
   out_1090844645560653435[41] = 0;
   out_1090844645560653435[42] = 0;
   out_1090844645560653435[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1090844645560653435[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1090844645560653435[45] = 0;
   out_1090844645560653435[46] = 0;
   out_1090844645560653435[47] = 0;
   out_1090844645560653435[48] = 0;
   out_1090844645560653435[49] = 0;
   out_1090844645560653435[50] = 0;
   out_1090844645560653435[51] = 0;
   out_1090844645560653435[52] = 0;
   out_1090844645560653435[53] = 0;
   out_1090844645560653435[54] = 0;
   out_1090844645560653435[55] = 0;
   out_1090844645560653435[56] = 0;
   out_1090844645560653435[57] = 1;
   out_1090844645560653435[58] = 0;
   out_1090844645560653435[59] = 0;
   out_1090844645560653435[60] = 0;
   out_1090844645560653435[61] = 0;
   out_1090844645560653435[62] = 0;
   out_1090844645560653435[63] = 0;
   out_1090844645560653435[64] = 0;
   out_1090844645560653435[65] = 0;
   out_1090844645560653435[66] = dt;
   out_1090844645560653435[67] = 0;
   out_1090844645560653435[68] = 0;
   out_1090844645560653435[69] = 0;
   out_1090844645560653435[70] = 0;
   out_1090844645560653435[71] = 0;
   out_1090844645560653435[72] = 0;
   out_1090844645560653435[73] = 0;
   out_1090844645560653435[74] = 0;
   out_1090844645560653435[75] = 0;
   out_1090844645560653435[76] = 1;
   out_1090844645560653435[77] = 0;
   out_1090844645560653435[78] = 0;
   out_1090844645560653435[79] = 0;
   out_1090844645560653435[80] = 0;
   out_1090844645560653435[81] = 0;
   out_1090844645560653435[82] = 0;
   out_1090844645560653435[83] = 0;
   out_1090844645560653435[84] = 0;
   out_1090844645560653435[85] = dt;
   out_1090844645560653435[86] = 0;
   out_1090844645560653435[87] = 0;
   out_1090844645560653435[88] = 0;
   out_1090844645560653435[89] = 0;
   out_1090844645560653435[90] = 0;
   out_1090844645560653435[91] = 0;
   out_1090844645560653435[92] = 0;
   out_1090844645560653435[93] = 0;
   out_1090844645560653435[94] = 0;
   out_1090844645560653435[95] = 1;
   out_1090844645560653435[96] = 0;
   out_1090844645560653435[97] = 0;
   out_1090844645560653435[98] = 0;
   out_1090844645560653435[99] = 0;
   out_1090844645560653435[100] = 0;
   out_1090844645560653435[101] = 0;
   out_1090844645560653435[102] = 0;
   out_1090844645560653435[103] = 0;
   out_1090844645560653435[104] = dt;
   out_1090844645560653435[105] = 0;
   out_1090844645560653435[106] = 0;
   out_1090844645560653435[107] = 0;
   out_1090844645560653435[108] = 0;
   out_1090844645560653435[109] = 0;
   out_1090844645560653435[110] = 0;
   out_1090844645560653435[111] = 0;
   out_1090844645560653435[112] = 0;
   out_1090844645560653435[113] = 0;
   out_1090844645560653435[114] = 1;
   out_1090844645560653435[115] = 0;
   out_1090844645560653435[116] = 0;
   out_1090844645560653435[117] = 0;
   out_1090844645560653435[118] = 0;
   out_1090844645560653435[119] = 0;
   out_1090844645560653435[120] = 0;
   out_1090844645560653435[121] = 0;
   out_1090844645560653435[122] = 0;
   out_1090844645560653435[123] = 0;
   out_1090844645560653435[124] = 0;
   out_1090844645560653435[125] = 0;
   out_1090844645560653435[126] = 0;
   out_1090844645560653435[127] = 0;
   out_1090844645560653435[128] = 0;
   out_1090844645560653435[129] = 0;
   out_1090844645560653435[130] = 0;
   out_1090844645560653435[131] = 0;
   out_1090844645560653435[132] = 0;
   out_1090844645560653435[133] = 1;
   out_1090844645560653435[134] = 0;
   out_1090844645560653435[135] = 0;
   out_1090844645560653435[136] = 0;
   out_1090844645560653435[137] = 0;
   out_1090844645560653435[138] = 0;
   out_1090844645560653435[139] = 0;
   out_1090844645560653435[140] = 0;
   out_1090844645560653435[141] = 0;
   out_1090844645560653435[142] = 0;
   out_1090844645560653435[143] = 0;
   out_1090844645560653435[144] = 0;
   out_1090844645560653435[145] = 0;
   out_1090844645560653435[146] = 0;
   out_1090844645560653435[147] = 0;
   out_1090844645560653435[148] = 0;
   out_1090844645560653435[149] = 0;
   out_1090844645560653435[150] = 0;
   out_1090844645560653435[151] = 0;
   out_1090844645560653435[152] = 1;
   out_1090844645560653435[153] = 0;
   out_1090844645560653435[154] = 0;
   out_1090844645560653435[155] = 0;
   out_1090844645560653435[156] = 0;
   out_1090844645560653435[157] = 0;
   out_1090844645560653435[158] = 0;
   out_1090844645560653435[159] = 0;
   out_1090844645560653435[160] = 0;
   out_1090844645560653435[161] = 0;
   out_1090844645560653435[162] = 0;
   out_1090844645560653435[163] = 0;
   out_1090844645560653435[164] = 0;
   out_1090844645560653435[165] = 0;
   out_1090844645560653435[166] = 0;
   out_1090844645560653435[167] = 0;
   out_1090844645560653435[168] = 0;
   out_1090844645560653435[169] = 0;
   out_1090844645560653435[170] = 0;
   out_1090844645560653435[171] = 1;
   out_1090844645560653435[172] = 0;
   out_1090844645560653435[173] = 0;
   out_1090844645560653435[174] = 0;
   out_1090844645560653435[175] = 0;
   out_1090844645560653435[176] = 0;
   out_1090844645560653435[177] = 0;
   out_1090844645560653435[178] = 0;
   out_1090844645560653435[179] = 0;
   out_1090844645560653435[180] = 0;
   out_1090844645560653435[181] = 0;
   out_1090844645560653435[182] = 0;
   out_1090844645560653435[183] = 0;
   out_1090844645560653435[184] = 0;
   out_1090844645560653435[185] = 0;
   out_1090844645560653435[186] = 0;
   out_1090844645560653435[187] = 0;
   out_1090844645560653435[188] = 0;
   out_1090844645560653435[189] = 0;
   out_1090844645560653435[190] = 1;
   out_1090844645560653435[191] = 0;
   out_1090844645560653435[192] = 0;
   out_1090844645560653435[193] = 0;
   out_1090844645560653435[194] = 0;
   out_1090844645560653435[195] = 0;
   out_1090844645560653435[196] = 0;
   out_1090844645560653435[197] = 0;
   out_1090844645560653435[198] = 0;
   out_1090844645560653435[199] = 0;
   out_1090844645560653435[200] = 0;
   out_1090844645560653435[201] = 0;
   out_1090844645560653435[202] = 0;
   out_1090844645560653435[203] = 0;
   out_1090844645560653435[204] = 0;
   out_1090844645560653435[205] = 0;
   out_1090844645560653435[206] = 0;
   out_1090844645560653435[207] = 0;
   out_1090844645560653435[208] = 0;
   out_1090844645560653435[209] = 1;
   out_1090844645560653435[210] = 0;
   out_1090844645560653435[211] = 0;
   out_1090844645560653435[212] = 0;
   out_1090844645560653435[213] = 0;
   out_1090844645560653435[214] = 0;
   out_1090844645560653435[215] = 0;
   out_1090844645560653435[216] = 0;
   out_1090844645560653435[217] = 0;
   out_1090844645560653435[218] = 0;
   out_1090844645560653435[219] = 0;
   out_1090844645560653435[220] = 0;
   out_1090844645560653435[221] = 0;
   out_1090844645560653435[222] = 0;
   out_1090844645560653435[223] = 0;
   out_1090844645560653435[224] = 0;
   out_1090844645560653435[225] = 0;
   out_1090844645560653435[226] = 0;
   out_1090844645560653435[227] = 0;
   out_1090844645560653435[228] = 1;
   out_1090844645560653435[229] = 0;
   out_1090844645560653435[230] = 0;
   out_1090844645560653435[231] = 0;
   out_1090844645560653435[232] = 0;
   out_1090844645560653435[233] = 0;
   out_1090844645560653435[234] = 0;
   out_1090844645560653435[235] = 0;
   out_1090844645560653435[236] = 0;
   out_1090844645560653435[237] = 0;
   out_1090844645560653435[238] = 0;
   out_1090844645560653435[239] = 0;
   out_1090844645560653435[240] = 0;
   out_1090844645560653435[241] = 0;
   out_1090844645560653435[242] = 0;
   out_1090844645560653435[243] = 0;
   out_1090844645560653435[244] = 0;
   out_1090844645560653435[245] = 0;
   out_1090844645560653435[246] = 0;
   out_1090844645560653435[247] = 1;
   out_1090844645560653435[248] = 0;
   out_1090844645560653435[249] = 0;
   out_1090844645560653435[250] = 0;
   out_1090844645560653435[251] = 0;
   out_1090844645560653435[252] = 0;
   out_1090844645560653435[253] = 0;
   out_1090844645560653435[254] = 0;
   out_1090844645560653435[255] = 0;
   out_1090844645560653435[256] = 0;
   out_1090844645560653435[257] = 0;
   out_1090844645560653435[258] = 0;
   out_1090844645560653435[259] = 0;
   out_1090844645560653435[260] = 0;
   out_1090844645560653435[261] = 0;
   out_1090844645560653435[262] = 0;
   out_1090844645560653435[263] = 0;
   out_1090844645560653435[264] = 0;
   out_1090844645560653435[265] = 0;
   out_1090844645560653435[266] = 1;
   out_1090844645560653435[267] = 0;
   out_1090844645560653435[268] = 0;
   out_1090844645560653435[269] = 0;
   out_1090844645560653435[270] = 0;
   out_1090844645560653435[271] = 0;
   out_1090844645560653435[272] = 0;
   out_1090844645560653435[273] = 0;
   out_1090844645560653435[274] = 0;
   out_1090844645560653435[275] = 0;
   out_1090844645560653435[276] = 0;
   out_1090844645560653435[277] = 0;
   out_1090844645560653435[278] = 0;
   out_1090844645560653435[279] = 0;
   out_1090844645560653435[280] = 0;
   out_1090844645560653435[281] = 0;
   out_1090844645560653435[282] = 0;
   out_1090844645560653435[283] = 0;
   out_1090844645560653435[284] = 0;
   out_1090844645560653435[285] = 1;
   out_1090844645560653435[286] = 0;
   out_1090844645560653435[287] = 0;
   out_1090844645560653435[288] = 0;
   out_1090844645560653435[289] = 0;
   out_1090844645560653435[290] = 0;
   out_1090844645560653435[291] = 0;
   out_1090844645560653435[292] = 0;
   out_1090844645560653435[293] = 0;
   out_1090844645560653435[294] = 0;
   out_1090844645560653435[295] = 0;
   out_1090844645560653435[296] = 0;
   out_1090844645560653435[297] = 0;
   out_1090844645560653435[298] = 0;
   out_1090844645560653435[299] = 0;
   out_1090844645560653435[300] = 0;
   out_1090844645560653435[301] = 0;
   out_1090844645560653435[302] = 0;
   out_1090844645560653435[303] = 0;
   out_1090844645560653435[304] = 1;
   out_1090844645560653435[305] = 0;
   out_1090844645560653435[306] = 0;
   out_1090844645560653435[307] = 0;
   out_1090844645560653435[308] = 0;
   out_1090844645560653435[309] = 0;
   out_1090844645560653435[310] = 0;
   out_1090844645560653435[311] = 0;
   out_1090844645560653435[312] = 0;
   out_1090844645560653435[313] = 0;
   out_1090844645560653435[314] = 0;
   out_1090844645560653435[315] = 0;
   out_1090844645560653435[316] = 0;
   out_1090844645560653435[317] = 0;
   out_1090844645560653435[318] = 0;
   out_1090844645560653435[319] = 0;
   out_1090844645560653435[320] = 0;
   out_1090844645560653435[321] = 0;
   out_1090844645560653435[322] = 0;
   out_1090844645560653435[323] = 1;
}
void h_4(double *state, double *unused, double *out_5541669256308558196) {
   out_5541669256308558196[0] = state[6] + state[9];
   out_5541669256308558196[1] = state[7] + state[10];
   out_5541669256308558196[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4433010845204104364) {
   out_4433010845204104364[0] = 0;
   out_4433010845204104364[1] = 0;
   out_4433010845204104364[2] = 0;
   out_4433010845204104364[3] = 0;
   out_4433010845204104364[4] = 0;
   out_4433010845204104364[5] = 0;
   out_4433010845204104364[6] = 1;
   out_4433010845204104364[7] = 0;
   out_4433010845204104364[8] = 0;
   out_4433010845204104364[9] = 1;
   out_4433010845204104364[10] = 0;
   out_4433010845204104364[11] = 0;
   out_4433010845204104364[12] = 0;
   out_4433010845204104364[13] = 0;
   out_4433010845204104364[14] = 0;
   out_4433010845204104364[15] = 0;
   out_4433010845204104364[16] = 0;
   out_4433010845204104364[17] = 0;
   out_4433010845204104364[18] = 0;
   out_4433010845204104364[19] = 0;
   out_4433010845204104364[20] = 0;
   out_4433010845204104364[21] = 0;
   out_4433010845204104364[22] = 0;
   out_4433010845204104364[23] = 0;
   out_4433010845204104364[24] = 0;
   out_4433010845204104364[25] = 1;
   out_4433010845204104364[26] = 0;
   out_4433010845204104364[27] = 0;
   out_4433010845204104364[28] = 1;
   out_4433010845204104364[29] = 0;
   out_4433010845204104364[30] = 0;
   out_4433010845204104364[31] = 0;
   out_4433010845204104364[32] = 0;
   out_4433010845204104364[33] = 0;
   out_4433010845204104364[34] = 0;
   out_4433010845204104364[35] = 0;
   out_4433010845204104364[36] = 0;
   out_4433010845204104364[37] = 0;
   out_4433010845204104364[38] = 0;
   out_4433010845204104364[39] = 0;
   out_4433010845204104364[40] = 0;
   out_4433010845204104364[41] = 0;
   out_4433010845204104364[42] = 0;
   out_4433010845204104364[43] = 0;
   out_4433010845204104364[44] = 1;
   out_4433010845204104364[45] = 0;
   out_4433010845204104364[46] = 0;
   out_4433010845204104364[47] = 1;
   out_4433010845204104364[48] = 0;
   out_4433010845204104364[49] = 0;
   out_4433010845204104364[50] = 0;
   out_4433010845204104364[51] = 0;
   out_4433010845204104364[52] = 0;
   out_4433010845204104364[53] = 0;
}
void h_10(double *state, double *unused, double *out_8442308720067097339) {
   out_8442308720067097339[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8442308720067097339[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8442308720067097339[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_633494212857391340) {
   out_633494212857391340[0] = 0;
   out_633494212857391340[1] = 9.8100000000000005*cos(state[1]);
   out_633494212857391340[2] = 0;
   out_633494212857391340[3] = 0;
   out_633494212857391340[4] = -state[8];
   out_633494212857391340[5] = state[7];
   out_633494212857391340[6] = 0;
   out_633494212857391340[7] = state[5];
   out_633494212857391340[8] = -state[4];
   out_633494212857391340[9] = 0;
   out_633494212857391340[10] = 0;
   out_633494212857391340[11] = 0;
   out_633494212857391340[12] = 1;
   out_633494212857391340[13] = 0;
   out_633494212857391340[14] = 0;
   out_633494212857391340[15] = 1;
   out_633494212857391340[16] = 0;
   out_633494212857391340[17] = 0;
   out_633494212857391340[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_633494212857391340[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_633494212857391340[20] = 0;
   out_633494212857391340[21] = state[8];
   out_633494212857391340[22] = 0;
   out_633494212857391340[23] = -state[6];
   out_633494212857391340[24] = -state[5];
   out_633494212857391340[25] = 0;
   out_633494212857391340[26] = state[3];
   out_633494212857391340[27] = 0;
   out_633494212857391340[28] = 0;
   out_633494212857391340[29] = 0;
   out_633494212857391340[30] = 0;
   out_633494212857391340[31] = 1;
   out_633494212857391340[32] = 0;
   out_633494212857391340[33] = 0;
   out_633494212857391340[34] = 1;
   out_633494212857391340[35] = 0;
   out_633494212857391340[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_633494212857391340[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_633494212857391340[38] = 0;
   out_633494212857391340[39] = -state[7];
   out_633494212857391340[40] = state[6];
   out_633494212857391340[41] = 0;
   out_633494212857391340[42] = state[4];
   out_633494212857391340[43] = -state[3];
   out_633494212857391340[44] = 0;
   out_633494212857391340[45] = 0;
   out_633494212857391340[46] = 0;
   out_633494212857391340[47] = 0;
   out_633494212857391340[48] = 0;
   out_633494212857391340[49] = 0;
   out_633494212857391340[50] = 1;
   out_633494212857391340[51] = 0;
   out_633494212857391340[52] = 0;
   out_633494212857391340[53] = 1;
}
void h_13(double *state, double *unused, double *out_2185692630840571247) {
   out_2185692630840571247[0] = state[3];
   out_2185692630840571247[1] = state[4];
   out_2185692630840571247[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3177620363112596565) {
   out_3177620363112596565[0] = 0;
   out_3177620363112596565[1] = 0;
   out_3177620363112596565[2] = 0;
   out_3177620363112596565[3] = 1;
   out_3177620363112596565[4] = 0;
   out_3177620363112596565[5] = 0;
   out_3177620363112596565[6] = 0;
   out_3177620363112596565[7] = 0;
   out_3177620363112596565[8] = 0;
   out_3177620363112596565[9] = 0;
   out_3177620363112596565[10] = 0;
   out_3177620363112596565[11] = 0;
   out_3177620363112596565[12] = 0;
   out_3177620363112596565[13] = 0;
   out_3177620363112596565[14] = 0;
   out_3177620363112596565[15] = 0;
   out_3177620363112596565[16] = 0;
   out_3177620363112596565[17] = 0;
   out_3177620363112596565[18] = 0;
   out_3177620363112596565[19] = 0;
   out_3177620363112596565[20] = 0;
   out_3177620363112596565[21] = 0;
   out_3177620363112596565[22] = 1;
   out_3177620363112596565[23] = 0;
   out_3177620363112596565[24] = 0;
   out_3177620363112596565[25] = 0;
   out_3177620363112596565[26] = 0;
   out_3177620363112596565[27] = 0;
   out_3177620363112596565[28] = 0;
   out_3177620363112596565[29] = 0;
   out_3177620363112596565[30] = 0;
   out_3177620363112596565[31] = 0;
   out_3177620363112596565[32] = 0;
   out_3177620363112596565[33] = 0;
   out_3177620363112596565[34] = 0;
   out_3177620363112596565[35] = 0;
   out_3177620363112596565[36] = 0;
   out_3177620363112596565[37] = 0;
   out_3177620363112596565[38] = 0;
   out_3177620363112596565[39] = 0;
   out_3177620363112596565[40] = 0;
   out_3177620363112596565[41] = 1;
   out_3177620363112596565[42] = 0;
   out_3177620363112596565[43] = 0;
   out_3177620363112596565[44] = 0;
   out_3177620363112596565[45] = 0;
   out_3177620363112596565[46] = 0;
   out_3177620363112596565[47] = 0;
   out_3177620363112596565[48] = 0;
   out_3177620363112596565[49] = 0;
   out_3177620363112596565[50] = 0;
   out_3177620363112596565[51] = 0;
   out_3177620363112596565[52] = 0;
   out_3177620363112596565[53] = 0;
}
void h_14(double *state, double *unused, double *out_6116622353207554135) {
   out_6116622353207554135[0] = state[6];
   out_6116622353207554135[1] = state[7];
   out_6116622353207554135[2] = state[8];
}
void H_14(double *state, double *unused, double *out_469769988864619835) {
   out_469769988864619835[0] = 0;
   out_469769988864619835[1] = 0;
   out_469769988864619835[2] = 0;
   out_469769988864619835[3] = 0;
   out_469769988864619835[4] = 0;
   out_469769988864619835[5] = 0;
   out_469769988864619835[6] = 1;
   out_469769988864619835[7] = 0;
   out_469769988864619835[8] = 0;
   out_469769988864619835[9] = 0;
   out_469769988864619835[10] = 0;
   out_469769988864619835[11] = 0;
   out_469769988864619835[12] = 0;
   out_469769988864619835[13] = 0;
   out_469769988864619835[14] = 0;
   out_469769988864619835[15] = 0;
   out_469769988864619835[16] = 0;
   out_469769988864619835[17] = 0;
   out_469769988864619835[18] = 0;
   out_469769988864619835[19] = 0;
   out_469769988864619835[20] = 0;
   out_469769988864619835[21] = 0;
   out_469769988864619835[22] = 0;
   out_469769988864619835[23] = 0;
   out_469769988864619835[24] = 0;
   out_469769988864619835[25] = 1;
   out_469769988864619835[26] = 0;
   out_469769988864619835[27] = 0;
   out_469769988864619835[28] = 0;
   out_469769988864619835[29] = 0;
   out_469769988864619835[30] = 0;
   out_469769988864619835[31] = 0;
   out_469769988864619835[32] = 0;
   out_469769988864619835[33] = 0;
   out_469769988864619835[34] = 0;
   out_469769988864619835[35] = 0;
   out_469769988864619835[36] = 0;
   out_469769988864619835[37] = 0;
   out_469769988864619835[38] = 0;
   out_469769988864619835[39] = 0;
   out_469769988864619835[40] = 0;
   out_469769988864619835[41] = 0;
   out_469769988864619835[42] = 0;
   out_469769988864619835[43] = 0;
   out_469769988864619835[44] = 1;
   out_469769988864619835[45] = 0;
   out_469769988864619835[46] = 0;
   out_469769988864619835[47] = 0;
   out_469769988864619835[48] = 0;
   out_469769988864619835[49] = 0;
   out_469769988864619835[50] = 0;
   out_469769988864619835[51] = 0;
   out_469769988864619835[52] = 0;
   out_469769988864619835[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_8181974343239834075) {
  err_fun(nom_x, delta_x, out_8181974343239834075);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7890514734592212978) {
  inv_err_fun(nom_x, true_x, out_7890514734592212978);
}
void pose_H_mod_fun(double *state, double *out_4511350820853716978) {
  H_mod_fun(state, out_4511350820853716978);
}
void pose_f_fun(double *state, double dt, double *out_7798990968952072689) {
  f_fun(state,  dt, out_7798990968952072689);
}
void pose_F_fun(double *state, double dt, double *out_1090844645560653435) {
  F_fun(state,  dt, out_1090844645560653435);
}
void pose_h_4(double *state, double *unused, double *out_5541669256308558196) {
  h_4(state, unused, out_5541669256308558196);
}
void pose_H_4(double *state, double *unused, double *out_4433010845204104364) {
  H_4(state, unused, out_4433010845204104364);
}
void pose_h_10(double *state, double *unused, double *out_8442308720067097339) {
  h_10(state, unused, out_8442308720067097339);
}
void pose_H_10(double *state, double *unused, double *out_633494212857391340) {
  H_10(state, unused, out_633494212857391340);
}
void pose_h_13(double *state, double *unused, double *out_2185692630840571247) {
  h_13(state, unused, out_2185692630840571247);
}
void pose_H_13(double *state, double *unused, double *out_3177620363112596565) {
  H_13(state, unused, out_3177620363112596565);
}
void pose_h_14(double *state, double *unused, double *out_6116622353207554135) {
  h_14(state, unused, out_6116622353207554135);
}
void pose_H_14(double *state, double *unused, double *out_469769988864619835) {
  H_14(state, unused, out_469769988864619835);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
