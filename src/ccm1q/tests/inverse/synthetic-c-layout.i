/* Token boundaries from the expression printer only; unfolding inserted
   newlines must reproduce the flat expression byte for byte. String tokens
   are additionally checked on the affected real generated firmware functions.
   @expect front_layout result result = sink( */
extern int result, alpha_long_name, beta_long_name, gamma_long_name, delta_long_name, epsilon_long_name;
extern int sink(int, int, int, int, int);
void layout(void)
{
    result = sink(alpha_long_name, beta_long_name, gamma_long_name, delta_long_name, epsilon_long_name);
}
