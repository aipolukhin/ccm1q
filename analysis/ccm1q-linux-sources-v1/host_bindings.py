"""Translate recovered symbol spellings for the ELF link."""

import json
import re


def symbol(name):
    return 'ccm_' + name.encode().hex()


def bindings(code):
    def replace(m):
        value=json.loads(m[1])
        if '\n' in value or ' ' in value:return m[0]
        return '__asm__("'+symbol(value)+'")'
    return re.sub(r'\b__asm(?:__)?\s*\(\s*("(?:\\.|[^"\\])*?")\s*\)',replace,code)


RUNTIME_BINDINGS=(
    ('start','rt_start_compiler'),                    # 00498390
    ('FUN_00498390','rt_start_compiler'),
    ('LAB_0049845f','rt_startup_exception_filter'),    # startup scope table
    ('LAB_0049847a','rt_startup_exception_handler'),
    ('__global_unwind2','rt_global_unwind'),          # 0049b250
    ('FUN_0049b250','rt_global_unwind'),
    ('__unwind_handler','rt_unwind_handler'),          # 0049b270
    ('FUN_0049b270','rt_unwind_handler'),
    ('__local_unwind2','rt_local_unwind'),              # 0049b292
    ('FUN_0049b292','rt_local_unwind'),
    ('__abnormal_termination','rt_abnormal_termination'), # 0049b2fa
    ('FUN_0049b2fa','rt_abnormal_termination'),
    ('__NLG_Notify1','rt_nlg_notify1'),                 # 0049b31d
    ('FUN_0049b31d','rt_nlg_notify1'),
    ('__NLG_Notify','rt_nlg_notify'),                   # 0049b326
    ('FUN_0049b326','rt_nlg_notify'),
    ('__rt_probe_read4@4','rt_probe_read4'),            # 0049b340
    ('FUN_0049b340','rt_probe_read4'),
    ('DAT_0049b37c','rt_probe_access_filter'),         # probe scope table
    ('DAT_0049b390','rt_probe_access_handler'),
    ('__except_handler3','rt_except_handler3'),        # 0049bb7c
    ('FUN_0049bb7c','rt_except_handler3'),
    ('__seh_longjmp_unwind@4','rt_seh_longjmp_unwind'), # 0049bc39
    ('FUN_0049bc39','rt_seh_longjmp_unwind'),
    ('RtlUnwind','rt_rtl_unwind'),                      # 0049ec20
    ('FUN_0049ec20','rt_rtl_unwind'),
    ('_clock','rt_clock'),                             # 00497eb0
    ('FUN_00497eb0','rt_clock'),
    ('FUN_00497ef0','rt_init_clock'),
    ('DAT_00497ef0','rt_init_clock'),
    ('FUN_0049e2d0','rt_fptrap'),
    ('__fptrap','rt_fptrap'),
    ('_calloc','rt_calloc'),                            # 0049a8c0
    ('FUN_0049a8c0','rt_calloc'),
    ('__strdup','rt_strdup'),                           # 0049c3a0
    ('FUN_0049c3a0','rt_strdup'),
    ('_memcpy_0','rt_memmove'),                         # 0049c7a0
    ('FUN_0049c7a0','rt_memmove'),
    ('_wcslen','rt_wcslen'),                            # 0049d890
    ('FUN_0049d890','rt_wcslen'),
    ('_wcsncnt','rt_wcsncnt'),                          # 0049e9e0
    ('FUN_0049e9e0','rt_wcsncnt'),
    ('_strpbrk','rt_strpbrk'),                          # 0049e200
    ('FUN_0049e200','rt_strpbrk'),
    ('_remove','rt_remove'),                            # 0049ec30
    ('FUN_0049ec30','rt_remove'),
    ('__flush','rt_flush'),                             # 00497f50
    ('FUN_00497f50','rt_flush'),
    ('__flushall','rt_flushall'),                       # 00497fc0
    ('FUN_00497fc0','rt_flushall'),
    ('_flsall','rt_flsall'),                            # 00497fd0
    ('FUN_00497fd0','rt_flsall'),
    ('__fcloseall','rt_fcloseall'),                     # 0049a920
    ('FUN_0049a920','rt_fcloseall'),
    ('_fwrite','rt_fwrite'),                           # 0049aad0
    ('FUN_0049aad0','rt_fwrite'),
    ('__write','rt_write'),                            # 0049ac50
    ('FUN_0049ac50','rt_write'),
    ('__commit','rt_commit'),                          # 0049b700
    ('FUN_0049b700','rt_commit'),
    ('__flsbuf','rt_flsbuf'),                       # 00497380
    ('FUN_00497380','rt_flsbuf'),
    ('__read','rt_read'),                           # 0049b3e0
    ('FUN_0049b3e0','rt_read'),
    ('__lseek','rt_lseek'),                         # 0049ae80
    ('FUN_0049ae80','rt_lseek'),
    ('__setmode','rt_setmode'),                     # 0049eba0
    ('FUN_0049eba0','rt_setmode'),
    ('__chsize','rt_chsize'),                       # 0049e2e0
    ('FUN_0049e2e0','rt_chsize'),
    ('__get_osfhandle','rt_get_osfhandle'),         # 0049caf0
    ('FUN_0049caf0','rt_get_osfhandle'),
    ('__getbuf','rt_getbuf'),                       # 0049af40
    ('FUN_0049af40','rt_getbuf'),
    ('__freebuf','rt_freebuf'),                     # 0049c0e0
    ('FUN_0049c0e0','rt_freebuf'),
    ('__fsopen','rt_fsopen'),                       # 004976f0
    ('FUN_004976f0','rt_fsopen'),
    ('__openfile','rt_openfile'),                   # 0049afc0
    ('FUN_0049afc0','rt_openfile'),
    ('__getstream','rt_getstream'),                 # 0049b1d0
    ('FUN_0049b1d0','rt_getstream'),
    ('__sopen','rt_sopen'),                         # 0049cb40
    ('FUN_0049cb40','rt_sopen'),
    ('__alloc_osfhnd','rt_alloc_osfhnd'),           # 0049c8f0
    ('FUN_0049c8f0','rt_alloc_osfhnd'),
    ('__set_osfhnd','rt_set_osfhnd'),               # 0049c9b0
    ('FUN_0049c9b0','rt_set_osfhnd'),
    ('__free_osfhnd','rt_free_osfhnd'),             # 0049ca60
    ('FUN_0049ca60','rt_free_osfhnd'),
    ('_atol','rt_atol'),                               # 00498ff0
    ('FUN_00498ff0','rt_atol'),
    ('_atoi','rt_atoi'),                               # 004990a0
    ('FUN_004990a0','rt_atoi'),
    ('FUN_00499150','rt_getch'),
    ('__getextendedkeycode','rt_get_extended_keycode'), # 00499350
    ('FUN_00499350','rt_get_extended_keycode'),
    ('__isatty','rt_isatty'),                           # 0049af90
    ('FUN_0049af90','rt_isatty'),
    ('__getdcwd','rt_getdcwd'),                        # 004989e0
    ('FUN_004989e0','rt_getdcwd'),
    ('__validdrive','rt_validdrive'),                   # 00498b10
    ('FUN_00498b10','rt_validdrive'),
    ('_strtol','rt_strtol'),                            # 00498c10
    ('_strtoxl','rt_strtoxl'),                          # 00498c30
    ('_strtoul','rt_strtoul'),                          # 00498e80
    ('__isctype','rt_isctype'),                         # 00497280
    ('___crtGetStringTypeA','rt_crt_get_string_type_a'), # 0049a9a0
    ('__setmbcp','rt_set_multibyte_code_page'),          # 00499830
    ('_getSystemCP','rt_get_system_code_page'),         # 00499a10
    ('_CPtoLCID','rt_code_page_to_locale'),             # 00499a60
    ('_setSBCS','rt_reset_multibyte_code_page'),         # 00499ac0
    ('___initmbctable','rt_init_multibyte_table'),       # 00499af0
    ('__dosmaperr','rt_dos_map_error'),                 # 0049bfa0
    ('FUN_0049bfa0','rt_dos_map_error'),
    ('__mbspbrk','rt_mbspbrk'),                         # 0049c270
    ('__mbsnbcpy','rt_mbsnbcpy'),                       # 0049c310
    ('__mbscmp','rt_mbscmp'),                           # 0049c3d0
    ('__mbsdec','rt_mbsdec'),                           # 0049c480
    ('__mbsicmp','rt_mbsicmp'),                         # 0049c4e0
    ('_toupper','rt_toupper'),                          # 0049beb0
    ('___crtLCMapStringA','rt_crt_lcmap_string_a'),      # 0049d950
    ('_strncnt','rt_strncnt'),                          # 0049db80
    ('_strncnt_0','rt_strncnt'),                        # 0049dea0
    ('__strcmpi','rt_stricmp'),                         # 0049e240
    ('__mbschr','rt_mbschr'),                           # 0049ea20
    ('_tolower','rt_tolower'),                          # 0049eab0
    ('__fileno','rt_fileno'),                           # 0049ecc0
    ('FUN_0049ecc0','rt_fileno'),
    ('__dtoxmode','rt_dos_file_mode'),                  # 0049ece0
    ('__stat','rt_stat'),                              # 0049edc0
    ('FUN_0049edc0','rt_stat'),
    ('_IsRootUNCName','rt_is_root_unc_path'),           # 0049f160
    ('FUN_0049f160','rt_is_root_unc_path'),
    ('__mbsrchr','rt_mbsrchr'),                         # 0049f1e0
    ('___loctotime_t','rt_local_time32'),               # 0049f250
    ('FUN_0049f250','rt_local_time32'),
    ('__ftime','rt_ftime'),                         # 0049b650
    ('FUN_0049b650','rt_ftime'),
    ('_mktime','rt_mktime32'),                      # 0049cf60
    ('FUN_0049cf60','rt_mktime32'),
    ('__make_time_t','rt_make_time32'),             # 0049cf70
    ('FUN_0049cf70','rt_make_time32'),
    ('___tzset','rt_ensure_tz'),                    # 0049d1d0
    ('FUN_0049d1d0','rt_ensure_tz'),
    ('__tzset','rt_tzset'),                         # 0049d1f0
    ('FUN_0049d1f0','rt_tzset'),
    ('__isindst','rt_isindst'),                     # 0049d4a0
    ('FUN_0049d4a0','rt_isindst'),
    ('_cvtdate','rt_cvtdate'),                      # 0049d700
    ('FUN_0049d700','rt_cvtdate'),
    ('_gmtime','rt_gmtime32'),                      # 0049e450
    ('FUN_0049e450','rt_gmtime32'),
    ('_localtime','rt_localtime32'),                # 0049e5a0
    ('FUN_0049e5a0','rt_localtime32'),
    ('__fullpath','rt_fullpath'),                       # 0049f340
    ('FUN_0049f340','rt_fullpath'),
    ('_get_int_arg','rt_read_format_int'),             # 0049a6a0
    ('FUN_0049a6a0','rt_read_format_int'),
    ('_get_int64_arg','rt_read_format_int64'),          # 0049a6b0
    ('FUN_0049a6b0','rt_read_format_int64'),
    ('_get_short_arg','rt_read_format_short'),          # 0049a6d0
    ('FUN_0049a6d0','rt_read_format_short'),
    ('__aulldiv','rt_unsigned_divide64'),              # 0049c6b0
    ('FUN_0049c6b0','rt_unsigned_divide64'),
    ('__aullrem','rt_unsigned_remainder64'),           # 0049c720
    ('FUN_0049c720','rt_unsigned_remainder64'),
    ('__stbuf','rt_start_stdio_buffer'),               # 00499b00
    ('FUN_00499b00','rt_start_stdio_buffer'),
    ('__ftbuf','rt_finish_stdio_buffer'),              # 00499ba0
    ('FUN_00499ba0','rt_finish_stdio_buffer'),
    ('__output','rt_format_output'),                  # 00499bf0
    ('FUN_00499bf0','rt_format_output'),
    ('_write_char','rt_write_format_character'),      # 0049a5d0
    ('FUN_0049a5d0','rt_write_format_character'),
    ('_write_multi_char','rt_write_format_padding'),  # 0049a620
    ('FUN_0049a620','rt_write_format_padding'),
    ('_write_string','rt_write_format_string'),        # 0049a660
    ('FUN_0049a660','rt_write_format_string'),
    ('__nh_malloc','rt_allocate_with_new_handler'),    # 00498920
    ('FUN_00498920','rt_allocate_with_new_handler'),
    ('__heap_alloc','rt_allocate_heap'),              # 00498960
    ('FUN_00498960','rt_allocate_heap'),
    ('__heap_init','rt_init_heap'),                    # 0049b3c0
    ('FUN_0049b3c0','rt_init_heap'),
    ('__callnewh','rt_call_new_handler'),              # 0049be90
    ('FUN_0049be90','rt_call_new_handler'),
    ('_ctrlevent_capture@4','rt_capture_console_event'), # 00498630
    ('FUN_00498630','rt_capture_console_event'),
    ('_raise','rt_raise_signal'),                     # 00498680
    ('FUN_00498680','rt_raise_signal'),
    ('_siglookup','rt_lookup_signal_action'),         # 00498810
    ('FUN_00498810','rt_lookup_signal_action'),
    ('__XcptFilter','rt_exception_filter'),           # 0049b770
    ('FUN_0049b770','rt_exception_filter'),
    ('_xcptlookup','rt_lookup_exception_action'),     # 0049b8d0
    ('FUN_0049b8d0','rt_lookup_exception_action'),
    ('PE_library_00497110','rt_init_stdio'),          # C initializer table
    ('FUN_00497110','rt_init_stdio'),
    ('PE_library_004971e0','rt_end_stdio'),           # pre-termination table
    ('FUN_004971e0','rt_end_stdio'),
    ('__cinit','rt_init_crt'),                        # 00497780
    ('FUN_00497780','rt_init_crt'),
    ('_doexit','rt_do_exit'),                         # 004977f0
    ('FUN_004977f0','rt_do_exit'),
    ('__initterm','rt_run_initializers'),             # 004978a0
    ('FUN_004978a0','rt_run_initializers'),
    ('__ioinit','rt_init_io'),                        # 0049a6e0
    ('FUN_0049a6e0','rt_init_io'),
    ('PE_library_0049c210','rt_terminate_console'),    # pre-termination table
    ('FUN_0049c210','rt_terminate_console'),
    ('__exit','rt_quick_exit'),                       # 004977d0
    ('FUN_004977d0','rt_quick_exit'),
    ('___setargv__at_00496b10','rt_set_crt_arguments'),
    ('FUN_00496b10','rt_set_crt_arguments'),
    ('_parse_cmdline','rt_parse_command_line'),      # 00496bc0
    ('FUN_00496bc0','rt_parse_command_line'),
    ('__cwild','rt_expand_wildcard_arguments'),      # 00499420
    ('FUN_00499420','rt_expand_wildcard_arguments'),
    ('_match','rt_match_wildcard_argument'),          # 00499530
    ('FUN_00499530','rt_match_wildcard_argument'),
    ('_sort','rt_sort_wildcard_arguments'),           # 00499750
    ('FUN_00499750','rt_sort_wildcard_arguments'),
    ('_find','rt_find_wildcard_file'),                # 00499790
    ('FUN_00499790','rt_find_wildcard_file'),
    ('__setenvp','rt_set_crt_environment'),          # 0049b900
    ('FUN_0049b900','rt_set_crt_environment'),
    ('___crtGetEnvironmentStringsA','rt_get_crt_environment_block'), # 0049b9e0
    ('FUN_0049b9e0','rt_get_crt_environment_block'),
    ('_copy_environ','rt_copy_crt_environment'),     # 0049e180
    ('FUN_0049e180','rt_copy_crt_environment'),
    ('__amsg_exit','rt_fatal_crt_error'),            # 004984a0
    ('FUN_004984a0','rt_fatal_crt_error'),
    ('__FF_MSGBANNER','rt_write_crt_banner'),        # 0049bc60
    ('FUN_0049bc60','rt_write_crt_banner'),
    ('__NMSG_WRITE','rt_write_crt_message'),         # 0049bca0
    ('FUN_0049bca0','rt_write_crt_message'),
    ('___crtMessageBoxA','rt_crt_message_box_a'),    # 0049d8b0
    ('FUN_0049d8b0','rt_crt_message_box_a'),
    ('_wctomb','rt_wctomb'),                         # 0049c610
    ('FUN_0049c610','rt_wctomb'),
    ('_wcstombs','rt_wcstombs'),                     # 0049e770
    ('FUN_0049e770','rt_wcstombs'),
    ('__mbctolower','rt_mbctolower'),                # 0049f400
    ('FUN_0049f400','rt_mbctolower'),
    ('___crtCompareStringA','rt_crt_compare_string_a'), # 0049dbb0
    ('FUN_0049dbb0','rt_crt_compare_string_a'),
    ('__mbsnbicoll','rt_mbsnbicoll'),                # 0049c120
    ('FUN_0049c120','rt_mbsnbicoll'),
    ('___wtomb_environ','rt_convert_wide_environment'), # 0049c160
    ('FUN_0049c160','rt_convert_wide_environment'),
    ('___crtsetenv','rt_set_crt_environment_value'), # 0049ded0
    ('FUN_0049ded0','rt_set_crt_environment_value'),
    ('_findenv','rt_find_crt_environment'),         # 0049e120
    ('FUN_0049e120','rt_find_crt_environment'),
)
