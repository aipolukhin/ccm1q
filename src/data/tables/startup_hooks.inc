/* Startup and termination callbacks. */

static CrtInitializer crt_cpp_initializers[1] CCM1Q_DATA_START(crt_cpp_initializers) = {0};
CCM1Q_ZERO_SPAN(4);
static CrtInitializer crt_c_initializers[3] CCM1Q_DATA_AT(crt_c_initializers) = {
    0, (CrtInitializer)initialize_stdio, initialize_clock,
};
CCM1Q_ZERO_SPAN(4);
static CrtInitializer crt_pre_terminators[3] CCM1Q_DATA_AT(crt_pre_terminators) = {
    0, (CrtInitializer)finish_stdio, (CrtInitializer)finish_console,
};
CCM1Q_ZERO_SPAN(4);
static CrtInitializer crt_terminators[1] CCM1Q_DATA_AT(crt_terminators) = {0};
CCM1Q_ZERO_SPAN(4);

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(crt_cpp_initializers, crt_cpp_initializers, 0)
CCM1Q_DATA_ALIAS(crt_c_initializers, crt_c_initializers, 0)
CCM1Q_DATA_ALIAS(crt_pre_terminators, crt_pre_terminators, 0)
CCM1Q_DATA_ALIAS(crt_terminators, crt_terminators, 0)
