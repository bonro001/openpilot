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
void err_fun(double *nom_x, double *delta_x, double *out_3155080755332201564) {
   out_3155080755332201564[0] = delta_x[0] + nom_x[0];
   out_3155080755332201564[1] = delta_x[1] + nom_x[1];
   out_3155080755332201564[2] = delta_x[2] + nom_x[2];
   out_3155080755332201564[3] = delta_x[3] + nom_x[3];
   out_3155080755332201564[4] = delta_x[4] + nom_x[4];
   out_3155080755332201564[5] = delta_x[5] + nom_x[5];
   out_3155080755332201564[6] = delta_x[6] + nom_x[6];
   out_3155080755332201564[7] = delta_x[7] + nom_x[7];
   out_3155080755332201564[8] = delta_x[8] + nom_x[8];
   out_3155080755332201564[9] = delta_x[9] + nom_x[9];
   out_3155080755332201564[10] = delta_x[10] + nom_x[10];
   out_3155080755332201564[11] = delta_x[11] + nom_x[11];
   out_3155080755332201564[12] = delta_x[12] + nom_x[12];
   out_3155080755332201564[13] = delta_x[13] + nom_x[13];
   out_3155080755332201564[14] = delta_x[14] + nom_x[14];
   out_3155080755332201564[15] = delta_x[15] + nom_x[15];
   out_3155080755332201564[16] = delta_x[16] + nom_x[16];
   out_3155080755332201564[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7140681236974773007) {
   out_7140681236974773007[0] = -nom_x[0] + true_x[0];
   out_7140681236974773007[1] = -nom_x[1] + true_x[1];
   out_7140681236974773007[2] = -nom_x[2] + true_x[2];
   out_7140681236974773007[3] = -nom_x[3] + true_x[3];
   out_7140681236974773007[4] = -nom_x[4] + true_x[4];
   out_7140681236974773007[5] = -nom_x[5] + true_x[5];
   out_7140681236974773007[6] = -nom_x[6] + true_x[6];
   out_7140681236974773007[7] = -nom_x[7] + true_x[7];
   out_7140681236974773007[8] = -nom_x[8] + true_x[8];
   out_7140681236974773007[9] = -nom_x[9] + true_x[9];
   out_7140681236974773007[10] = -nom_x[10] + true_x[10];
   out_7140681236974773007[11] = -nom_x[11] + true_x[11];
   out_7140681236974773007[12] = -nom_x[12] + true_x[12];
   out_7140681236974773007[13] = -nom_x[13] + true_x[13];
   out_7140681236974773007[14] = -nom_x[14] + true_x[14];
   out_7140681236974773007[15] = -nom_x[15] + true_x[15];
   out_7140681236974773007[16] = -nom_x[16] + true_x[16];
   out_7140681236974773007[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4209820754244777954) {
   out_4209820754244777954[0] = 1.0;
   out_4209820754244777954[1] = 0.0;
   out_4209820754244777954[2] = 0.0;
   out_4209820754244777954[3] = 0.0;
   out_4209820754244777954[4] = 0.0;
   out_4209820754244777954[5] = 0.0;
   out_4209820754244777954[6] = 0.0;
   out_4209820754244777954[7] = 0.0;
   out_4209820754244777954[8] = 0.0;
   out_4209820754244777954[9] = 0.0;
   out_4209820754244777954[10] = 0.0;
   out_4209820754244777954[11] = 0.0;
   out_4209820754244777954[12] = 0.0;
   out_4209820754244777954[13] = 0.0;
   out_4209820754244777954[14] = 0.0;
   out_4209820754244777954[15] = 0.0;
   out_4209820754244777954[16] = 0.0;
   out_4209820754244777954[17] = 0.0;
   out_4209820754244777954[18] = 0.0;
   out_4209820754244777954[19] = 1.0;
   out_4209820754244777954[20] = 0.0;
   out_4209820754244777954[21] = 0.0;
   out_4209820754244777954[22] = 0.0;
   out_4209820754244777954[23] = 0.0;
   out_4209820754244777954[24] = 0.0;
   out_4209820754244777954[25] = 0.0;
   out_4209820754244777954[26] = 0.0;
   out_4209820754244777954[27] = 0.0;
   out_4209820754244777954[28] = 0.0;
   out_4209820754244777954[29] = 0.0;
   out_4209820754244777954[30] = 0.0;
   out_4209820754244777954[31] = 0.0;
   out_4209820754244777954[32] = 0.0;
   out_4209820754244777954[33] = 0.0;
   out_4209820754244777954[34] = 0.0;
   out_4209820754244777954[35] = 0.0;
   out_4209820754244777954[36] = 0.0;
   out_4209820754244777954[37] = 0.0;
   out_4209820754244777954[38] = 1.0;
   out_4209820754244777954[39] = 0.0;
   out_4209820754244777954[40] = 0.0;
   out_4209820754244777954[41] = 0.0;
   out_4209820754244777954[42] = 0.0;
   out_4209820754244777954[43] = 0.0;
   out_4209820754244777954[44] = 0.0;
   out_4209820754244777954[45] = 0.0;
   out_4209820754244777954[46] = 0.0;
   out_4209820754244777954[47] = 0.0;
   out_4209820754244777954[48] = 0.0;
   out_4209820754244777954[49] = 0.0;
   out_4209820754244777954[50] = 0.0;
   out_4209820754244777954[51] = 0.0;
   out_4209820754244777954[52] = 0.0;
   out_4209820754244777954[53] = 0.0;
   out_4209820754244777954[54] = 0.0;
   out_4209820754244777954[55] = 0.0;
   out_4209820754244777954[56] = 0.0;
   out_4209820754244777954[57] = 1.0;
   out_4209820754244777954[58] = 0.0;
   out_4209820754244777954[59] = 0.0;
   out_4209820754244777954[60] = 0.0;
   out_4209820754244777954[61] = 0.0;
   out_4209820754244777954[62] = 0.0;
   out_4209820754244777954[63] = 0.0;
   out_4209820754244777954[64] = 0.0;
   out_4209820754244777954[65] = 0.0;
   out_4209820754244777954[66] = 0.0;
   out_4209820754244777954[67] = 0.0;
   out_4209820754244777954[68] = 0.0;
   out_4209820754244777954[69] = 0.0;
   out_4209820754244777954[70] = 0.0;
   out_4209820754244777954[71] = 0.0;
   out_4209820754244777954[72] = 0.0;
   out_4209820754244777954[73] = 0.0;
   out_4209820754244777954[74] = 0.0;
   out_4209820754244777954[75] = 0.0;
   out_4209820754244777954[76] = 1.0;
   out_4209820754244777954[77] = 0.0;
   out_4209820754244777954[78] = 0.0;
   out_4209820754244777954[79] = 0.0;
   out_4209820754244777954[80] = 0.0;
   out_4209820754244777954[81] = 0.0;
   out_4209820754244777954[82] = 0.0;
   out_4209820754244777954[83] = 0.0;
   out_4209820754244777954[84] = 0.0;
   out_4209820754244777954[85] = 0.0;
   out_4209820754244777954[86] = 0.0;
   out_4209820754244777954[87] = 0.0;
   out_4209820754244777954[88] = 0.0;
   out_4209820754244777954[89] = 0.0;
   out_4209820754244777954[90] = 0.0;
   out_4209820754244777954[91] = 0.0;
   out_4209820754244777954[92] = 0.0;
   out_4209820754244777954[93] = 0.0;
   out_4209820754244777954[94] = 0.0;
   out_4209820754244777954[95] = 1.0;
   out_4209820754244777954[96] = 0.0;
   out_4209820754244777954[97] = 0.0;
   out_4209820754244777954[98] = 0.0;
   out_4209820754244777954[99] = 0.0;
   out_4209820754244777954[100] = 0.0;
   out_4209820754244777954[101] = 0.0;
   out_4209820754244777954[102] = 0.0;
   out_4209820754244777954[103] = 0.0;
   out_4209820754244777954[104] = 0.0;
   out_4209820754244777954[105] = 0.0;
   out_4209820754244777954[106] = 0.0;
   out_4209820754244777954[107] = 0.0;
   out_4209820754244777954[108] = 0.0;
   out_4209820754244777954[109] = 0.0;
   out_4209820754244777954[110] = 0.0;
   out_4209820754244777954[111] = 0.0;
   out_4209820754244777954[112] = 0.0;
   out_4209820754244777954[113] = 0.0;
   out_4209820754244777954[114] = 1.0;
   out_4209820754244777954[115] = 0.0;
   out_4209820754244777954[116] = 0.0;
   out_4209820754244777954[117] = 0.0;
   out_4209820754244777954[118] = 0.0;
   out_4209820754244777954[119] = 0.0;
   out_4209820754244777954[120] = 0.0;
   out_4209820754244777954[121] = 0.0;
   out_4209820754244777954[122] = 0.0;
   out_4209820754244777954[123] = 0.0;
   out_4209820754244777954[124] = 0.0;
   out_4209820754244777954[125] = 0.0;
   out_4209820754244777954[126] = 0.0;
   out_4209820754244777954[127] = 0.0;
   out_4209820754244777954[128] = 0.0;
   out_4209820754244777954[129] = 0.0;
   out_4209820754244777954[130] = 0.0;
   out_4209820754244777954[131] = 0.0;
   out_4209820754244777954[132] = 0.0;
   out_4209820754244777954[133] = 1.0;
   out_4209820754244777954[134] = 0.0;
   out_4209820754244777954[135] = 0.0;
   out_4209820754244777954[136] = 0.0;
   out_4209820754244777954[137] = 0.0;
   out_4209820754244777954[138] = 0.0;
   out_4209820754244777954[139] = 0.0;
   out_4209820754244777954[140] = 0.0;
   out_4209820754244777954[141] = 0.0;
   out_4209820754244777954[142] = 0.0;
   out_4209820754244777954[143] = 0.0;
   out_4209820754244777954[144] = 0.0;
   out_4209820754244777954[145] = 0.0;
   out_4209820754244777954[146] = 0.0;
   out_4209820754244777954[147] = 0.0;
   out_4209820754244777954[148] = 0.0;
   out_4209820754244777954[149] = 0.0;
   out_4209820754244777954[150] = 0.0;
   out_4209820754244777954[151] = 0.0;
   out_4209820754244777954[152] = 1.0;
   out_4209820754244777954[153] = 0.0;
   out_4209820754244777954[154] = 0.0;
   out_4209820754244777954[155] = 0.0;
   out_4209820754244777954[156] = 0.0;
   out_4209820754244777954[157] = 0.0;
   out_4209820754244777954[158] = 0.0;
   out_4209820754244777954[159] = 0.0;
   out_4209820754244777954[160] = 0.0;
   out_4209820754244777954[161] = 0.0;
   out_4209820754244777954[162] = 0.0;
   out_4209820754244777954[163] = 0.0;
   out_4209820754244777954[164] = 0.0;
   out_4209820754244777954[165] = 0.0;
   out_4209820754244777954[166] = 0.0;
   out_4209820754244777954[167] = 0.0;
   out_4209820754244777954[168] = 0.0;
   out_4209820754244777954[169] = 0.0;
   out_4209820754244777954[170] = 0.0;
   out_4209820754244777954[171] = 1.0;
   out_4209820754244777954[172] = 0.0;
   out_4209820754244777954[173] = 0.0;
   out_4209820754244777954[174] = 0.0;
   out_4209820754244777954[175] = 0.0;
   out_4209820754244777954[176] = 0.0;
   out_4209820754244777954[177] = 0.0;
   out_4209820754244777954[178] = 0.0;
   out_4209820754244777954[179] = 0.0;
   out_4209820754244777954[180] = 0.0;
   out_4209820754244777954[181] = 0.0;
   out_4209820754244777954[182] = 0.0;
   out_4209820754244777954[183] = 0.0;
   out_4209820754244777954[184] = 0.0;
   out_4209820754244777954[185] = 0.0;
   out_4209820754244777954[186] = 0.0;
   out_4209820754244777954[187] = 0.0;
   out_4209820754244777954[188] = 0.0;
   out_4209820754244777954[189] = 0.0;
   out_4209820754244777954[190] = 1.0;
   out_4209820754244777954[191] = 0.0;
   out_4209820754244777954[192] = 0.0;
   out_4209820754244777954[193] = 0.0;
   out_4209820754244777954[194] = 0.0;
   out_4209820754244777954[195] = 0.0;
   out_4209820754244777954[196] = 0.0;
   out_4209820754244777954[197] = 0.0;
   out_4209820754244777954[198] = 0.0;
   out_4209820754244777954[199] = 0.0;
   out_4209820754244777954[200] = 0.0;
   out_4209820754244777954[201] = 0.0;
   out_4209820754244777954[202] = 0.0;
   out_4209820754244777954[203] = 0.0;
   out_4209820754244777954[204] = 0.0;
   out_4209820754244777954[205] = 0.0;
   out_4209820754244777954[206] = 0.0;
   out_4209820754244777954[207] = 0.0;
   out_4209820754244777954[208] = 0.0;
   out_4209820754244777954[209] = 1.0;
   out_4209820754244777954[210] = 0.0;
   out_4209820754244777954[211] = 0.0;
   out_4209820754244777954[212] = 0.0;
   out_4209820754244777954[213] = 0.0;
   out_4209820754244777954[214] = 0.0;
   out_4209820754244777954[215] = 0.0;
   out_4209820754244777954[216] = 0.0;
   out_4209820754244777954[217] = 0.0;
   out_4209820754244777954[218] = 0.0;
   out_4209820754244777954[219] = 0.0;
   out_4209820754244777954[220] = 0.0;
   out_4209820754244777954[221] = 0.0;
   out_4209820754244777954[222] = 0.0;
   out_4209820754244777954[223] = 0.0;
   out_4209820754244777954[224] = 0.0;
   out_4209820754244777954[225] = 0.0;
   out_4209820754244777954[226] = 0.0;
   out_4209820754244777954[227] = 0.0;
   out_4209820754244777954[228] = 1.0;
   out_4209820754244777954[229] = 0.0;
   out_4209820754244777954[230] = 0.0;
   out_4209820754244777954[231] = 0.0;
   out_4209820754244777954[232] = 0.0;
   out_4209820754244777954[233] = 0.0;
   out_4209820754244777954[234] = 0.0;
   out_4209820754244777954[235] = 0.0;
   out_4209820754244777954[236] = 0.0;
   out_4209820754244777954[237] = 0.0;
   out_4209820754244777954[238] = 0.0;
   out_4209820754244777954[239] = 0.0;
   out_4209820754244777954[240] = 0.0;
   out_4209820754244777954[241] = 0.0;
   out_4209820754244777954[242] = 0.0;
   out_4209820754244777954[243] = 0.0;
   out_4209820754244777954[244] = 0.0;
   out_4209820754244777954[245] = 0.0;
   out_4209820754244777954[246] = 0.0;
   out_4209820754244777954[247] = 1.0;
   out_4209820754244777954[248] = 0.0;
   out_4209820754244777954[249] = 0.0;
   out_4209820754244777954[250] = 0.0;
   out_4209820754244777954[251] = 0.0;
   out_4209820754244777954[252] = 0.0;
   out_4209820754244777954[253] = 0.0;
   out_4209820754244777954[254] = 0.0;
   out_4209820754244777954[255] = 0.0;
   out_4209820754244777954[256] = 0.0;
   out_4209820754244777954[257] = 0.0;
   out_4209820754244777954[258] = 0.0;
   out_4209820754244777954[259] = 0.0;
   out_4209820754244777954[260] = 0.0;
   out_4209820754244777954[261] = 0.0;
   out_4209820754244777954[262] = 0.0;
   out_4209820754244777954[263] = 0.0;
   out_4209820754244777954[264] = 0.0;
   out_4209820754244777954[265] = 0.0;
   out_4209820754244777954[266] = 1.0;
   out_4209820754244777954[267] = 0.0;
   out_4209820754244777954[268] = 0.0;
   out_4209820754244777954[269] = 0.0;
   out_4209820754244777954[270] = 0.0;
   out_4209820754244777954[271] = 0.0;
   out_4209820754244777954[272] = 0.0;
   out_4209820754244777954[273] = 0.0;
   out_4209820754244777954[274] = 0.0;
   out_4209820754244777954[275] = 0.0;
   out_4209820754244777954[276] = 0.0;
   out_4209820754244777954[277] = 0.0;
   out_4209820754244777954[278] = 0.0;
   out_4209820754244777954[279] = 0.0;
   out_4209820754244777954[280] = 0.0;
   out_4209820754244777954[281] = 0.0;
   out_4209820754244777954[282] = 0.0;
   out_4209820754244777954[283] = 0.0;
   out_4209820754244777954[284] = 0.0;
   out_4209820754244777954[285] = 1.0;
   out_4209820754244777954[286] = 0.0;
   out_4209820754244777954[287] = 0.0;
   out_4209820754244777954[288] = 0.0;
   out_4209820754244777954[289] = 0.0;
   out_4209820754244777954[290] = 0.0;
   out_4209820754244777954[291] = 0.0;
   out_4209820754244777954[292] = 0.0;
   out_4209820754244777954[293] = 0.0;
   out_4209820754244777954[294] = 0.0;
   out_4209820754244777954[295] = 0.0;
   out_4209820754244777954[296] = 0.0;
   out_4209820754244777954[297] = 0.0;
   out_4209820754244777954[298] = 0.0;
   out_4209820754244777954[299] = 0.0;
   out_4209820754244777954[300] = 0.0;
   out_4209820754244777954[301] = 0.0;
   out_4209820754244777954[302] = 0.0;
   out_4209820754244777954[303] = 0.0;
   out_4209820754244777954[304] = 1.0;
   out_4209820754244777954[305] = 0.0;
   out_4209820754244777954[306] = 0.0;
   out_4209820754244777954[307] = 0.0;
   out_4209820754244777954[308] = 0.0;
   out_4209820754244777954[309] = 0.0;
   out_4209820754244777954[310] = 0.0;
   out_4209820754244777954[311] = 0.0;
   out_4209820754244777954[312] = 0.0;
   out_4209820754244777954[313] = 0.0;
   out_4209820754244777954[314] = 0.0;
   out_4209820754244777954[315] = 0.0;
   out_4209820754244777954[316] = 0.0;
   out_4209820754244777954[317] = 0.0;
   out_4209820754244777954[318] = 0.0;
   out_4209820754244777954[319] = 0.0;
   out_4209820754244777954[320] = 0.0;
   out_4209820754244777954[321] = 0.0;
   out_4209820754244777954[322] = 0.0;
   out_4209820754244777954[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2263301953707737938) {
   out_2263301953707737938[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2263301953707737938[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2263301953707737938[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2263301953707737938[3] = dt*state[12] + state[3];
   out_2263301953707737938[4] = dt*state[13] + state[4];
   out_2263301953707737938[5] = dt*state[14] + state[5];
   out_2263301953707737938[6] = state[6];
   out_2263301953707737938[7] = state[7];
   out_2263301953707737938[8] = state[8];
   out_2263301953707737938[9] = state[9];
   out_2263301953707737938[10] = state[10];
   out_2263301953707737938[11] = state[11];
   out_2263301953707737938[12] = state[12];
   out_2263301953707737938[13] = state[13];
   out_2263301953707737938[14] = state[14];
   out_2263301953707737938[15] = state[15];
   out_2263301953707737938[16] = state[16];
   out_2263301953707737938[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7257766148590477576) {
   out_7257766148590477576[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7257766148590477576[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7257766148590477576[2] = 0;
   out_7257766148590477576[3] = 0;
   out_7257766148590477576[4] = 0;
   out_7257766148590477576[5] = 0;
   out_7257766148590477576[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7257766148590477576[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7257766148590477576[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7257766148590477576[9] = 0;
   out_7257766148590477576[10] = 0;
   out_7257766148590477576[11] = 0;
   out_7257766148590477576[12] = 0;
   out_7257766148590477576[13] = 0;
   out_7257766148590477576[14] = 0;
   out_7257766148590477576[15] = 0;
   out_7257766148590477576[16] = 0;
   out_7257766148590477576[17] = 0;
   out_7257766148590477576[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7257766148590477576[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7257766148590477576[20] = 0;
   out_7257766148590477576[21] = 0;
   out_7257766148590477576[22] = 0;
   out_7257766148590477576[23] = 0;
   out_7257766148590477576[24] = 0;
   out_7257766148590477576[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7257766148590477576[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7257766148590477576[27] = 0;
   out_7257766148590477576[28] = 0;
   out_7257766148590477576[29] = 0;
   out_7257766148590477576[30] = 0;
   out_7257766148590477576[31] = 0;
   out_7257766148590477576[32] = 0;
   out_7257766148590477576[33] = 0;
   out_7257766148590477576[34] = 0;
   out_7257766148590477576[35] = 0;
   out_7257766148590477576[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7257766148590477576[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7257766148590477576[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7257766148590477576[39] = 0;
   out_7257766148590477576[40] = 0;
   out_7257766148590477576[41] = 0;
   out_7257766148590477576[42] = 0;
   out_7257766148590477576[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7257766148590477576[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7257766148590477576[45] = 0;
   out_7257766148590477576[46] = 0;
   out_7257766148590477576[47] = 0;
   out_7257766148590477576[48] = 0;
   out_7257766148590477576[49] = 0;
   out_7257766148590477576[50] = 0;
   out_7257766148590477576[51] = 0;
   out_7257766148590477576[52] = 0;
   out_7257766148590477576[53] = 0;
   out_7257766148590477576[54] = 0;
   out_7257766148590477576[55] = 0;
   out_7257766148590477576[56] = 0;
   out_7257766148590477576[57] = 1;
   out_7257766148590477576[58] = 0;
   out_7257766148590477576[59] = 0;
   out_7257766148590477576[60] = 0;
   out_7257766148590477576[61] = 0;
   out_7257766148590477576[62] = 0;
   out_7257766148590477576[63] = 0;
   out_7257766148590477576[64] = 0;
   out_7257766148590477576[65] = 0;
   out_7257766148590477576[66] = dt;
   out_7257766148590477576[67] = 0;
   out_7257766148590477576[68] = 0;
   out_7257766148590477576[69] = 0;
   out_7257766148590477576[70] = 0;
   out_7257766148590477576[71] = 0;
   out_7257766148590477576[72] = 0;
   out_7257766148590477576[73] = 0;
   out_7257766148590477576[74] = 0;
   out_7257766148590477576[75] = 0;
   out_7257766148590477576[76] = 1;
   out_7257766148590477576[77] = 0;
   out_7257766148590477576[78] = 0;
   out_7257766148590477576[79] = 0;
   out_7257766148590477576[80] = 0;
   out_7257766148590477576[81] = 0;
   out_7257766148590477576[82] = 0;
   out_7257766148590477576[83] = 0;
   out_7257766148590477576[84] = 0;
   out_7257766148590477576[85] = dt;
   out_7257766148590477576[86] = 0;
   out_7257766148590477576[87] = 0;
   out_7257766148590477576[88] = 0;
   out_7257766148590477576[89] = 0;
   out_7257766148590477576[90] = 0;
   out_7257766148590477576[91] = 0;
   out_7257766148590477576[92] = 0;
   out_7257766148590477576[93] = 0;
   out_7257766148590477576[94] = 0;
   out_7257766148590477576[95] = 1;
   out_7257766148590477576[96] = 0;
   out_7257766148590477576[97] = 0;
   out_7257766148590477576[98] = 0;
   out_7257766148590477576[99] = 0;
   out_7257766148590477576[100] = 0;
   out_7257766148590477576[101] = 0;
   out_7257766148590477576[102] = 0;
   out_7257766148590477576[103] = 0;
   out_7257766148590477576[104] = dt;
   out_7257766148590477576[105] = 0;
   out_7257766148590477576[106] = 0;
   out_7257766148590477576[107] = 0;
   out_7257766148590477576[108] = 0;
   out_7257766148590477576[109] = 0;
   out_7257766148590477576[110] = 0;
   out_7257766148590477576[111] = 0;
   out_7257766148590477576[112] = 0;
   out_7257766148590477576[113] = 0;
   out_7257766148590477576[114] = 1;
   out_7257766148590477576[115] = 0;
   out_7257766148590477576[116] = 0;
   out_7257766148590477576[117] = 0;
   out_7257766148590477576[118] = 0;
   out_7257766148590477576[119] = 0;
   out_7257766148590477576[120] = 0;
   out_7257766148590477576[121] = 0;
   out_7257766148590477576[122] = 0;
   out_7257766148590477576[123] = 0;
   out_7257766148590477576[124] = 0;
   out_7257766148590477576[125] = 0;
   out_7257766148590477576[126] = 0;
   out_7257766148590477576[127] = 0;
   out_7257766148590477576[128] = 0;
   out_7257766148590477576[129] = 0;
   out_7257766148590477576[130] = 0;
   out_7257766148590477576[131] = 0;
   out_7257766148590477576[132] = 0;
   out_7257766148590477576[133] = 1;
   out_7257766148590477576[134] = 0;
   out_7257766148590477576[135] = 0;
   out_7257766148590477576[136] = 0;
   out_7257766148590477576[137] = 0;
   out_7257766148590477576[138] = 0;
   out_7257766148590477576[139] = 0;
   out_7257766148590477576[140] = 0;
   out_7257766148590477576[141] = 0;
   out_7257766148590477576[142] = 0;
   out_7257766148590477576[143] = 0;
   out_7257766148590477576[144] = 0;
   out_7257766148590477576[145] = 0;
   out_7257766148590477576[146] = 0;
   out_7257766148590477576[147] = 0;
   out_7257766148590477576[148] = 0;
   out_7257766148590477576[149] = 0;
   out_7257766148590477576[150] = 0;
   out_7257766148590477576[151] = 0;
   out_7257766148590477576[152] = 1;
   out_7257766148590477576[153] = 0;
   out_7257766148590477576[154] = 0;
   out_7257766148590477576[155] = 0;
   out_7257766148590477576[156] = 0;
   out_7257766148590477576[157] = 0;
   out_7257766148590477576[158] = 0;
   out_7257766148590477576[159] = 0;
   out_7257766148590477576[160] = 0;
   out_7257766148590477576[161] = 0;
   out_7257766148590477576[162] = 0;
   out_7257766148590477576[163] = 0;
   out_7257766148590477576[164] = 0;
   out_7257766148590477576[165] = 0;
   out_7257766148590477576[166] = 0;
   out_7257766148590477576[167] = 0;
   out_7257766148590477576[168] = 0;
   out_7257766148590477576[169] = 0;
   out_7257766148590477576[170] = 0;
   out_7257766148590477576[171] = 1;
   out_7257766148590477576[172] = 0;
   out_7257766148590477576[173] = 0;
   out_7257766148590477576[174] = 0;
   out_7257766148590477576[175] = 0;
   out_7257766148590477576[176] = 0;
   out_7257766148590477576[177] = 0;
   out_7257766148590477576[178] = 0;
   out_7257766148590477576[179] = 0;
   out_7257766148590477576[180] = 0;
   out_7257766148590477576[181] = 0;
   out_7257766148590477576[182] = 0;
   out_7257766148590477576[183] = 0;
   out_7257766148590477576[184] = 0;
   out_7257766148590477576[185] = 0;
   out_7257766148590477576[186] = 0;
   out_7257766148590477576[187] = 0;
   out_7257766148590477576[188] = 0;
   out_7257766148590477576[189] = 0;
   out_7257766148590477576[190] = 1;
   out_7257766148590477576[191] = 0;
   out_7257766148590477576[192] = 0;
   out_7257766148590477576[193] = 0;
   out_7257766148590477576[194] = 0;
   out_7257766148590477576[195] = 0;
   out_7257766148590477576[196] = 0;
   out_7257766148590477576[197] = 0;
   out_7257766148590477576[198] = 0;
   out_7257766148590477576[199] = 0;
   out_7257766148590477576[200] = 0;
   out_7257766148590477576[201] = 0;
   out_7257766148590477576[202] = 0;
   out_7257766148590477576[203] = 0;
   out_7257766148590477576[204] = 0;
   out_7257766148590477576[205] = 0;
   out_7257766148590477576[206] = 0;
   out_7257766148590477576[207] = 0;
   out_7257766148590477576[208] = 0;
   out_7257766148590477576[209] = 1;
   out_7257766148590477576[210] = 0;
   out_7257766148590477576[211] = 0;
   out_7257766148590477576[212] = 0;
   out_7257766148590477576[213] = 0;
   out_7257766148590477576[214] = 0;
   out_7257766148590477576[215] = 0;
   out_7257766148590477576[216] = 0;
   out_7257766148590477576[217] = 0;
   out_7257766148590477576[218] = 0;
   out_7257766148590477576[219] = 0;
   out_7257766148590477576[220] = 0;
   out_7257766148590477576[221] = 0;
   out_7257766148590477576[222] = 0;
   out_7257766148590477576[223] = 0;
   out_7257766148590477576[224] = 0;
   out_7257766148590477576[225] = 0;
   out_7257766148590477576[226] = 0;
   out_7257766148590477576[227] = 0;
   out_7257766148590477576[228] = 1;
   out_7257766148590477576[229] = 0;
   out_7257766148590477576[230] = 0;
   out_7257766148590477576[231] = 0;
   out_7257766148590477576[232] = 0;
   out_7257766148590477576[233] = 0;
   out_7257766148590477576[234] = 0;
   out_7257766148590477576[235] = 0;
   out_7257766148590477576[236] = 0;
   out_7257766148590477576[237] = 0;
   out_7257766148590477576[238] = 0;
   out_7257766148590477576[239] = 0;
   out_7257766148590477576[240] = 0;
   out_7257766148590477576[241] = 0;
   out_7257766148590477576[242] = 0;
   out_7257766148590477576[243] = 0;
   out_7257766148590477576[244] = 0;
   out_7257766148590477576[245] = 0;
   out_7257766148590477576[246] = 0;
   out_7257766148590477576[247] = 1;
   out_7257766148590477576[248] = 0;
   out_7257766148590477576[249] = 0;
   out_7257766148590477576[250] = 0;
   out_7257766148590477576[251] = 0;
   out_7257766148590477576[252] = 0;
   out_7257766148590477576[253] = 0;
   out_7257766148590477576[254] = 0;
   out_7257766148590477576[255] = 0;
   out_7257766148590477576[256] = 0;
   out_7257766148590477576[257] = 0;
   out_7257766148590477576[258] = 0;
   out_7257766148590477576[259] = 0;
   out_7257766148590477576[260] = 0;
   out_7257766148590477576[261] = 0;
   out_7257766148590477576[262] = 0;
   out_7257766148590477576[263] = 0;
   out_7257766148590477576[264] = 0;
   out_7257766148590477576[265] = 0;
   out_7257766148590477576[266] = 1;
   out_7257766148590477576[267] = 0;
   out_7257766148590477576[268] = 0;
   out_7257766148590477576[269] = 0;
   out_7257766148590477576[270] = 0;
   out_7257766148590477576[271] = 0;
   out_7257766148590477576[272] = 0;
   out_7257766148590477576[273] = 0;
   out_7257766148590477576[274] = 0;
   out_7257766148590477576[275] = 0;
   out_7257766148590477576[276] = 0;
   out_7257766148590477576[277] = 0;
   out_7257766148590477576[278] = 0;
   out_7257766148590477576[279] = 0;
   out_7257766148590477576[280] = 0;
   out_7257766148590477576[281] = 0;
   out_7257766148590477576[282] = 0;
   out_7257766148590477576[283] = 0;
   out_7257766148590477576[284] = 0;
   out_7257766148590477576[285] = 1;
   out_7257766148590477576[286] = 0;
   out_7257766148590477576[287] = 0;
   out_7257766148590477576[288] = 0;
   out_7257766148590477576[289] = 0;
   out_7257766148590477576[290] = 0;
   out_7257766148590477576[291] = 0;
   out_7257766148590477576[292] = 0;
   out_7257766148590477576[293] = 0;
   out_7257766148590477576[294] = 0;
   out_7257766148590477576[295] = 0;
   out_7257766148590477576[296] = 0;
   out_7257766148590477576[297] = 0;
   out_7257766148590477576[298] = 0;
   out_7257766148590477576[299] = 0;
   out_7257766148590477576[300] = 0;
   out_7257766148590477576[301] = 0;
   out_7257766148590477576[302] = 0;
   out_7257766148590477576[303] = 0;
   out_7257766148590477576[304] = 1;
   out_7257766148590477576[305] = 0;
   out_7257766148590477576[306] = 0;
   out_7257766148590477576[307] = 0;
   out_7257766148590477576[308] = 0;
   out_7257766148590477576[309] = 0;
   out_7257766148590477576[310] = 0;
   out_7257766148590477576[311] = 0;
   out_7257766148590477576[312] = 0;
   out_7257766148590477576[313] = 0;
   out_7257766148590477576[314] = 0;
   out_7257766148590477576[315] = 0;
   out_7257766148590477576[316] = 0;
   out_7257766148590477576[317] = 0;
   out_7257766148590477576[318] = 0;
   out_7257766148590477576[319] = 0;
   out_7257766148590477576[320] = 0;
   out_7257766148590477576[321] = 0;
   out_7257766148590477576[322] = 0;
   out_7257766148590477576[323] = 1;
}
void h_4(double *state, double *unused, double *out_7633018624863773614) {
   out_7633018624863773614[0] = state[6] + state[9];
   out_7633018624863773614[1] = state[7] + state[10];
   out_7633018624863773614[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1638261052507180767) {
   out_1638261052507180767[0] = 0;
   out_1638261052507180767[1] = 0;
   out_1638261052507180767[2] = 0;
   out_1638261052507180767[3] = 0;
   out_1638261052507180767[4] = 0;
   out_1638261052507180767[5] = 0;
   out_1638261052507180767[6] = 1;
   out_1638261052507180767[7] = 0;
   out_1638261052507180767[8] = 0;
   out_1638261052507180767[9] = 1;
   out_1638261052507180767[10] = 0;
   out_1638261052507180767[11] = 0;
   out_1638261052507180767[12] = 0;
   out_1638261052507180767[13] = 0;
   out_1638261052507180767[14] = 0;
   out_1638261052507180767[15] = 0;
   out_1638261052507180767[16] = 0;
   out_1638261052507180767[17] = 0;
   out_1638261052507180767[18] = 0;
   out_1638261052507180767[19] = 0;
   out_1638261052507180767[20] = 0;
   out_1638261052507180767[21] = 0;
   out_1638261052507180767[22] = 0;
   out_1638261052507180767[23] = 0;
   out_1638261052507180767[24] = 0;
   out_1638261052507180767[25] = 1;
   out_1638261052507180767[26] = 0;
   out_1638261052507180767[27] = 0;
   out_1638261052507180767[28] = 1;
   out_1638261052507180767[29] = 0;
   out_1638261052507180767[30] = 0;
   out_1638261052507180767[31] = 0;
   out_1638261052507180767[32] = 0;
   out_1638261052507180767[33] = 0;
   out_1638261052507180767[34] = 0;
   out_1638261052507180767[35] = 0;
   out_1638261052507180767[36] = 0;
   out_1638261052507180767[37] = 0;
   out_1638261052507180767[38] = 0;
   out_1638261052507180767[39] = 0;
   out_1638261052507180767[40] = 0;
   out_1638261052507180767[41] = 0;
   out_1638261052507180767[42] = 0;
   out_1638261052507180767[43] = 0;
   out_1638261052507180767[44] = 1;
   out_1638261052507180767[45] = 0;
   out_1638261052507180767[46] = 0;
   out_1638261052507180767[47] = 1;
   out_1638261052507180767[48] = 0;
   out_1638261052507180767[49] = 0;
   out_1638261052507180767[50] = 0;
   out_1638261052507180767[51] = 0;
   out_1638261052507180767[52] = 0;
   out_1638261052507180767[53] = 0;
}
void h_10(double *state, double *unused, double *out_230669297667663845) {
   out_230669297667663845[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_230669297667663845[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_230669297667663845[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8628795544118898032) {
   out_8628795544118898032[0] = 0;
   out_8628795544118898032[1] = 9.8100000000000005*cos(state[1]);
   out_8628795544118898032[2] = 0;
   out_8628795544118898032[3] = 0;
   out_8628795544118898032[4] = -state[8];
   out_8628795544118898032[5] = state[7];
   out_8628795544118898032[6] = 0;
   out_8628795544118898032[7] = state[5];
   out_8628795544118898032[8] = -state[4];
   out_8628795544118898032[9] = 0;
   out_8628795544118898032[10] = 0;
   out_8628795544118898032[11] = 0;
   out_8628795544118898032[12] = 1;
   out_8628795544118898032[13] = 0;
   out_8628795544118898032[14] = 0;
   out_8628795544118898032[15] = 1;
   out_8628795544118898032[16] = 0;
   out_8628795544118898032[17] = 0;
   out_8628795544118898032[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8628795544118898032[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8628795544118898032[20] = 0;
   out_8628795544118898032[21] = state[8];
   out_8628795544118898032[22] = 0;
   out_8628795544118898032[23] = -state[6];
   out_8628795544118898032[24] = -state[5];
   out_8628795544118898032[25] = 0;
   out_8628795544118898032[26] = state[3];
   out_8628795544118898032[27] = 0;
   out_8628795544118898032[28] = 0;
   out_8628795544118898032[29] = 0;
   out_8628795544118898032[30] = 0;
   out_8628795544118898032[31] = 1;
   out_8628795544118898032[32] = 0;
   out_8628795544118898032[33] = 0;
   out_8628795544118898032[34] = 1;
   out_8628795544118898032[35] = 0;
   out_8628795544118898032[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8628795544118898032[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8628795544118898032[38] = 0;
   out_8628795544118898032[39] = -state[7];
   out_8628795544118898032[40] = state[6];
   out_8628795544118898032[41] = 0;
   out_8628795544118898032[42] = state[4];
   out_8628795544118898032[43] = -state[3];
   out_8628795544118898032[44] = 0;
   out_8628795544118898032[45] = 0;
   out_8628795544118898032[46] = 0;
   out_8628795544118898032[47] = 0;
   out_8628795544118898032[48] = 0;
   out_8628795544118898032[49] = 0;
   out_8628795544118898032[50] = 1;
   out_8628795544118898032[51] = 0;
   out_8628795544118898032[52] = 0;
   out_8628795544118898032[53] = 1;
}
void h_13(double *state, double *unused, double *out_9003270586824435589) {
   out_9003270586824435589[0] = state[3];
   out_9003270586824435589[1] = state[4];
   out_9003270586824435589[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1574012772825152034) {
   out_1574012772825152034[0] = 0;
   out_1574012772825152034[1] = 0;
   out_1574012772825152034[2] = 0;
   out_1574012772825152034[3] = 1;
   out_1574012772825152034[4] = 0;
   out_1574012772825152034[5] = 0;
   out_1574012772825152034[6] = 0;
   out_1574012772825152034[7] = 0;
   out_1574012772825152034[8] = 0;
   out_1574012772825152034[9] = 0;
   out_1574012772825152034[10] = 0;
   out_1574012772825152034[11] = 0;
   out_1574012772825152034[12] = 0;
   out_1574012772825152034[13] = 0;
   out_1574012772825152034[14] = 0;
   out_1574012772825152034[15] = 0;
   out_1574012772825152034[16] = 0;
   out_1574012772825152034[17] = 0;
   out_1574012772825152034[18] = 0;
   out_1574012772825152034[19] = 0;
   out_1574012772825152034[20] = 0;
   out_1574012772825152034[21] = 0;
   out_1574012772825152034[22] = 1;
   out_1574012772825152034[23] = 0;
   out_1574012772825152034[24] = 0;
   out_1574012772825152034[25] = 0;
   out_1574012772825152034[26] = 0;
   out_1574012772825152034[27] = 0;
   out_1574012772825152034[28] = 0;
   out_1574012772825152034[29] = 0;
   out_1574012772825152034[30] = 0;
   out_1574012772825152034[31] = 0;
   out_1574012772825152034[32] = 0;
   out_1574012772825152034[33] = 0;
   out_1574012772825152034[34] = 0;
   out_1574012772825152034[35] = 0;
   out_1574012772825152034[36] = 0;
   out_1574012772825152034[37] = 0;
   out_1574012772825152034[38] = 0;
   out_1574012772825152034[39] = 0;
   out_1574012772825152034[40] = 0;
   out_1574012772825152034[41] = 1;
   out_1574012772825152034[42] = 0;
   out_1574012772825152034[43] = 0;
   out_1574012772825152034[44] = 0;
   out_1574012772825152034[45] = 0;
   out_1574012772825152034[46] = 0;
   out_1574012772825152034[47] = 0;
   out_1574012772825152034[48] = 0;
   out_1574012772825152034[49] = 0;
   out_1574012772825152034[50] = 0;
   out_1574012772825152034[51] = 0;
   out_1574012772825152034[52] = 0;
   out_1574012772825152034[53] = 0;
}
void h_14(double *state, double *unused, double *out_3572350949994399888) {
   out_3572350949994399888[0] = state[6];
   out_3572350949994399888[1] = state[7];
   out_3572350949994399888[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2324979803832303762) {
   out_2324979803832303762[0] = 0;
   out_2324979803832303762[1] = 0;
   out_2324979803832303762[2] = 0;
   out_2324979803832303762[3] = 0;
   out_2324979803832303762[4] = 0;
   out_2324979803832303762[5] = 0;
   out_2324979803832303762[6] = 1;
   out_2324979803832303762[7] = 0;
   out_2324979803832303762[8] = 0;
   out_2324979803832303762[9] = 0;
   out_2324979803832303762[10] = 0;
   out_2324979803832303762[11] = 0;
   out_2324979803832303762[12] = 0;
   out_2324979803832303762[13] = 0;
   out_2324979803832303762[14] = 0;
   out_2324979803832303762[15] = 0;
   out_2324979803832303762[16] = 0;
   out_2324979803832303762[17] = 0;
   out_2324979803832303762[18] = 0;
   out_2324979803832303762[19] = 0;
   out_2324979803832303762[20] = 0;
   out_2324979803832303762[21] = 0;
   out_2324979803832303762[22] = 0;
   out_2324979803832303762[23] = 0;
   out_2324979803832303762[24] = 0;
   out_2324979803832303762[25] = 1;
   out_2324979803832303762[26] = 0;
   out_2324979803832303762[27] = 0;
   out_2324979803832303762[28] = 0;
   out_2324979803832303762[29] = 0;
   out_2324979803832303762[30] = 0;
   out_2324979803832303762[31] = 0;
   out_2324979803832303762[32] = 0;
   out_2324979803832303762[33] = 0;
   out_2324979803832303762[34] = 0;
   out_2324979803832303762[35] = 0;
   out_2324979803832303762[36] = 0;
   out_2324979803832303762[37] = 0;
   out_2324979803832303762[38] = 0;
   out_2324979803832303762[39] = 0;
   out_2324979803832303762[40] = 0;
   out_2324979803832303762[41] = 0;
   out_2324979803832303762[42] = 0;
   out_2324979803832303762[43] = 0;
   out_2324979803832303762[44] = 1;
   out_2324979803832303762[45] = 0;
   out_2324979803832303762[46] = 0;
   out_2324979803832303762[47] = 0;
   out_2324979803832303762[48] = 0;
   out_2324979803832303762[49] = 0;
   out_2324979803832303762[50] = 0;
   out_2324979803832303762[51] = 0;
   out_2324979803832303762[52] = 0;
   out_2324979803832303762[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3155080755332201564) {
  err_fun(nom_x, delta_x, out_3155080755332201564);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7140681236974773007) {
  inv_err_fun(nom_x, true_x, out_7140681236974773007);
}
void pose_H_mod_fun(double *state, double *out_4209820754244777954) {
  H_mod_fun(state, out_4209820754244777954);
}
void pose_f_fun(double *state, double dt, double *out_2263301953707737938) {
  f_fun(state,  dt, out_2263301953707737938);
}
void pose_F_fun(double *state, double dt, double *out_7257766148590477576) {
  F_fun(state,  dt, out_7257766148590477576);
}
void pose_h_4(double *state, double *unused, double *out_7633018624863773614) {
  h_4(state, unused, out_7633018624863773614);
}
void pose_H_4(double *state, double *unused, double *out_1638261052507180767) {
  H_4(state, unused, out_1638261052507180767);
}
void pose_h_10(double *state, double *unused, double *out_230669297667663845) {
  h_10(state, unused, out_230669297667663845);
}
void pose_H_10(double *state, double *unused, double *out_8628795544118898032) {
  H_10(state, unused, out_8628795544118898032);
}
void pose_h_13(double *state, double *unused, double *out_9003270586824435589) {
  h_13(state, unused, out_9003270586824435589);
}
void pose_H_13(double *state, double *unused, double *out_1574012772825152034) {
  H_13(state, unused, out_1574012772825152034);
}
void pose_h_14(double *state, double *unused, double *out_3572350949994399888) {
  h_14(state, unused, out_3572350949994399888);
}
void pose_H_14(double *state, double *unused, double *out_2324979803832303762) {
  H_14(state, unused, out_2324979803832303762);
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
