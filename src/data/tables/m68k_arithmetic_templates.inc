/* Assembly templates for tests and arithmetic. */

static char text_sclneg_bl[18] CCM1Q_DATA_AT(text_sclneg_bl) = "\tS$c\t$l\n\tNEG.B\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_sclneg_blext_wl[28] CCM1Q_DATA_AT(text_sclneg_blext_wl) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l";
CCM1Q_ZERO_SPAN(4);
static char text_sclneg_blext_wle[38] CCM1Q_DATA_AT(text_sclneg_blext_wle) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l\n\tEXT.L\t$l";
CCM1Q_ZERO_SPAN(2);
static char text_sclneg_blextb_ll[29] CCM1Q_DATA_AT(text_sclneg_blextb_ll) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXTB.L\t$l";
CCM1Q_ZERO_SPAN(3);
static char text_fs_clneg_bl[19] CCM1Q_DATA_AT(text_fs_clneg_bl) = "\tFS$c\t$l\n\tNEG.B\t$l";
CCM1Q_ZERO_SPAN(5);
static char text_fs_clneg_blext_wl[29] CCM1Q_DATA_AT(text_fs_clneg_blext_wl) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l";
CCM1Q_ZERO_SPAN(3);
static char text_fs_clneg_blext_wl_0[39] CCM1Q_DATA_AT(text_fs_clneg_blext_wl_0) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l\n\tEXT.L\t$l";
CCM1Q_ZERO_SPAN(1);
static char text_fs_clneg_blextb_l[30] CCM1Q_DATA_AT(text_fs_clneg_blextb_l) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXTB.L\t$l";
CCM1Q_ZERO_SPAN(2);
static char text_fb_cgmoveq_l0_lbr[52] CCM1Q_DATA_AT(text_fb_cgmoveq_l0_lbr) = "\tFB$c\t$g\n\tMOVEQ.L\t#0,$l\n\tBRA\t$G\n$g\tMOVEQ.L\t#1,$l\n$G";
CCM1Q_ZERO_SPAN(4);
static char text_tst_b_l[10] CCM1Q_DATA_AT(text_tst_b_l) = "\tTST.B\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_tst_w_l[10] CCM1Q_DATA_AT(text_tst_w_l) = "\tTST.W\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_tst_l_l[10] CCM1Q_DATA_AT(text_tst_l_l) = "\tTST.L\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_move_wl1[14] CCM1Q_DATA_AT(text_move_wl1) = "\tMOVE.W\t$l,$1";
CCM1Q_ZERO_SPAN(2);
static char text_move_ll1[14] CCM1Q_DATA_AT(text_move_ll1) = "\tMOVE.L\t$l,$1";
CCM1Q_ZERO_SPAN(2);
static char text_xntsts_yj1_tst_bd[27] CCM1Q_DATA_AT(text_xntsts_yj1_tst_bd) = "\t$x$N__tsts$y$J1\n\tTST.B\tD0";
CCM1Q_ZERO_SPAN(5);
static char text_xntstd_yj1_tst_bd[27] CCM1Q_DATA_AT(text_xntstd_yj1_tst_bd) = "\t$x$N__tstd$y$J1\n\tTST.B\tD0";
CCM1Q_ZERO_SPAN(5);
static char text_bftst_lol[19] CCM1Q_DATA_AT(text_bftst_lol) = "\tBFTST\t$l$($O:$L$)";
CCM1Q_ZERO_SPAN(5);
static char text_ftst_x_l[11] CCM1Q_DATA_AT(text_ftst_x_l) = "\tFTST.X\t$l";
CCM1Q_ZERO_SPAN(5);
static char text_ftst_s_l[11] CCM1Q_DATA_AT(text_ftst_s_l) = "\tFTST.S\t$l";
CCM1Q_ZERO_SPAN(5);
static char text_ftst_d_l[11] CCM1Q_DATA_AT(text_ftst_d_l) = "\tFTST.D\t$l";
CCM1Q_ZERO_SPAN(5);
static char text_btst_r_l[13] CCM1Q_DATA_AT(text_btst_r_l) = "\tBTST\t#$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_btst_r_8_l[15] CCM1Q_DATA_AT(text_btst_r_8_l) = "\tBTST\t#$r-8,$l";
CCM1Q_ZERO_SPAN(1);
static char text_btst_r_l_x1[16] CCM1Q_DATA_AT(text_btst_r_l_x1) = "\tBTST\t#$r,$l:x1";
static char text_btst_r_0x18_l[18] CCM1Q_DATA_AT(text_btst_r_0x18_l) = "\tBTST\t#$r-0x18,$l";
CCM1Q_ZERO_SPAN(6);
static char text_btst_r_0x10_l_x1[21] CCM1Q_DATA_AT(text_btst_r_0x10_l_x1) = "\tBTST\t#$r-0x10,$l:x1";
CCM1Q_ZERO_SPAN(3);
static char text_btst_r_8_l_x2[18] CCM1Q_DATA_AT(text_btst_r_8_l_x2) = "\tBTST\t#$r-8,$l:x2";
CCM1Q_ZERO_SPAN(6);
static char text_btst_r_l_x3[16] CCM1Q_DATA_AT(text_btst_r_l_x3) = "\tBTST\t#$r,$l:x3";
static char text_btst_l_r[13] CCM1Q_DATA_AT(text_btst_l_r) = "\tBTST\t#$l,$r";
CCM1Q_ZERO_SPAN(3);
static char text_btst_l_8_r[15] CCM1Q_DATA_AT(text_btst_l_8_r) = "\tBTST\t#$l-8,$r";
CCM1Q_ZERO_SPAN(1);
static char text_btst_l_r_x1[16] CCM1Q_DATA_AT(text_btst_l_r_x1) = "\tBTST\t#$l,$r:x1";
static char text_btst_l_0x18_r[18] CCM1Q_DATA_AT(text_btst_l_0x18_r) = "\tBTST\t#$l-0x18,$r";
CCM1Q_ZERO_SPAN(6);
static char text_btst_l_0x10_r_x1[21] CCM1Q_DATA_AT(text_btst_l_0x10_r_x1) = "\tBTST\t#$l-0x10,$r:x1";
CCM1Q_ZERO_SPAN(3);
static char text_btst_l_8_r_x2[18] CCM1Q_DATA_AT(text_btst_l_8_r_x2) = "\tBTST\t#$l-8,$r:x2";
CCM1Q_ZERO_SPAN(6);
static char text_btst_l_r_x3[16] CCM1Q_DATA_AT(text_btst_l_r_x3) = "\tBTST\t#$l,$r:x3";
static char text_subq_b_r_l[16] CCM1Q_DATA_AT(text_subq_b_r_l) = "\tSUBQ.B\t#-$r,$l";
static char text_addq_b_r_l[15] CCM1Q_DATA_AT(text_addq_b_r_l) = "\tADDQ.B\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_add_b_r_l[13] CCM1Q_DATA_AT(text_add_b_r_l) = "\tADD.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_subq_w_r_l[16] CCM1Q_DATA_AT(text_subq_w_r_l) = "\tSUBQ.W\t#-$r,$l";
static char text_add_w_r_l[13] CCM1Q_DATA_AT(text_add_w_r_l) = "\tADD.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_addq_w_r_l[15] CCM1Q_DATA_AT(text_addq_w_r_l) = "\tADDQ.W\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_lea_r_l_l[15] CCM1Q_DATA_AT(text_lea_r_l_l) = "\tLEA\t$r($l),$l";
CCM1Q_ZERO_SPAN(1);
static char text_subq_l_r_l[16] CCM1Q_DATA_AT(text_subq_l_r_l) = "\tSUBQ.L\t#-$r,$l";
static char text_add_l_r_l[13] CCM1Q_DATA_AT(text_add_l_r_l) = "\tADD.L\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_addq_l_r_l[15] CCM1Q_DATA_AT(text_addq_l_r_l) = "\tADDQ.L\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_i_moveq_l_r_1_z_add_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_add_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tADD.L\t$1,$l";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_addes_y_j2[18] CCM1Q_DATA_AT(text_x_n_addes_y_j2) = "\t$x$N__addes$y$J2";
CCM1Q_ZERO_SPAN(6);
static char text_x_n_added_y_j2[18] CCM1Q_DATA_AT(text_x_n_added_y_j2) = "\t$x$N__added$y$J2";
CCM1Q_ZERO_SPAN(6);
static char text_fadd_x_r_l[14] CCM1Q_DATA_AT(text_fadd_x_r_l) = "\tFADD.X\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fadd_s_r_l[15] CCM1Q_DATA_AT(text_fadd_s_r_l) = "\tFADD.S\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fadd_s_r_l_2[14] CCM1Q_DATA_AT(text_fadd_s_r_l_2) = "\tFADD.S\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fadd_d_r_l[14] CCM1Q_DATA_AT(text_fadd_d_r_l) = "\tFADD.D\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_addq_b_r_l_2[16] CCM1Q_DATA_AT(text_addq_b_r_l_2) = "\tADDQ.B\t#-$r,$l";
static char text_subq_b_r_l_2[15] CCM1Q_DATA_AT(text_subq_b_r_l_2) = "\tSUBQ.B\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_sub_b_r_l[13] CCM1Q_DATA_AT(text_sub_b_r_l) = "\tSUB.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_addq_w_r_l_2[16] CCM1Q_DATA_AT(text_addq_w_r_l_2) = "\tADDQ.W\t#-$r,$l";
static char text_sub_w_r_l[13] CCM1Q_DATA_AT(text_sub_w_r_l) = "\tSUB.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_subq_w_r_l_2[15] CCM1Q_DATA_AT(text_subq_w_r_l_2) = "\tSUBQ.W\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_sub_w_r_l_2[14] CCM1Q_DATA_AT(text_sub_w_r_l_2) = "\tSUB.W\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_addq_l_r_l_2[16] CCM1Q_DATA_AT(text_addq_l_r_l_2) = "\tADDQ.L\t#-$r,$l";
static char text_sub_l_r_l[13] CCM1Q_DATA_AT(text_sub_l_r_l) = "\tSUB.L\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_subq_l_r_l_2[15] CCM1Q_DATA_AT(text_subq_l_r_l_2) = "\tSUBQ.L\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_i_moveq_l_r_1_z_sub_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_sub_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tSUB.L\t$1,$l";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_subes_y_j2[18] CCM1Q_DATA_AT(text_x_n_subes_y_j2) = "\t$x$N__subes$y$J2";
CCM1Q_ZERO_SPAN(6);
static char text_x_n_subed_y_j2[18] CCM1Q_DATA_AT(text_x_n_subed_y_j2) = "\t$x$N__subed$y$J2";
CCM1Q_ZERO_SPAN(6);
static char text_fsub_x_r_l[14] CCM1Q_DATA_AT(text_fsub_x_r_l) = "\tFSUB.X\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fsub_s_r_l[15] CCM1Q_DATA_AT(text_fsub_s_r_l) = "\tFSUB.S\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fsub_s_r_l_2[14] CCM1Q_DATA_AT(text_fsub_s_r_l_2) = "\tFSUB.S\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fsub_d_r_l[14] CCM1Q_DATA_AT(text_fsub_d_r_l) = "\tFSUB.D\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_cmp_b_r_l[13] CCM1Q_DATA_AT(text_cmp_b_r_l) = "\tCMP.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_cmp_w_r_l[13] CCM1Q_DATA_AT(text_cmp_w_r_l) = "\tCMP.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_cmp_w_r_l_2[14] CCM1Q_DATA_AT(text_cmp_w_r_l_2) = "\tCMP.W\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_cmp_l_r_l[13] CCM1Q_DATA_AT(text_cmp_l_r_l) = "\tCMP.L\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_i_moveq_l_r_1_z_cmp_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_cmp_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tCMP.L\t$1,$l";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_cmps_y_j2_tst_w_d0[27] CCM1Q_DATA_AT(text_x_n_cmps_y_j2_tst_w_d0) = "\t$x$N__cmps$y$J2\n\tTST.W\tD0";
CCM1Q_ZERO_SPAN(5);
static char text_x_n_cmpd_y_j2_tst_w_d0[27] CCM1Q_DATA_AT(text_x_n_cmpd_y_j2_tst_w_d0) = "\t$x$N__cmpd$y$J2\n\tTST.W\tD0";
CCM1Q_ZERO_SPAN(5);
static char text_fcmp_x_r_l[14] CCM1Q_DATA_AT(text_fcmp_x_r_l) = "\tFCMP.X\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fcmp_s_r_l[15] CCM1Q_DATA_AT(text_fcmp_s_r_l) = "\tFCMP.S\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fcmp_s_r_l_2[14] CCM1Q_DATA_AT(text_fcmp_s_r_l_2) = "\tFCMP.S\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fcmp_d_r_l[14] CCM1Q_DATA_AT(text_fcmp_d_r_l) = "\tFCMP.D\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_mulu_w_r_l[14] CCM1Q_DATA_AT(text_mulu_w_r_l) = "\tMULU.W\t$r,$l";
static char signed_multiply_word_template_storage[18] CCM1Q_DATA_AT(signed_multiply_word_template_storage) = "\000" "\000\tMULS.W\t$r,$l";
static char text_mulu_l_r_l[14] CCM1Q_DATA_AT(text_mulu_l_r_l) = "\tMULU.L\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_x_lmul_y[12] CCM1Q_DATA_AT(text_x_lmul_y) = "\t$x__lmul$y";
CCM1Q_ZERO_SPAN(4);
static char text_exg_d0_d1_x_lmul_y_exg_d0_d1[34] CCM1Q_DATA_AT(text_exg_d0_d1_x_lmul_y_exg_d0_d1) = "\tEXG\tD0,D1\n\t$x__lmul$y\n\tEXG\tD0,D1";
CCM1Q_ZERO_SPAN(6);
static char text_x_n_mules_y_j2[18] CCM1Q_DATA_AT(text_x_n_mules_y_j2) = "\t$x$N__mules$y$J2";
CCM1Q_ZERO_SPAN(6);
static char text_x_n_muled_y_j2[18] CCM1Q_DATA_AT(text_x_n_muled_y_j2) = "\t$x$N__muled$y$J2";
CCM1Q_ZERO_SPAN(6);
static char text_fmul_x_r_l[14] CCM1Q_DATA_AT(text_fmul_x_r_l) = "\tFMUL.X\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fmul_s_r_l[15] CCM1Q_DATA_AT(text_fmul_s_r_l) = "\tFMUL.S\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fmul_s_r_l_2[14] CCM1Q_DATA_AT(text_fmul_s_r_l_2) = "\tFMUL.S\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fmul_d_r_l[14] CCM1Q_DATA_AT(text_fmul_d_r_l) = "\tFMUL.D\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_and_l_0xff_l_and_w_0xff_r_di[46] CCM1Q_DATA_AT(text_and_l_0xff_l_and_w_0xff_r_di) = "\tAND.L\t#0xff,$l\n\tAND.W\t#0xff,$r\n\tDIVU.W\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_and_l_0xffff_l_divu_w_r_l[32] CCM1Q_DATA_AT(text_and_l_0xffff_l_divu_w_r_l) = "\tAND.L\t#0xffff,$l\n\tDIVU.W\t$r,$l";
static char text_x_ldivu_y[13] CCM1Q_DATA_AT(text_x_ldivu_y) = "\t$x__ldivu$y";
CCM1Q_ZERO_SPAN(3);
static char text_divu_l_r_l[14] CCM1Q_DATA_AT(text_divu_l_r_l) = "\tDIVU.L\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_ext_w_l_ext_l_l_ext_w_r_divs[44] CCM1Q_DATA_AT(text_ext_w_l_ext_l_l_ext_w_r_divs) = "\tEXT.W\t$l\n\tEXT.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l";
CCM1Q_ZERO_SPAN(4);
static char text_extb_l_l_ext_w_r_divs_w_r_l[35] CCM1Q_DATA_AT(text_extb_l_l_ext_w_r_divs_w_r_l) = "\tEXTB.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l";
CCM1Q_ZERO_SPAN(5);
static char text_ext_l_l_divs_w_r_l[24] CCM1Q_DATA_AT(text_ext_l_l_divs_w_r_l) = "\tEXT.L\t$l\n\tDIVS.W\t$r,$l";
static char text_x_ldivs_y[13] CCM1Q_DATA_AT(text_x_ldivs_y) = "\t$x__ldivs$y";
CCM1Q_ZERO_SPAN(3);
static char text_divs_l_r_l[14] CCM1Q_DATA_AT(text_divs_l_r_l) = "\tDIVS.L\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_x_n_dives_y_j2[18] CCM1Q_DATA_AT(text_x_n_dives_y_j2) = "\t$x$N__dives$y$J2";
CCM1Q_ZERO_SPAN(6);
static char text_x_n_dived_y_j2[18] CCM1Q_DATA_AT(text_x_n_dived_y_j2) = "\t$x$N__dived$y$J2";
CCM1Q_ZERO_SPAN(6);
static char text_fdiv_x_r_l[14] CCM1Q_DATA_AT(text_fdiv_x_r_l) = "\tFDIV.X\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fdiv_s_r_l[15] CCM1Q_DATA_AT(text_fdiv_s_r_l) = "\tFDIV.S\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fdiv_s_r_l_2[14] CCM1Q_DATA_AT(text_fdiv_s_r_l_2) = "\tFDIV.S\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_fdiv_d_r_l[14] CCM1Q_DATA_AT(text_fdiv_d_r_l) = "\tFDIV.D\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_and_l_0xff_l_and_w_0xff_r_di_2[55] CCM1Q_DATA_AT(text_and_l_0xff_l_and_w_0xff_r_di_2) = "\tAND.L\t#0xff,$l\n\tAND.W\t#0xff,$r\n\tDIVU.W\t$r,$l\n\tSWAP\t$l";
CCM1Q_ZERO_SPAN(1);
static char text_and_l_0xffff_l_divu_w_r_l_sw[41] CCM1Q_DATA_AT(text_and_l_0xffff_l_divu_w_r_l_sw) = "\tAND.L\t#0xffff,$l\n\tDIVU.W\t$r,$l\n\tSWAP\t$l";
CCM1Q_ZERO_SPAN(7);
static char text_x_lmodu_y[13] CCM1Q_DATA_AT(text_x_lmodu_y) = "\t$x__lmodu$y";
CCM1Q_ZERO_SPAN(3);
static char text_divul_l_r_1_l_move_l_1_l[32] CCM1Q_DATA_AT(text_divul_l_r_1_l_move_l_1_l) = "\tDIVUL.L\t$r,$1:$l\n\tMOVE.L\t$1,$l";
static char text_move_l_r_a7_divul_l_a7_r[68] CCM1Q_DATA_AT(text_move_l_r_a7_divul_l_a7_r) = "\tMOVE.L\t$r,-(A7)\n\tDIVUL.L\t(A7),$r:$l\n\tMOVE.L\t$r,$l\n\tMOVE.L\t(A7)+,$r";
CCM1Q_ZERO_SPAN(4);
static char text_ext_w_l_ext_l_l_ext_w_r_divs_2[53] CCM1Q_DATA_AT(text_ext_w_l_ext_l_l_ext_w_r_divs_2) = "\tEXT.W\t$l\n\tEXT.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
CCM1Q_ZERO_SPAN(3);
static char text_extb_l_l_ext_w_r_divs_w_r_l_s[44] CCM1Q_DATA_AT(text_extb_l_l_ext_w_r_divs_w_r_l_s) = "\tEXTB.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
CCM1Q_ZERO_SPAN(4);
static char text_ext_l_l_divs_w_r_l_swap_l[33] CCM1Q_DATA_AT(text_ext_l_l_divs_w_r_l_swap_l) = "\tEXT.L\t$l\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
CCM1Q_ZERO_SPAN(7);
static char text_x_lmods_y[13] CCM1Q_DATA_AT(text_x_lmods_y) = "\t$x__lmods$y";
CCM1Q_ZERO_SPAN(3);
static char text_divsl_l_r_1_l_move_l_1_l[32] CCM1Q_DATA_AT(text_divsl_l_r_1_l_move_l_1_l) = "\tDIVSL.L\t$r,$1:$l\n\tMOVE.L\t$1,$l";
static char text_move_l_r_a7_divsl_l_a7_r[68] CCM1Q_DATA_AT(text_move_l_r_a7_divsl_l_a7_r) = "\tMOVE.L\t$r,-(A7)\n\tDIVSL.L\t(A7),$r:$l\n\tMOVE.L\t$r,$l\n\tMOVE.L\t(A7)+,$r";
CCM1Q_ZERO_SPAN(4);
static char text_lsl_b_r_l[13] CCM1Q_DATA_AT(text_lsl_b_r_l) = "\tLSL.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_add_b_l_l[13] CCM1Q_DATA_AT(text_add_b_l_l) = "\tADD.B\t$l,$l";
CCM1Q_ZERO_SPAN(3);
static char text_lsl_b_r_l_2[14] CCM1Q_DATA_AT(text_lsl_b_r_l_2) = "\tLSL.B\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_lsl_w_r_l[13] CCM1Q_DATA_AT(text_lsl_w_r_l) = "\tLSL.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_add_w_l_l[13] CCM1Q_DATA_AT(text_add_w_l_l) = "\tADD.W\t$l,$l";
CCM1Q_ZERO_SPAN(3);
static char text_lsl_w_r_l_2[14] CCM1Q_DATA_AT(text_lsl_w_r_l_2) = "\tLSL.W\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_lsl_w_l[10] CCM1Q_DATA_AT(text_lsl_w_l) = "\tLSL.W\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_lsl_l_r_l[13] CCM1Q_DATA_AT(text_lsl_l_r_l) = "\tLSL.L\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_add_l_l_l[13] CCM1Q_DATA_AT(text_add_l_l_l) = "\tADD.L\t$l,$l";
CCM1Q_ZERO_SPAN(3);
static char text_lsl_l_r_l_2[14] CCM1Q_DATA_AT(text_lsl_l_r_l_2) = "\tLSL.L\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_asr_b_r_l[13] CCM1Q_DATA_AT(text_asr_b_r_l) = "\tASR.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_asr_b_r_l_2[14] CCM1Q_DATA_AT(text_asr_b_r_l_2) = "\tASR.B\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_lsr_b_r_l[13] CCM1Q_DATA_AT(text_lsr_b_r_l) = "\tLSR.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_lsr_b_r_l_2[14] CCM1Q_DATA_AT(text_lsr_b_r_l_2) = "\tLSR.B\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_asr_w_r_l[13] CCM1Q_DATA_AT(text_asr_w_r_l) = "\tASR.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_asr_w_r_l_2[14] CCM1Q_DATA_AT(text_asr_w_r_l_2) = "\tASR.W\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_asr_w_l[10] CCM1Q_DATA_AT(text_asr_w_l) = "\tASR.W\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_lsr_w_r_l[13] CCM1Q_DATA_AT(text_lsr_w_r_l) = "\tLSR.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_lsr_w_r_l_2[14] CCM1Q_DATA_AT(text_lsr_w_r_l_2) = "\tLSR.W\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_lsr_w_l[10] CCM1Q_DATA_AT(text_lsr_w_l) = "\tLSR.W\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_asr_l_r_l[13] CCM1Q_DATA_AT(text_asr_l_r_l) = "\tASR.L\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_asr_l_r_l_2[14] CCM1Q_DATA_AT(text_asr_l_r_l_2) = "\tASR.L\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_lsr_l_r_l[13] CCM1Q_DATA_AT(text_lsr_l_r_l) = "\tLSR.L\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_lsr_l_r_l_2[14] CCM1Q_DATA_AT(text_lsr_l_r_l_2) = "\tLSR.L\t#$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_bclr_r_l[13] CCM1Q_DATA_AT(text_bclr_r_l) = "\tBCLR\t#$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_bclr_r_8_l[15] CCM1Q_DATA_AT(text_bclr_r_8_l) = "\tBCLR\t#$r-8,$l";
CCM1Q_ZERO_SPAN(1);
static char text_bclr_r_l_x1[16] CCM1Q_DATA_AT(text_bclr_r_l_x1) = "\tBCLR\t#$r,$l:x1";
static char text_bclr_r_0x18_l[18] CCM1Q_DATA_AT(text_bclr_r_0x18_l) = "\tBCLR\t#$r-0x18,$l";
CCM1Q_ZERO_SPAN(6);
static char text_bclr_r_0x10_l_x1[21] CCM1Q_DATA_AT(text_bclr_r_0x10_l_x1) = "\tBCLR\t#$r-0x10,$l:x1";
CCM1Q_ZERO_SPAN(3);
static char text_bclr_r_8_l_x2[18] CCM1Q_DATA_AT(text_bclr_r_8_l_x2) = "\tBCLR\t#$r-8,$l:x2";
CCM1Q_ZERO_SPAN(6);
static char text_bclr_r_l_x3[16] CCM1Q_DATA_AT(text_bclr_r_l_x3) = "\tBCLR\t#$r,$l:x3";
static char text_and_b_r_l[13] CCM1Q_DATA_AT(text_and_b_r_l) = "\tAND.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_and_w_r_l[13] CCM1Q_DATA_AT(text_and_w_r_l) = "\tAND.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_and_l_r_l[13] CCM1Q_DATA_AT(text_and_l_r_l) = "\tAND.L\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_i_moveq_l_r_1_z_and_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_and_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tAND.L\t$1,$l";
CCM1Q_ZERO_SPAN(7);
static char text_bset_r_l[13] CCM1Q_DATA_AT(text_bset_r_l) = "\tBSET\t#$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_bset_r_8_l[15] CCM1Q_DATA_AT(text_bset_r_8_l) = "\tBSET\t#$r-8,$l";
CCM1Q_ZERO_SPAN(1);
static char text_bset_r_l_x1[16] CCM1Q_DATA_AT(text_bset_r_l_x1) = "\tBSET\t#$r,$l:x1";
static char text_bset_r_0x18_l[18] CCM1Q_DATA_AT(text_bset_r_0x18_l) = "\tBSET\t#$r-0x18,$l";
CCM1Q_ZERO_SPAN(6);
static char text_bset_r_0x10_l_x1[21] CCM1Q_DATA_AT(text_bset_r_0x10_l_x1) = "\tBSET\t#$r-0x10,$l:x1";
CCM1Q_ZERO_SPAN(3);
static char text_bset_r_8_l_x2[18] CCM1Q_DATA_AT(text_bset_r_8_l_x2) = "\tBSET\t#$r-8,$l:x2";
CCM1Q_ZERO_SPAN(6);
static char text_bset_r_l_x3[16] CCM1Q_DATA_AT(text_bset_r_l_x3) = "\tBSET\t#$r,$l:x3";
static char text_or_b_r_l[12] CCM1Q_DATA_AT(text_or_b_r_l) = "\tOR.B\t$r,$l";
CCM1Q_ZERO_SPAN(4);
static char text_or_w_r_l[12] CCM1Q_DATA_AT(text_or_w_r_l) = "\tOR.W\t$r,$l";
CCM1Q_ZERO_SPAN(4);
static char text_or_l_r_l[12] CCM1Q_DATA_AT(text_or_l_r_l) = "\tOR.L\t$r,$l";
CCM1Q_ZERO_SPAN(4);
static char text_i_moveq_l_r_1_z_or_l_1_l[32] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_or_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tOR.L\t$1,$l";
static char text_bchg_r_l[13] CCM1Q_DATA_AT(text_bchg_r_l) = "\tBCHG\t#$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_bchg_r_8_l[15] CCM1Q_DATA_AT(text_bchg_r_8_l) = "\tBCHG\t#$r-8,$l";
CCM1Q_ZERO_SPAN(1);
static char text_bchg_r_l_x1[16] CCM1Q_DATA_AT(text_bchg_r_l_x1) = "\tBCHG\t#$r,$l:x1";
static char text_bchg_r_0x18_l[18] CCM1Q_DATA_AT(text_bchg_r_0x18_l) = "\tBCHG\t#$r-0x18,$l";
CCM1Q_ZERO_SPAN(6);
static char text_bchg_r_0x10_l_x1[21] CCM1Q_DATA_AT(text_bchg_r_0x10_l_x1) = "\tBCHG\t#$r-0x10,$l:x1";
CCM1Q_ZERO_SPAN(3);
static char text_bchg_r_8_l_x2[18] CCM1Q_DATA_AT(text_bchg_r_8_l_x2) = "\tBCHG\t#$r-8,$l:x2";
CCM1Q_ZERO_SPAN(6);
static char text_bchg_r_l_x3[16] CCM1Q_DATA_AT(text_bchg_r_l_x3) = "\tBCHG\t#$r,$l:x3";
static char text_eor_b_r_l[13] CCM1Q_DATA_AT(text_eor_b_r_l) = "\tEOR.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_eor_w_r_l[13] CCM1Q_DATA_AT(text_eor_w_r_l) = "\tEOR.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_eor_l_r_l[13] CCM1Q_DATA_AT(text_eor_l_r_l) = "\tEOR.L\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_i_moveq_l_r_1_z_eor_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_eor_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tEOR.L\t$1,$l";
CCM1Q_ZERO_SPAN(7);
static char text_neg_bl[10] CCM1Q_DATA_AT(text_neg_bl) = "\tNEG.B\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_neg_wl[10] CCM1Q_DATA_AT(text_neg_wl) = "\tNEG.W\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_neg_ll[10] CCM1Q_DATA_AT(text_neg_ll) = "\tNEG.L\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_eori_l_0x80000000_l[23] CCM1Q_DATA_AT(text_eori_l_0x80000000_l) = "\tEORI.L\t#0x80000000,$l";
CCM1Q_ZERO_SPAN(1);
static char text_eori_w0x8000_l[19] CCM1Q_DATA_AT(text_eori_w0x8000_l) = "\tEORI.W\t#0x8000,$l";
CCM1Q_ZERO_SPAN(5);
static char text_fneg_x_l[11] CCM1Q_DATA_AT(text_fneg_x_l) = "\tFNEG.X\t$l";
CCM1Q_ZERO_SPAN(5);
static char text_not_bl[10] CCM1Q_DATA_AT(text_not_bl) = "\tNOT.B\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_not_wl[10] CCM1Q_DATA_AT(text_not_wl) = "\tNOT.W\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_not_ll[10] CCM1Q_DATA_AT(text_not_ll) = "\tNOT.L\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_ext_wl[10] CCM1Q_DATA_AT(text_ext_wl) = "\tEXT.W\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_ext_wlext_ll[20] CCM1Q_DATA_AT(text_ext_wlext_ll) = "\tEXT.W\t$l\n\tEXT.L\t$l";
CCM1Q_ZERO_SPAN(4);
static char text_extb_ll[11] CCM1Q_DATA_AT(text_extb_ll) = "\tEXTB.L\t$l";
CCM1Q_ZERO_SPAN(5);
static char text_and_w0xff_l[16] CCM1Q_DATA_AT(text_and_w0xff_l) = "\tAND.W\t#0xff,$l";
static char text_and_l0xff_l[16] CCM1Q_DATA_AT(text_and_l0xff_l) = "\tAND.L\t#0xff,$l";
static char text_ext_ll[10] CCM1Q_DATA_AT(text_ext_ll) = "\tEXT.L\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_and_l0xffff_l[18] CCM1Q_DATA_AT(text_and_l0xffff_l) = "\tAND.L\t#0xffff,$l";
CCM1Q_ZERO_SPAN(6);
static char text_btst_l_r_1_l_beq_s_g_or_b[87] CCM1Q_DATA_AT(text_btst_l_r_1_l_beq_s_g_or_b) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.B\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.B\t#(1<<$r)-1,$l\n$G";
CCM1Q_ZERO_SPAN(1);
static char text_btst_l_r_1_l_beq_s_g_or_w[87] CCM1Q_DATA_AT(text_btst_l_r_1_l_beq_s_g_or_w) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.W\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.W\t#(1<<$r)-1,$l\n$G";
CCM1Q_ZERO_SPAN(1);
static char text_btst_l_r_1_l_beq_s_g_or_l[87] CCM1Q_DATA_AT(text_btst_l_r_1_l_beq_s_g_or_l) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.L\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.L\t#(1<<$r)-1,$l\n$G";
CCM1Q_ZERO_SPAN(1);
static char text_and_b_1_r_1_l[21] CCM1Q_DATA_AT(text_and_b_1_r_1_l) = "\tAND.B\t#(1<<$r)-1,$l";
CCM1Q_ZERO_SPAN(3);
static char text_and_w_1_r_1_l[21] CCM1Q_DATA_AT(text_and_w_1_r_1_l) = "\tAND.W\t#(1<<$r)-1,$l";
CCM1Q_ZERO_SPAN(3);
static char text_and_l_1_r_1_l[21] CCM1Q_DATA_AT(text_and_l_1_r_1_l) = "\tAND.L\t#(1<<$r)-1,$l";
CCM1Q_ZERO_SPAN(3);
static char text_x_l_y[8] CCM1Q_DATA_AT(text_x_l_y) = "\t$x$l$y";
static char text_jsr_l[8] CCM1Q_DATA_AT(text_jsr_l) = "\tJSR\t$l";
static char text_move_bla7[17] CCM1Q_DATA_AT(text_move_bla7) = "\tMOVE.B\t$l,-(A7)";
CCM1Q_ZERO_SPAN(7);
static char text_move_wla7[17] CCM1Q_DATA_AT(text_move_wla7) = "\tMOVE.W\t$l,-(A7)";
CCM1Q_ZERO_SPAN(7);
static char text_move_lla7[17] CCM1Q_DATA_AT(text_move_lla7) = "\tMOVE.L\t$l,-(A7)";
CCM1Q_ZERO_SPAN(7);
static char text_move_lla7_0[18] CCM1Q_DATA_AT(text_move_lla7_0) = "\tMOVE.L\t#$l,-(A7)";
CCM1Q_ZERO_SPAN(6);
static char text_move_ll2_a7_move_l[40] CCM1Q_DATA_AT(text_move_ll2_a7_move_l) = "\tMOVE.L\t#$l:2,-(A7)\n\tMOVE.L\t#$l:1,-(A7)";
static char text_move_lla7_1[17] CCM1Q_DATA_AT(text_move_lla7_1) = "\tMOVE.L\t$l,-(A7)";
CCM1Q_ZERO_SPAN(7);
static char text_move_lla7_eori_b0[36] CCM1Q_DATA_AT(text_move_lla7_eori_b0) = "\tMOVE.L\t$l,-(A7)\n\tEORI.B\t#0x80,(A7)";
CCM1Q_ZERO_SPAN(4);
static char text_move_llx4_a7_move_0[44] CCM1Q_DATA_AT(text_move_llx4_a7_move_0) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)";
CCM1Q_ZERO_SPAN(4);
static char text_move_llx4_a7_move[63] CCM1Q_DATA_AT(text_move_llx4_a7_move) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)\n\tEORI.B\t#0x80,(A7)";
CCM1Q_ZERO_SPAN(1);
static char text_fmove_sla7[18] CCM1Q_DATA_AT(text_fmove_sla7) = "\tFMOVE.S\t$l,-(A7)";
CCM1Q_ZERO_SPAN(6);
static char text_fmove_dla7[18] CCM1Q_DATA_AT(text_fmove_dla7) = "\tFMOVE.D\t$l,-(A7)";
CCM1Q_ZERO_SPAN(6);
static char text_clr_la7[13] CCM1Q_DATA_AT(text_clr_la7) = "\tCLR.L\t-(A7)";
CCM1Q_ZERO_SPAN(3);
static char text_pea_l[8] CCM1Q_DATA_AT(text_pea_l) = "\tPEA\t$l";
static char text_sub_lma7_move_blx[38] CCM1Q_DATA_AT(text_sub_lma7_move_blx) = "\tSUB.L\t#$m,A7\n\tMOVE.B\t$l:x0%-$m%,(A7)";
CCM1Q_ZERO_SPAN(2);
static char text_sub_lma7_move_wlx[38] CCM1Q_DATA_AT(text_sub_lma7_move_wlx) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x0%-$m%,(A7)";
CCM1Q_ZERO_SPAN(2);
static char text_sub_lma7_move_blx_0[63] CCM1Q_DATA_AT(text_sub_lma7_move_blx_0) = "\tSUB.L\t#$m,A7\n\tMOVE.B\t$l:x0%-$m%,(A7)\n\tMOVE.B\t$l:x1%-$m%,1(A7)";
CCM1Q_ZERO_SPAN(1);
static char text_sub_l4_a7_move_blx[84] CCM1Q_DATA_AT(text_sub_l4_a7_move_blx) = "\tSUB.L\t#4,A7\n\tMOVE.B\t$l:x0%-4%,(A7)\n\tMOVE.B\t$l:x1%-4%,1(A7)\n\tMOVE.B\t$l:x2%-4%,2(A7)";
CCM1Q_ZERO_SPAN(4);
static char text_sub_l4_a7_move_blx_0[108] CCM1Q_DATA_AT(text_sub_l4_a7_move_blx_0) = "\tSUB.L\t#4,A7\n\tMOVE.B\t$l:x0%-4%,(A7)\n\tMOVE.B\t$l:x1%-4%,1(A7)\n\tMOVE.B\t$l:x2%-4%,2(A7)\n\tMOVE.B\t$l:x3%-4%,3(A7)";
CCM1Q_ZERO_SPAN(4);
static char text_sub_llm1_m1_a7_mov[98] CCM1Q_DATA_AT(text_sub_llm1_m1_a7_mov) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L-1,$1\n$g\n\tMOVE.B\t($l:z:1)+,($2)+\n\tDBF\t$1,$g";
CCM1Q_ZERO_SPAN(6);
static char text_sub_llm1_m1_a7_mov_0[106] CCM1Q_DATA_AT(text_sub_llm1_m1_a7_mov_0) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L,$1\n$g\n\tMOVE.B\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g";
CCM1Q_ZERO_SPAN(6);
static char text_sub_lma7_move_wlx_0[64] CCM1Q_DATA_AT(text_sub_lma7_move_wlx_0) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x4%-$m%,0(A7)\n\tMOVE.L\t$l:x0%-$m%,-(A7)";
static char text_sub_lma7_move_wlx_1[92] CCM1Q_DATA_AT(text_sub_lma7_move_wlx_1) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x8%-$m%,0(A7)\n\tMOVE.L\t$l:x4%-$m%,-(A7)\n \tMOVE.L\t$l:x0%-$m-4%,-(A7)";
CCM1Q_ZERO_SPAN(4);
static char text_move_llx4_a7_move_1[44] CCM1Q_DATA_AT(text_move_llx4_a7_move_1) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)";
CCM1Q_ZERO_SPAN(4);
static char text_move_llx8_a7_move[68] CCM1Q_DATA_AT(text_move_llx8_a7_move) = "\tMOVE.L\t$l:x8,-(A7)\n\tMOVE.L\t$l:x4%-4%,-(A7)\n\tMOVE.L\t$l:x0%-8%,-(A7)";
CCM1Q_ZERO_SPAN(4);
static char text_sub_llm1_m1_a7_mov_1[128] CCM1Q_DATA_AT(text_sub_llm1_m1_a7_mov_1) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#(($L-2)/4)-1,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tDBF\t$1,$g\n\tMOVE.W\t($l:1)+,($2)+";
static char text_sub_llm1_m1_a7_mov_2[134] CCM1Q_DATA_AT(text_sub_llm1_m1_a7_mov_2) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#($L-2)/4,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g\n\tMOVE.W\t($l:1)+,($2)+";
CCM1Q_ZERO_SPAN(2);
static char text_sub_lla7_move_la7[87] CCM1Q_DATA_AT(text_sub_lla7_move_la7) = "\tSUB.L\t#$L,A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#($L/4)-1,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tDBF\t$1,$g";
CCM1Q_ZERO_SPAN(1);
static char text_sub_lla7_move_la7_0[93] CCM1Q_DATA_AT(text_sub_lla7_move_la7_0) = "\tSUB.L\t#$L,A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L/4,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g";
static uint8_t test_value_supplementary_forms_padding[3] CCM1Q_DATA_AT(test_value_supplementary_forms_padding) = {0};
static SdsInstructionRule test_value_supplementary_forms[] CCM1Q_DATA_AT(test_value_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, 0, tst_bl_template),
};
static SdsInstructionRule test_forms[] CCM1Q_DATA_AT(test_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 0,
         word_alterable_data_operand_rules, 0, tst_wl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, 0, tst_ll_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, TEMPORARY_INTEGER,
         delegate_words_and_pointers_operand_rules, 0, move_wl1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, TEMPORARY_INTEGER,
         long_via_address_register_operand_rules, 0, move_ll1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_single_float_operand_rules, 0, xntsts_yj1_tst_bd_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_wide_float_operand_rules, 0, xntstd_yj1_tst_bd_template),
};
static SdsInstructionRule *test_rules_table[] CCM1Q_DATA_AT(test_rules_table) = {
    &rule_operand_test_value_form,
    &test_word_memory_or_data_register_rule,
    &test_long_memory_or_data_register_rule,
    &test_word_address_register_via_data_register_rule,
    &test_long_address_register_via_data_register_rule,
    &test_long_memory_or_data_register_rule,
    &test_single_float_in_software_rule,
    &test_wide_float_in_software_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule bit_field_test_rule_supplementary_forms[] CCM1Q_DATA_AT(bit_field_test_rule_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 0,
         bit_field_via_memory_or_pc_relative_operand_rules, 0, test_memory_bit_field_template),
};
static SdsInstructionRule ftst_x_test_rule CCM1Q_DATA_AT(ftst_x_test_rule) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 14, 0,
         floating_register_operand_rules, 0, ftst_x_l_template);
