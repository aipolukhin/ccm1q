static const double TEMP_SF_OLD = 0.015259021896696421;
const double TEMP_SF = 1.862645149230957e-06;
const double TBIAS = 500.0;
const double SEC_TO_RAD = 4.847779716889664e-06;
const double MSEC_TO_DAY = 1.0 / 86400000.0;
float table[3] = { 1.0f, 2.5f, -3.75f };
double pair[2] = { 0.1, -0.2 };
long double ld = 1.25L;
static float sf = 1.5f;
double use(int i)
{
  static double local = 0.5;
  return table[i] * sf + pair[i] + local + TEMP_SF_OLD + TBIAS * SEC_TO_RAD + MSEC_TO_DAY + ld;
}