static SdsInstructionRule fpu_test_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_test_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 14, 0,
         single_float_source_operand_rules, 0, ftst_s_l_template),
};
static SdsInstructionRule ftst_d_test_form[] CCM1Q_DATA_AT(ftst_d_test_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 14, 0,
         wide_float_source_operand_rules, 0, ftst_d_l_template),
};
static SdsInstructionRule test_bit_forms[] CCM1Q_DATA_AT(test_bit_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, byte_set_bit_constant_operand_rules, btst_rl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         byte_set_bit_constant_operand_rules, compiler_indirection_or_delegate_byte_integers_operand_rules, btst_lr_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         word_via_data_register_operand_rules, word_set_bit_constant_operand_rules, btst_rl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         word_set_bit_constant_operand_rules, word_via_data_register_operand_rules, btst_lr_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         word_via_adjacent_long_memory_operand_rules, word_low_byte_set_bit_constant_operand_rules, btst_rlx1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         word_via_adjacent_long_memory_operand_rules, word_high_byte_set_bit_constant_operand_rules, btst_r8_l_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         word_low_byte_set_bit_constant_operand_rules, word_via_adjacent_long_memory_operand_rules, btst_lrx1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         word_high_byte_set_bit_constant_operand_rules, word_via_adjacent_long_memory_operand_rules, btst_l8_r_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_via_data_register_operand_rules, long_set_bit_constant_operand_rules, btst_rl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_set_bit_constant_operand_rules, long_via_data_register_operand_rules, btst_lr_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_via_adjacent_long_memory_operand_rules, long_low_byte_set_bit_constant_operand_rules, btst_rlx3_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_via_adjacent_long_memory_operand_rules, long_second_byte_set_bit_constant_operand_rules, btst_r8_lx2_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_via_adjacent_long_memory_operand_rules, long_third_byte_set_bit_constant_operand_rules, btst_r0x10_lx1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_via_adjacent_long_memory_operand_rules, long_high_byte_set_bit_constant_operand_rules, btst_r0x18_l_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_low_byte_set_bit_constant_operand_rules, long_via_adjacent_long_memory_operand_rules, btst_lrx3_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_second_byte_set_bit_constant_operand_rules, long_via_adjacent_long_memory_operand_rules, btst_l8_rx2_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_third_byte_set_bit_constant_operand_rules, long_via_adjacent_long_memory_operand_rules, btst_l0x10_rx1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         long_high_byte_set_bit_constant_operand_rules, long_via_adjacent_long_memory_operand_rules, btst_l0x18_r_template),
};
static SdsInstructionRule *test_bit_rules_table[] CCM1Q_DATA_AT(test_bit_rules_table) = {
    &test_byte_bit_in_memory_or_data_register_rule,
    &test_byte_bit_with_swapped_operands_rule,
    &test_word_bit_in_data_register_rule,
    &test_word_bit_with_swapped_operands_rule,
    &test_long_bit_in_data_register_rule,
    &test_long_bit_with_swapped_operands_rule,
    &test_word_low_byte_bit_in_memory_rule,
    &test_word_high_byte_bit_in_memory_rule,
    &test_word_low_byte_bit_with_swapped_operands_rule,
    &test_word_high_byte_bit_with_swapped_operands_rule,
    &test_long_low_byte_bit_in_memory_rule,
    &test_long_second_byte_bit_in_memory_rule,
    &test_long_third_byte_bit_in_memory_rule,
    &test_long_high_byte_bit_in_memory_rule,
    &test_long_low_byte_bit_with_swapped_operands_rule,
    &test_long_second_byte_bit_with_swapped_operands_rule,
    &test_long_third_byte_bit_with_swapped_operands_rule,
    &test_long_high_byte_bit_with_swapped_operands_rule,
    0
};
static uint8_t test_bit_rules_table_alignment[4] CCM1Q_DATA_AT(test_bit_rules_table_alignment) = {0};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(integer_condition_as_byte_template, text_sclneg_bl, 0)
CCM1Q_DATA_ALIAS(integer_condition_as_word_template, text_sclneg_blext_wl, 0)
CCM1Q_DATA_ALIAS(integer_condition_as_long_template, text_sclneg_blext_wle, 0)
CCM1Q_DATA_ALIAS(integer_condition_as_long_extb_template, text_sclneg_blextb_ll, 0)
CCM1Q_DATA_ALIAS(fpu_condition_as_byte_template, text_fs_clneg_bl, 0)
CCM1Q_DATA_ALIAS(fpu_condition_as_word_template, text_fs_clneg_blext_wl, 0)
CCM1Q_DATA_ALIAS(fpu_condition_as_long_template, text_fs_clneg_blext_wl_0, 0)
CCM1Q_DATA_ALIAS(fpu_condition_as_long_extb_template, text_fs_clneg_blextb_l, 0)
CCM1Q_DATA_ALIAS(fpu_condition_value_by_branch_template, text_fb_cgmoveq_l0_lbr, 0)
CCM1Q_DATA_ALIAS(tst_bl_template, text_tst_b_l, 0)
CCM1Q_DATA_ALIAS(tst_wl_template, text_tst_w_l, 0)
CCM1Q_DATA_ALIAS(tst_ll_template, text_tst_l_l, 0)
CCM1Q_DATA_ALIAS(move_wl1_template, text_move_wl1, 0)
CCM1Q_DATA_ALIAS(move_ll1_template, text_move_ll1, 0)
CCM1Q_DATA_ALIAS(xntsts_yj1_tst_bd_template, text_xntsts_yj1_tst_bd, 0)
CCM1Q_DATA_ALIAS(xntstd_yj1_tst_bd_template, text_xntstd_yj1_tst_bd, 0)
CCM1Q_DATA_ALIAS(test_memory_bit_field_template, text_bftst_lol, 0)
CCM1Q_DATA_ALIAS(ftst_x_l_template, text_ftst_x_l, 0)
CCM1Q_DATA_ALIAS(ftst_s_l_template, text_ftst_s_l, 0)
CCM1Q_DATA_ALIAS(ftst_d_l_template, text_ftst_d_l, 0)
CCM1Q_DATA_ALIAS(btst_rl_template, text_btst_r_l, 0)
CCM1Q_DATA_ALIAS(btst_r8_l_template, text_btst_r_8_l, 0)
CCM1Q_DATA_ALIAS(btst_rlx1_template, text_btst_r_l_x1, 0)
CCM1Q_DATA_ALIAS(btst_r0x18_l_template, text_btst_r_0x18_l, 0)
CCM1Q_DATA_ALIAS(btst_r0x10_lx1_template, text_btst_r_0x10_l_x1, 0)
CCM1Q_DATA_ALIAS(btst_r8_lx2_template, text_btst_r_8_l_x2, 0)
CCM1Q_DATA_ALIAS(btst_rlx3_template, text_btst_r_l_x3, 0)
CCM1Q_DATA_ALIAS(btst_lr_template, text_btst_l_r, 0)
CCM1Q_DATA_ALIAS(btst_l8_r_template, text_btst_l_8_r, 0)
CCM1Q_DATA_ALIAS(btst_lrx1_template, text_btst_l_r_x1, 0)
CCM1Q_DATA_ALIAS(btst_l0x18_r_template, text_btst_l_0x18_r, 0)
CCM1Q_DATA_ALIAS(btst_l0x10_rx1_template, text_btst_l_0x10_r_x1, 0)
CCM1Q_DATA_ALIAS(btst_l8_rx2_template, text_btst_l_8_r_x2, 0)
CCM1Q_DATA_ALIAS(btst_lrx3_template, text_btst_l_r_x3, 0)
CCM1Q_DATA_ALIAS(subq_brl_template, text_subq_b_r_l, 0)
CCM1Q_DATA_ALIAS(addq_brl_template, text_addq_b_r_l, 0)
CCM1Q_DATA_ALIAS(add_brl_template, text_add_b_r_l, 0)
CCM1Q_DATA_ALIAS(subq_wrl_template, text_subq_w_r_l, 0)
CCM1Q_DATA_ALIAS(add_wrl_template, text_add_w_r_l, 0)
CCM1Q_DATA_ALIAS(addq_wrl_template, text_addq_w_r_l, 0)
CCM1Q_DATA_ALIAS(lea_rll_template, text_lea_r_l_l, 0)
CCM1Q_DATA_ALIAS(subq_lrl_template, text_subq_l_r_l, 0)
CCM1Q_DATA_ALIAS(add_lrl_template, text_add_l_r_l, 0)
CCM1Q_DATA_ALIAS(addq_lrl_template, text_addq_l_r_l, 0)
CCM1Q_DATA_ALIAS(imoveq_lr1_zadd_l_template, text_i_moveq_l_r_1_z_add_l_1_l, 0)
CCM1Q_DATA_ALIAS(xnaddes_yj2_template, text_x_n_addes_y_j2, 0)
CCM1Q_DATA_ALIAS(xnadded_yj2_template, text_x_n_added_y_j2, 0)
CCM1Q_DATA_ALIAS(fadd_x_r_l_template, text_fadd_x_r_l, 0)
CCM1Q_DATA_ALIAS(fadd_s_r_l_template, text_fadd_s_r_l, 0)
CCM1Q_DATA_ALIAS(fadd_s_r_l_2, text_fadd_s_r_l_2, 0)
CCM1Q_DATA_ALIAS(fadd_d_r_l, text_fadd_d_r_l, 0)
CCM1Q_DATA_ALIAS(addq_brl_0_template, text_addq_b_r_l_2, 0)
CCM1Q_DATA_ALIAS(subq_brl_0_template, text_subq_b_r_l_2, 0)
CCM1Q_DATA_ALIAS(sub_brl_template, text_sub_b_r_l, 0)
CCM1Q_DATA_ALIAS(addq_wrl_0_template, text_addq_w_r_l_2, 0)
CCM1Q_DATA_ALIAS(sub_wrl_template, text_sub_w_r_l, 0)
CCM1Q_DATA_ALIAS(subq_wrl_0_template, text_subq_w_r_l_2, 0)
CCM1Q_DATA_ALIAS(sub_wrl_0_template, text_sub_w_r_l_2, 0)
CCM1Q_DATA_ALIAS(addq_lrl_0_template, text_addq_l_r_l_2, 0)
CCM1Q_DATA_ALIAS(sub_lrl_template, text_sub_l_r_l, 0)
CCM1Q_DATA_ALIAS(subq_lrl_0_template, text_subq_l_r_l_2, 0)
CCM1Q_DATA_ALIAS(imoveq_lr1_zsub_l_template, text_i_moveq_l_r_1_z_sub_l_1_l, 0)
CCM1Q_DATA_ALIAS(xnsubes_yj2_template, text_x_n_subes_y_j2, 0)
CCM1Q_DATA_ALIAS(xnsubed_yj2_template, text_x_n_subed_y_j2, 0)
CCM1Q_DATA_ALIAS(fsub_x_r_l_template, text_fsub_x_r_l, 0)
CCM1Q_DATA_ALIAS(fsub_s_r_l_template, text_fsub_s_r_l, 0)
CCM1Q_DATA_ALIAS(fsub_s_r_l_2, text_fsub_s_r_l_2, 0)
CCM1Q_DATA_ALIAS(fsub_d_r_l, text_fsub_d_r_l, 0)
CCM1Q_DATA_ALIAS(cmp_brl_template, text_cmp_b_r_l, 0)
CCM1Q_DATA_ALIAS(cmp_wrl_template, text_cmp_w_r_l, 0)
CCM1Q_DATA_ALIAS(cmp_wrl_0_template, text_cmp_w_r_l_2, 0)
CCM1Q_DATA_ALIAS(cmp_lrl_template, text_cmp_l_r_l, 0)
CCM1Q_DATA_ALIAS(imoveq_lr1_zcmp_l_template, text_i_moveq_l_r_1_z_cmp_l_1_l, 0)
CCM1Q_DATA_ALIAS(xncmps_yj2_tst_wd_template, text_x_n_cmps_y_j2_tst_w_d0, 0)
CCM1Q_DATA_ALIAS(xncmpd_yj2_tst_wd_template, text_x_n_cmpd_y_j2_tst_w_d0, 0)
CCM1Q_DATA_ALIAS(fcmp_x_r_l, text_fcmp_x_r_l, 0)
CCM1Q_DATA_ALIAS(fcmp_s_r_l, text_fcmp_s_r_l, 0)
CCM1Q_DATA_ALIAS(fcmp_s_r_l_2, text_fcmp_s_r_l_2, 0)
CCM1Q_DATA_ALIAS(fcmp_d_r_l, text_fcmp_d_r_l, 0)
CCM1Q_DATA_ALIAS(mulu_wrl_template, text_mulu_w_r_l, 0)
CCM1Q_DATA_ALIAS(mulu_l_r_l_template, text_mulu_l_r_l, 0)
CCM1Q_DATA_ALIAS(xlmul_y_template, text_x_lmul_y, 0)
CCM1Q_DATA_ALIAS(exg_d0_d1_xlmul_ye_template, text_exg_d0_d1_x_lmul_y_exg_d0_d1, 0)
CCM1Q_DATA_ALIAS(xnmules_yj2_template, text_x_n_mules_y_j2, 0)
CCM1Q_DATA_ALIAS(xnmuled_yj2_template, text_x_n_muled_y_j2, 0)
CCM1Q_DATA_ALIAS(fmul_x_r_l_template, text_fmul_x_r_l, 0)
CCM1Q_DATA_ALIAS(fmul_s_r_l_template, text_fmul_s_r_l, 0)
CCM1Q_DATA_ALIAS(fmul_s_r_l_2, text_fmul_s_r_l_2, 0)
CCM1Q_DATA_ALIAS(fmul_d_r_l, text_fmul_d_r_l, 0)
CCM1Q_DATA_ALIAS(and_l0xff_land_w0_template, text_and_l_0xff_l_and_w_0xff_r_di, 0)
CCM1Q_DATA_ALIAS(and_l0xffff_ldiv_template, text_and_l_0xffff_l_divu_w_r_l, 0)
CCM1Q_DATA_ALIAS(xldivu_y_template, text_x_ldivu_y, 0)
CCM1Q_DATA_ALIAS(divu_l_r_l_template, text_divu_l_r_l, 0)
CCM1Q_DATA_ALIAS(ext_wlext_llext_w_template, text_ext_w_l_ext_l_l_ext_w_r_divs, 0)
CCM1Q_DATA_ALIAS(extb_l_l_ext_w_r_divs_w_r_l_template, text_extb_l_l_ext_w_r_divs_w_r_l, 0)
CCM1Q_DATA_ALIAS(ext_lldivs_wrl_template, text_ext_l_l_divs_w_r_l, 0)
CCM1Q_DATA_ALIAS(xldivs_y_template, text_x_ldivs_y, 0)
CCM1Q_DATA_ALIAS(divs_l_r_l_template, text_divs_l_r_l, 0)
CCM1Q_DATA_ALIAS(xndives_yj2_template, text_x_n_dives_y_j2, 0)
CCM1Q_DATA_ALIAS(xndived_yj2_template, text_x_n_dived_y_j2, 0)
CCM1Q_DATA_ALIAS(fdiv_x_r_l_template, text_fdiv_x_r_l, 0)
CCM1Q_DATA_ALIAS(fdiv_s_r_l_template, text_fdiv_s_r_l, 0)
CCM1Q_DATA_ALIAS(fdiv_s_r_l_2, text_fdiv_s_r_l_2, 0)
CCM1Q_DATA_ALIAS(fdiv_d_r_l, text_fdiv_d_r_l, 0)
CCM1Q_DATA_ALIAS(and_l0xff_land_w0_0_template, text_and_l_0xff_l_and_w_0xff_r_di_2, 0)
CCM1Q_DATA_ALIAS(and_l0xffff_ldiv_0_template, text_and_l_0xffff_l_divu_w_r_l_sw, 0)
CCM1Q_DATA_ALIAS(xlmodu_y_template, text_x_lmodu_y, 0)
CCM1Q_DATA_ALIAS(divul_l_r_1_l_move_l_1_l_template, text_divul_l_r_1_l_move_l_1_l, 0)
CCM1Q_DATA_ALIAS(move_l_r_a7_divul_l_a7_r, text_move_l_r_a7_divul_l_a7_r, 0)
CCM1Q_DATA_ALIAS(ext_wlext_llext_w_0_template, text_ext_w_l_ext_l_l_ext_w_r_divs_2, 0)
CCM1Q_DATA_ALIAS(extb_l_l_ext_w_r_divs_w_r_l_s_template, text_extb_l_l_ext_w_r_divs_w_r_l_s, 0)
CCM1Q_DATA_ALIAS(ext_lldivs_wrlsw_template, text_ext_l_l_divs_w_r_l_swap_l, 0)
CCM1Q_DATA_ALIAS(xlmods_y_template, text_x_lmods_y, 0)
CCM1Q_DATA_ALIAS(divsl_l_r_1_l_move_l_1_l_template, text_divsl_l_r_1_l_move_l_1_l, 0)
CCM1Q_DATA_ALIAS(move_l_r_a7_divsl_l_a7_r, text_move_l_r_a7_divsl_l_a7_r, 0)
CCM1Q_DATA_ALIAS(lsl_brl_template, text_lsl_b_r_l, 0)
CCM1Q_DATA_ALIAS(add_bll_template, text_add_b_l_l, 0)
CCM1Q_DATA_ALIAS(lsl_brl_0_template, text_lsl_b_r_l_2, 0)
CCM1Q_DATA_ALIAS(lsl_wrl_template, text_lsl_w_r_l, 0)
CCM1Q_DATA_ALIAS(add_wll_template, text_add_w_l_l, 0)
CCM1Q_DATA_ALIAS(lsl_wrl_0_template, text_lsl_w_r_l_2, 0)
CCM1Q_DATA_ALIAS(lsl_wl_template, text_lsl_w_l, 0)
CCM1Q_DATA_ALIAS(lsl_lrl_template, text_lsl_l_r_l, 0)
CCM1Q_DATA_ALIAS(add_lll_template, text_add_l_l_l, 0)
CCM1Q_DATA_ALIAS(lsl_lrl_0_template, text_lsl_l_r_l_2, 0)
CCM1Q_DATA_ALIAS(asr_b_r_l_template, text_asr_b_r_l, 0)
CCM1Q_DATA_ALIAS(asr_brl_0_template, text_asr_b_r_l_2, 0)
CCM1Q_DATA_ALIAS(lsr_brl_template, text_lsr_b_r_l, 0)
CCM1Q_DATA_ALIAS(lsr_brl_0_template, text_lsr_b_r_l_2, 0)
CCM1Q_DATA_ALIAS(asr_wrl_template, text_asr_w_r_l, 0)
CCM1Q_DATA_ALIAS(asr_wrl_0_template, text_asr_w_r_l_2, 0)
CCM1Q_DATA_ALIAS(asr_wl_template, text_asr_w_l, 0)
CCM1Q_DATA_ALIAS(lsr_wrl_template, text_lsr_w_r_l, 0)
CCM1Q_DATA_ALIAS(lsr_wrl_0_template, text_lsr_w_r_l_2, 0)
CCM1Q_DATA_ALIAS(lsr_wl_template, text_lsr_w_l, 0)
CCM1Q_DATA_ALIAS(asr_lrl_template, text_asr_l_r_l, 0)
CCM1Q_DATA_ALIAS(asr_lrl_0_template, text_asr_l_r_l_2, 0)
CCM1Q_DATA_ALIAS(lsr_lrl_template, text_lsr_l_r_l, 0)
CCM1Q_DATA_ALIAS(lsr_lrl_0_template, text_lsr_l_r_l_2, 0)
CCM1Q_DATA_ALIAS(bclr_rl_template, text_bclr_r_l, 0)
CCM1Q_DATA_ALIAS(bclr_r8_l_template, text_bclr_r_8_l, 0)
CCM1Q_DATA_ALIAS(bclr_rlx1_template, text_bclr_r_l_x1, 0)
CCM1Q_DATA_ALIAS(bclr_r0x18_l_template, text_bclr_r_0x18_l, 0)
CCM1Q_DATA_ALIAS(bclr_r0x10_lx1_template, text_bclr_r_0x10_l_x1, 0)
CCM1Q_DATA_ALIAS(bclr_r8_lx2_template, text_bclr_r_8_l_x2, 0)
CCM1Q_DATA_ALIAS(bclr_rlx3_template, text_bclr_r_l_x3, 0)
CCM1Q_DATA_ALIAS(and_brl_template, text_and_b_r_l, 0)
CCM1Q_DATA_ALIAS(and_wrl_template, text_and_w_r_l, 0)
CCM1Q_DATA_ALIAS(and_lrl_template, text_and_l_r_l, 0)
CCM1Q_DATA_ALIAS(imoveq_lr1_zand_l_template, text_i_moveq_l_r_1_z_and_l_1_l, 0)
CCM1Q_DATA_ALIAS(bset_rl_template, text_bset_r_l, 0)
CCM1Q_DATA_ALIAS(bset_r8_l_template, text_bset_r_8_l, 0)
CCM1Q_DATA_ALIAS(bset_rlx1_template, text_bset_r_l_x1, 0)
CCM1Q_DATA_ALIAS(bset_r0x18_l_template, text_bset_r_0x18_l, 0)
CCM1Q_DATA_ALIAS(bset_r0x10_lx1_template, text_bset_r_0x10_l_x1, 0)
CCM1Q_DATA_ALIAS(bset_r8_lx2_template, text_bset_r_8_l_x2, 0)
CCM1Q_DATA_ALIAS(bset_rlx3_template, text_bset_r_l_x3, 0)
CCM1Q_DATA_ALIAS(or_brl_template, text_or_b_r_l, 0)
CCM1Q_DATA_ALIAS(or_wrl_template, text_or_w_r_l, 0)
CCM1Q_DATA_ALIAS(or_lrl_template, text_or_l_r_l, 0)
CCM1Q_DATA_ALIAS(imoveq_lr1_zor_l1_template, text_i_moveq_l_r_1_z_or_l_1_l, 0)
CCM1Q_DATA_ALIAS(bchg_rl_template, text_bchg_r_l, 0)
CCM1Q_DATA_ALIAS(bchg_r8_l_template, text_bchg_r_8_l, 0)
CCM1Q_DATA_ALIAS(bchg_rlx1_template, text_bchg_r_l_x1, 0)
CCM1Q_DATA_ALIAS(bchg_r0x18_l_template, text_bchg_r_0x18_l, 0)
CCM1Q_DATA_ALIAS(bchg_r0x10_lx1_template, text_bchg_r_0x10_l_x1, 0)
CCM1Q_DATA_ALIAS(bchg_r8_lx2_template, text_bchg_r_8_l_x2, 0)
CCM1Q_DATA_ALIAS(bchg_rlx3_template, text_bchg_r_l_x3, 0)
CCM1Q_DATA_ALIAS(eor_brl_template, text_eor_b_r_l, 0)
CCM1Q_DATA_ALIAS(eor_wrl_template, text_eor_w_r_l, 0)
CCM1Q_DATA_ALIAS(eor_lrl_template, text_eor_l_r_l, 0)
CCM1Q_DATA_ALIAS(imoveq_lr1_zeor_l_template, text_i_moveq_l_r_1_z_eor_l_1_l, 0)
CCM1Q_DATA_ALIAS(neg_bl_template, text_neg_bl, 0)
CCM1Q_DATA_ALIAS(neg_wl_template, text_neg_wl, 0)
CCM1Q_DATA_ALIAS(neg_ll_template, text_neg_ll, 0)
CCM1Q_DATA_ALIAS(eori_l_0x80000000_l_template, text_eori_l_0x80000000_l, 0)
CCM1Q_DATA_ALIAS(eori_w0x8000_l_template, text_eori_w0x8000_l, 0)
CCM1Q_DATA_ALIAS(fneg_x_l_template, text_fneg_x_l, 0)
CCM1Q_DATA_ALIAS(not_bl_template, text_not_bl, 0)
CCM1Q_DATA_ALIAS(not_wl_template, text_not_wl, 0)
CCM1Q_DATA_ALIAS(not_ll_template, text_not_ll, 0)
CCM1Q_DATA_ALIAS(ext_wl_template, text_ext_wl, 0)
CCM1Q_DATA_ALIAS(ext_wlext_ll_template, text_ext_wlext_ll, 0)
CCM1Q_DATA_ALIAS(sign_extend_byte_to_long_extb_template, text_extb_ll, 0)
CCM1Q_DATA_ALIAS(and_w0xff_l_template, text_and_w0xff_l, 0)
CCM1Q_DATA_ALIAS(and_l0xff_l_template, text_and_l0xff_l, 0)
CCM1Q_DATA_ALIAS(ext_ll_template, text_ext_ll, 0)
CCM1Q_DATA_ALIAS(and_l0xffff_l_template, text_and_l0xffff_l, 0)
CCM1Q_DATA_ALIAS(btst_lr1_lbeq_sgo_template, text_btst_l_r_1_l_beq_s_g_or_b, 0)
CCM1Q_DATA_ALIAS(btst_lr1_lbeq_sgo_0_template, text_btst_l_r_1_l_beq_s_g_or_w, 0)
CCM1Q_DATA_ALIAS(btst_lr1_lbeq_sgo_1_template, text_btst_l_r_1_l_beq_s_g_or_l, 0)
CCM1Q_DATA_ALIAS(and_b1_r1_l_template, text_and_b_1_r_1_l, 0)
CCM1Q_DATA_ALIAS(and_w1_r1_l_template, text_and_w_1_r_1_l, 0)
CCM1Q_DATA_ALIAS(and_l1_r1_l_template, text_and_l_1_r_1_l, 0)
CCM1Q_DATA_ALIAS(x_l_y_template, text_x_l_y, 0)
CCM1Q_DATA_ALIAS(jsr_l_template, text_jsr_l, 0)
CCM1Q_DATA_ALIAS(push_byte_template, text_move_bla7, 0)
CCM1Q_DATA_ALIAS(move_wla7_template, text_move_wla7, 0)
CCM1Q_DATA_ALIAS(move_lla7_template, text_move_lla7, 0)
CCM1Q_DATA_ALIAS(push_single_float_immediate_template, text_move_lla7_0, 0)
CCM1Q_DATA_ALIAS(push_wide_float_immediate_template, text_move_ll2_a7_move_l, 0)
CCM1Q_DATA_ALIAS(move_lla7_1_template, text_move_lla7_1, 0)
CCM1Q_DATA_ALIAS(move_lla7_eori_b0_template, text_move_lla7_eori_b0, 0)
CCM1Q_DATA_ALIAS(push_wide_float_from_memory_template, text_move_llx4_a7_move_0, 0)
CCM1Q_DATA_ALIAS(move_llx4_a7_move_template, text_move_llx4_a7_move, 0)
CCM1Q_DATA_ALIAS(push_single_float_register_template, text_fmove_sla7, 0)
CCM1Q_DATA_ALIAS(push_wide_float_register_template, text_fmove_dla7, 0)
CCM1Q_DATA_ALIAS(clr_la7_template, text_clr_la7, 0)
CCM1Q_DATA_ALIAS(pea_l_template, text_pea_l, 0)
CCM1Q_DATA_ALIAS(push_one_byte_template, text_sub_lma7_move_blx, 0)
CCM1Q_DATA_ALIAS(push_one_word_template, text_sub_lma7_move_wlx, 0)
CCM1Q_DATA_ALIAS(push_byte_aligned_word_template, text_sub_lma7_move_blx_0, 0)
CCM1Q_DATA_ALIAS(push_three_bytes_template, text_sub_l4_a7_move_blx, 0)
CCM1Q_DATA_ALIAS(push_byte_aligned_long_template, text_sub_l4_a7_move_blx_0, 0)
CCM1Q_DATA_ALIAS(push_byte_aligned_block_template, text_sub_llm1_m1_a7_mov, 0)
CCM1Q_DATA_ALIAS(push_large_byte_aligned_block_template, text_sub_llm1_m1_a7_mov_0, 0)
CCM1Q_DATA_ALIAS(push_three_words_template, text_sub_lma7_move_wlx_0, 0)
CCM1Q_DATA_ALIAS(push_five_words_template, text_sub_lma7_move_wlx_1, 0)
CCM1Q_DATA_ALIAS(push_two_longs_template, text_move_llx4_a7_move_1, 0)
CCM1Q_DATA_ALIAS(push_three_longs_template, text_move_llx8_a7_move, 0)
CCM1Q_DATA_ALIAS(push_word_aligned_block_template, text_sub_llm1_m1_a7_mov_1, 0)
CCM1Q_DATA_ALIAS(push_large_word_aligned_block_template, text_sub_llm1_m1_a7_mov_2, 0)
CCM1Q_DATA_ALIAS(push_long_aligned_block_template, text_sub_lla7_move_la7, 0)
CCM1Q_DATA_ALIAS(push_large_long_aligned_block_template, text_sub_lla7_move_la7_0, 0)
CCM1Q_DATA_ALIAS(rule_operand_test_value_form, test_value_supplementary_forms_padding, 3)
CCM1Q_DATA_ALIAS(test_word_memory_or_data_register_rule, test_forms, 0)
CCM1Q_DATA_ALIAS(test_long_memory_or_data_register_rule, test_forms, 24)
CCM1Q_DATA_ALIAS(test_word_address_register_via_data_register_rule, test_forms, 48)
CCM1Q_DATA_ALIAS(test_long_address_register_via_data_register_rule, test_forms, 72)
CCM1Q_DATA_ALIAS(test_single_float_in_software_rule, test_forms, 96)
CCM1Q_DATA_ALIAS(test_wide_float_in_software_rule, test_forms, 120)
CCM1Q_DATA_ALIAS(test_rules, test_rules_table, 0)
CCM1Q_DATA_ALIAS(bit_field_test_value_rule_slot, test_rules_table, 20)
CCM1Q_DATA_ALIAS(ftst_s_test_rule_slot, test_rules_table, 24)
CCM1Q_DATA_ALIAS(ftst_d_test_rule_slot, test_rules_table, 28)
CCM1Q_DATA_ALIAS(ftst_x_test_rule_slot, test_rules_table, 32)
CCM1Q_DATA_ALIAS(bit_field_test_rule_supplementary_forms, bit_field_test_rule_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(ftst_x_test_rule, ftst_x_test_rule, 0)
CCM1Q_DATA_ALIAS(ftst_s_test_rule, fpu_test_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(ftst_d_test_rule, ftst_d_test_form, 0)
CCM1Q_DATA_ALIAS(test_byte_bit_in_memory_or_data_register_rule, test_bit_forms, 0)
CCM1Q_DATA_ALIAS(test_byte_bit_with_swapped_operands_rule, test_bit_forms, 24)
CCM1Q_DATA_ALIAS(test_word_bit_in_data_register_rule, test_bit_forms, 48)
CCM1Q_DATA_ALIAS(test_word_bit_with_swapped_operands_rule, test_bit_forms, 72)
CCM1Q_DATA_ALIAS(test_word_low_byte_bit_in_memory_rule, test_bit_forms, 96)
CCM1Q_DATA_ALIAS(test_word_high_byte_bit_in_memory_rule, test_bit_forms, 120)
CCM1Q_DATA_ALIAS(test_word_low_byte_bit_with_swapped_operands_rule, test_bit_forms, 144)
CCM1Q_DATA_ALIAS(test_word_high_byte_bit_with_swapped_operands_rule, test_bit_forms, 168)
CCM1Q_DATA_ALIAS(test_long_bit_in_data_register_rule, test_bit_forms, 192)
CCM1Q_DATA_ALIAS(test_long_bit_with_swapped_operands_rule, test_bit_forms, 216)
CCM1Q_DATA_ALIAS(test_long_low_byte_bit_in_memory_rule, test_bit_forms, 240)
CCM1Q_DATA_ALIAS(test_long_second_byte_bit_in_memory_rule, test_bit_forms, 264)
CCM1Q_DATA_ALIAS(test_long_third_byte_bit_in_memory_rule, test_bit_forms, 288)
CCM1Q_DATA_ALIAS(test_long_high_byte_bit_in_memory_rule, test_bit_forms, 312)
CCM1Q_DATA_ALIAS(test_long_low_byte_bit_with_swapped_operands_rule, test_bit_forms, 336)
CCM1Q_DATA_ALIAS(test_long_second_byte_bit_with_swapped_operands_rule, test_bit_forms, 360)
CCM1Q_DATA_ALIAS(test_long_third_byte_bit_with_swapped_operands_rule, test_bit_forms, 384)
CCM1Q_DATA_ALIAS(test_long_high_byte_bit_with_swapped_operands_rule, test_bit_forms, 408)
CCM1Q_DATA_ALIAS(test_bit_rules, test_bit_rules_table, 0)
CCM1Q_DATA_ALIAS(btst_bit_test_rule_slot, test_bit_rules_table, 24)
