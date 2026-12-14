/* Assembly templates for moves, field operations and conversions. */

static char left_operand_suffix_template[8] CCM1Q_DATA_AT(left_operand_suffix_template) = "$l";
static char text_clr_b_l[10] CCM1Q_DATA_AT(text_clr_b_l) = "\tCLR.B\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_clr_w_l[10] CCM1Q_DATA_AT(text_clr_w_l) = "\tCLR.W\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_clr_l_l[10] CCM1Q_DATA_AT(text_clr_l_l) = "\tCLR.L\t$l";
CCM1Q_ZERO_SPAN(6);
static char text_move_b_r_l[14] CCM1Q_DATA_AT(text_move_b_r_l) = "\tMOVE.B\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_move_w_r_l[14] CCM1Q_DATA_AT(text_move_w_r_l) = "\tMOVE.W\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_sub_l_l_l[13] CCM1Q_DATA_AT(text_sub_l_l_l) = "\tSUB.L\t$l,$l";
CCM1Q_ZERO_SPAN(3);
static char text_move_l_r_l[14] CCM1Q_DATA_AT(text_move_l_r_l) = "\tMOVE.L\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_move_w_r_l_2[15] CCM1Q_DATA_AT(text_move_w_r_l_2) = "\tMOVE.W\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_moveq_l_r_l[16] CCM1Q_DATA_AT(text_moveq_l_r_l) = "\tMOVEQ.L\t#$r,$l";
static char text_i_moveq_l_r_1_z_move_l_1[34] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_move_l_1) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tMOVE.L\t$1,$l";
CCM1Q_ZERO_SPAN(6);
static char text_move_l_r_l_2[15] CCM1Q_DATA_AT(text_move_l_r_l_2) = "\tMOVE.L\t#$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_move_l_r_1_l_move_l_r_2_l[37] CCM1Q_DATA_AT(text_move_l_r_1_l_move_l_r_2_l) = "\tMOVE.L\t#$r:1,$l\n\tMOVE.L\t#$r:2,$l:x4";
CCM1Q_ZERO_SPAN(3);
static char text_move_l_r_l_move_l_r_x4_l_x4[34] CCM1Q_DATA_AT(text_move_l_r_l_move_l_r_x4_l_x4) = "\tMOVE.L\t$r,$l\n\tMOVE.L\t$r:x4,$l:x4";
CCM1Q_ZERO_SPAN(6);
static char text_fmove_s_r_l[15] CCM1Q_DATA_AT(text_fmove_s_r_l) = "\tFMOVE.S\t$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fmove_s_r_l_2[16] CCM1Q_DATA_AT(text_fmove_s_r_l_2) = "\tFMOVE.S\t#$r,$l";
static char text_fmovecr_x_0x0f_l[20] CCM1Q_DATA_AT(text_fmovecr_x_0x0f_l) = "\tFMOVECR.X #0x0f,$l";
CCM1Q_ZERO_SPAN(4);
static char text_fmovecr_x_0x32_l[20] CCM1Q_DATA_AT(text_fmovecr_x_0x32_l) = "\tFMOVECR.X #0x32,$l";
CCM1Q_ZERO_SPAN(4);
static char text_fmove_d_r_l[15] CCM1Q_DATA_AT(text_fmove_d_r_l) = "\tFMOVE.D\t$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fmove_x_r_l[15] CCM1Q_DATA_AT(text_fmove_x_r_l) = "\tFMOVE.X\t$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_lea_r_l[11] CCM1Q_DATA_AT(text_lea_r_l) = "\tLEA\t$r,$l";
CCM1Q_ZERO_SPAN(5);
static char text_lea_r_1_move_w_1_l[25] CCM1Q_DATA_AT(text_lea_r_1_move_w_1_l) = "\tLEA\t$r,$1\n\tMOVE.W\t$1,$l";
CCM1Q_ZERO_SPAN(7);
static char text_lea_r_1_move_l_1_l[25] CCM1Q_DATA_AT(text_lea_r_1_move_l_1_l) = "\tLEA\t$r,$1\n\tMOVE.L\t$1,$l";
CCM1Q_ZERO_SPAN(7);
static char text_move_l_r_g_l_g_lea_g_pc_l[40] CCM1Q_DATA_AT(text_move_l_r_g_l_g_lea_g_pc_l) = "\tMOVE.L\t#$r-$g,$l\n$g\tLEA\t$g(PC,$l.L),$l";
static char text_move_l_r_g_1_g_lea_g_pc_1[54] CCM1Q_DATA_AT(text_move_l_r_g_1_g_lea_g_pc_1) = "\tMOVE.L\t#$r-$g,$1\n$g\tLEA\t$g(PC,$1.L),$1\n\tMOVE.W\t$1,$l";
CCM1Q_ZERO_SPAN(2);
static char text_move_l_r_g_1_g_lea_g_pc_1_2[54] CCM1Q_DATA_AT(text_move_l_r_g_1_g_lea_g_pc_1_2) = "\tMOVE.L\t#$r-$g,$1\n$g\tLEA\t$g(PC,$1.L),$1\n\tMOVE.L\t$1,$l";
static char bit_field_mask_templates[122] CCM1Q_DATA_AT(bit_field_mask_templates) = "\000" "\000\tAND.B\t#~(((1<<$L)-1)<<(8-$O-$L)),$l\000\000\000\000\tAND.W\t#~(((1<<$L)-1)<<(0x10-$O-$L)),$l\000\tAND.L\t#~(((1<<$L)-1)<<(0x20-$O-$L)),$l";
static char text_move_l_l_2_a7_move_l_d0_a7[130] CCM1Q_DATA_AT(text_move_l_l_2_a7_move_l_d0_a7) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.B\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
CCM1Q_ZERO_SPAN(6);
static char text_move_l_l_2_a7_move_l_d0_a7_2[130] CCM1Q_DATA_AT(text_move_l_l_2_a7_move_l_d0_a7_2) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.W\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
CCM1Q_ZERO_SPAN(6);
static char text_move_l_l_2_a7_move_l_d0_a7_4[130] CCM1Q_DATA_AT(text_move_l_l_2_a7_move_l_d0_a7_4) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.L\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
CCM1Q_ZERO_SPAN(6);
static char text_move_l_d0_a7_move_l_l_1_d0_f[76] CCM1Q_DATA_AT(text_move_l_d0_a7_move_l_l_1_d0_f) = "\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tFMOVE.S\t$r,0($l:2,D0.L)\n\tMOVE.L\t(A7)+,D0";
CCM1Q_ZERO_SPAN(4);
static char text_move_l_d0_a7_move_l_l_1_d0_f_2[76] CCM1Q_DATA_AT(text_move_l_d0_a7_move_l_l_1_d0_f_2) = "\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tFMOVE.D\t$r,0($l:2,D0.L)\n\tMOVE.L\t(A7)+,D0";
CCM1Q_ZERO_SPAN(4);
static char text_move_b_r_z_1_l_1_move_b[68] CCM1Q_DATA_AT(text_move_b_r_z_1_l_1_move_b) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#1,$l:1$Z";
CCM1Q_ZERO_SPAN(4);
static char text_move_b_r_z_1_l_1_move_b_2[92] CCM1Q_DATA_AT(text_move_b_r_z_1_l_1_move_b_2) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#2,$l:1$Z";
CCM1Q_ZERO_SPAN(4);
static char text_move_b_r_z_1_l_1_move_b_4[116] CCM1Q_DATA_AT(text_move_b_r_z_1_l_1_move_b_4) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#3,$l:1$Z";
CCM1Q_ZERO_SPAN(4);
static char text_move_l_l_1_1_g_move_b_r_z[77] CCM1Q_DATA_AT(text_move_l_l_1_1_g_move_b_r_z) = "\tMOVE.L\t#$L-1,$1\n$g\n\tMOVE.B\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g$C\n\tSUB.L\t#$L,$l:1$Z";
CCM1Q_ZERO_SPAN(3);
static char text_move_l_l_1_g_move_b_r_z_1[86] CCM1Q_DATA_AT(text_move_l_l_1_g_move_b_r_z_1) = "\tMOVE.L\t#$L,$1\n$g\n\tMOVE.B\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g$C\n\tSUB.L\t#$L,$l:1$Z";
CCM1Q_ZERO_SPAN(2);
static char text_move_l_r_z_1_l_1_move_w[68] CCM1Q_DATA_AT(text_move_l_r_z_1_l_1_move_w) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUBQ.L\t#4,$l:1$Z";
CCM1Q_ZERO_SPAN(4);
static char text_move_l_r_z_1_l_1_move_l[68] CCM1Q_DATA_AT(text_move_l_r_z_1_l_1_move_l) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1),($l:1)$C\n\tSUBQ.L\t#4,$l:1$Z";
CCM1Q_ZERO_SPAN(4);
static char text_move_l_r_z_1_l_1_move_l_2[92] CCM1Q_DATA_AT(text_move_l_r_z_1_l_1_move_l_2) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1)+,($l:1)+\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUBQ.L\t#8,$l:1$Z";
CCM1Q_ZERO_SPAN(4);
static char text_move_l_r_z_1_l_1_move_l_4[92] CCM1Q_DATA_AT(text_move_l_r_z_1_l_1_move_l_4) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1)+,($l:1)+\n\tMOVE.L\t($r:1),($l:1)$C\n\tSUBQ.L\t#8,$l:1$Z";
CCM1Q_ZERO_SPAN(4);
static char text_move_l_l_2_4_1_1_g_move[109] CCM1Q_DATA_AT(text_move_l_l_2_4_1_1_g_move) = "\tMOVE.L\t#(($L-2)/4)-1,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUB.L\t#$L-2,$l:1$Z";
CCM1Q_ZERO_SPAN(3);
static char text_move_l_l_2_4_1_g_move_l[116] CCM1Q_DATA_AT(text_move_l_l_2_4_1_g_move_l) = "\tMOVE.L\t#($L-2)/4,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUB.L\t#$L-2,$l:1$Z";
CCM1Q_ZERO_SPAN(4);
static char text_move_l_l_4_1_1_g_move_l[81] CCM1Q_DATA_AT(text_move_l_l_4_1_1_g_move_l) = "\tMOVE.L\t#($L/4)-1,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g$C\n\tSUB.L\t#$L,$l:1$Z";
CCM1Q_ZERO_SPAN(7);
static char text_move_l_l_4_1_g_move_l_r_z[88] CCM1Q_DATA_AT(text_move_l_l_4_1_g_move_l_r_z) = "\tMOVE.L\t#$L/4,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g$C\n\tSUB.L\t#$L,$l:1$Z";
static char text_x_n_adds_y_j3[17] CCM1Q_DATA_AT(text_x_n_adds_y_j3) = "\t$x$N__adds$y$J3";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_addd_y_j3[17] CCM1Q_DATA_AT(text_x_n_addd_y_j3) = "\t$x$N__addd$y$J3";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_subs_y_j3[17] CCM1Q_DATA_AT(text_x_n_subs_y_j3) = "\t$x$N__subs$y$J3";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_subd_y_j3[17] CCM1Q_DATA_AT(text_x_n_subd_y_j3) = "\t$x$N__subd$y$J3";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_muls_y_j3[17] CCM1Q_DATA_AT(text_x_n_muls_y_j3) = "\t$x$N__muls$y$J3";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_muld_y_j3[17] CCM1Q_DATA_AT(text_x_n_muld_y_j3) = "\t$x$N__muld$y$J3";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_divs_y_j3[17] CCM1Q_DATA_AT(text_x_n_divs_y_j3) = "\t$x$N__divs$y$J3";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_divd_y_j3[17] CCM1Q_DATA_AT(text_x_n_divd_y_j3) = "\t$x$N__divd$y$J3";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_negs_y_j2[17] CCM1Q_DATA_AT(text_x_n_negs_y_j2) = "\t$x$N__negs$y$J2";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_negd_y_j2[17] CCM1Q_DATA_AT(text_x_n_negd_y_j2) = "\t$x$N__negd$y$J2";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_stod_y_j2[17] CCM1Q_DATA_AT(text_x_n_stod_y_j2) = "\t$x$N__stod$y$J2";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_dtos_y_j2[17] CCM1Q_DATA_AT(text_x_n_dtos_y_j2) = "\t$x$N__dtos$y$J2";
CCM1Q_ZERO_SPAN(7);
static char text_x_n_stosl_y_j1[18] CCM1Q_DATA_AT(text_x_n_stosl_y_j1) = "\t$x$N__stosl$y$J1";
CCM1Q_ZERO_SPAN(6);
static char text_x_n_stoul_y_j1[18] CCM1Q_DATA_AT(text_x_n_stoul_y_j1) = "\t$x$N__stoul$y$J1";
CCM1Q_ZERO_SPAN(6);
static char text_x_n_dtosl_y_j1[18] CCM1Q_DATA_AT(text_x_n_dtosl_y_j1) = "\t$x$N__dtosl$y$J1";
CCM1Q_ZERO_SPAN(6);
static char text_x_n_dtoul_y_j1[18] CCM1Q_DATA_AT(text_x_n_dtoul_y_j1) = "\t$x$N__dtoul$y$J1";
CCM1Q_ZERO_SPAN(6);
static char text_ext_w_d0_ext_l_d0_x_z_n_sltos[40] CCM1Q_DATA_AT(text_ext_w_d0_ext_l_d0_x_z_n_sltos) = "\tEXT.W\tD0\n\tEXT.L\tD0\n\t$x:z$N__sltos$y$J1";
static char text_extb_l_d0_x_z_n_sltos_y_j1[31] CCM1Q_DATA_AT(text_extb_l_d0_x_z_n_sltos_y_j1) = "\tEXTB.L\tD0\n\t$x:z$N__sltos$y$J1";
CCM1Q_ZERO_SPAN(1);
static char text_and_l_0xff_d0_x_z_n_ultos_y_j[36] CCM1Q_DATA_AT(text_and_l_0xff_d0_x_z_n_ultos_y_j) = "\tAND.L\t#0xff,D0\n\t$x:z$N__ultos$y$J1";
CCM1Q_ZERO_SPAN(4);
static char text_ext_l_d0_x_z_n_sltos_y_j1[30] CCM1Q_DATA_AT(text_ext_l_d0_x_z_n_sltos_y_j1) = "\tEXT.L\tD0\n\t$x:z$N__sltos$y$J1";
CCM1Q_ZERO_SPAN(2);
static char text_and_l_0xffff_d0_x_z_n_ultos_y[38] CCM1Q_DATA_AT(text_and_l_0xffff_d0_x_z_n_ultos_y) = "\tAND.L\t#0xffff,D0\n\t$x:z$N__ultos$y$J1";
CCM1Q_ZERO_SPAN(2);
static char text_x_z_n_sltos_y_j1[20] CCM1Q_DATA_AT(text_x_z_n_sltos_y_j1) = "\t$x:z$N__sltos$y$J1";
CCM1Q_ZERO_SPAN(4);
static char text_x_z_n_ultos_y_j1[20] CCM1Q_DATA_AT(text_x_z_n_ultos_y_j1) = "\t$x:z$N__ultos$y$J1";
CCM1Q_ZERO_SPAN(4);
static char text_ext_w_d0_ext_l_d0_x_z_n_sltod[40] CCM1Q_DATA_AT(text_ext_w_d0_ext_l_d0_x_z_n_sltod) = "\tEXT.W\tD0\n\tEXT.L\tD0\n\t$x:z$N__sltod$y$J1";
static char text_extb_l_d0_x_z_n_sltod_y_j1[31] CCM1Q_DATA_AT(text_extb_l_d0_x_z_n_sltod_y_j1) = "\tEXTB.L\tD0\n\t$x:z$N__sltod$y$J1";
CCM1Q_ZERO_SPAN(1);
static char text_and_l_0xff_d0_x_z_n_ultod_y_j[36] CCM1Q_DATA_AT(text_and_l_0xff_d0_x_z_n_ultod_y_j) = "\tAND.L\t#0xff,D0\n\t$x:z$N__ultod$y$J1";
CCM1Q_ZERO_SPAN(4);
static char text_ext_l_d0_x_z_n_sltod_y_j1[30] CCM1Q_DATA_AT(text_ext_l_d0_x_z_n_sltod_y_j1) = "\tEXT.L\tD0\n\t$x:z$N__sltod$y$J1";
CCM1Q_ZERO_SPAN(2);
static char text_and_l_0xffff_d0_x_z_n_ultod_y[38] CCM1Q_DATA_AT(text_and_l_0xffff_d0_x_z_n_ultod_y) = "\tAND.L\t#0xffff,D0\n\t$x:z$N__ultod$y$J1";
CCM1Q_ZERO_SPAN(2);
static char text_x_z_n_sltod_y_j1[20] CCM1Q_DATA_AT(text_x_z_n_sltod_y_j1) = "\t$x:z$N__sltod$y$J1";
CCM1Q_ZERO_SPAN(4);
static char text_x_z_n_ultod_y_j1[20] CCM1Q_DATA_AT(text_x_z_n_ultod_y_j1) = "\t$x:z$N__ultod$y$J1";
CCM1Q_ZERO_SPAN(4);
static char text_clr_w_l_move_b_r_l[24] CCM1Q_DATA_AT(text_clr_w_l_move_b_r_l) = "\tCLR.W\t$l\n\tMOVE.B\t$r,$l";
static char text_moveq_l_0_l_move_b_r_l[29] CCM1Q_DATA_AT(text_moveq_l_0_l_move_b_r_l) = "\tMOVEQ.L\t#0,$l\n\tMOVE.B\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_moveq_l_0_l_move_w_r_l[29] CCM1Q_DATA_AT(text_moveq_l_0_l_move_w_r_l) = "\tMOVEQ.L\t#0,$l\n\tMOVE.W\t$r,$l";
CCM1Q_ZERO_SPAN(3);
static char text_fmove_s_r_l_4[15] CCM1Q_DATA_AT(text_fmove_s_r_l_4) = "\tFMOVE.S\t$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fmove_d_r_l_2[15] CCM1Q_DATA_AT(text_fmove_d_r_l_2) = "\tFMOVE.D\t$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fintrz_x_r_1_fmove_b_1_l[31] CCM1Q_DATA_AT(text_fintrz_x_r_1_fmove_b_1_l) = "\tFINTRZ.X $r,$1\n\tFMOVE.B\t$1,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fintrz_x_r_1_fmove_w_1_l[31] CCM1Q_DATA_AT(text_fintrz_x_r_1_fmove_w_1_l) = "\tFINTRZ.X $r,$1\n\tFMOVE.W\t$1,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fintrz_x_r_1_fmove_l_1_l[31] CCM1Q_DATA_AT(text_fintrz_x_r_1_fmove_l_1_l) = "\tFINTRZ.X $r,$1\n\tFMOVE.L\t$1,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fintrz_x_r_1_fsub_s_4f_1_fm[62] CCM1Q_DATA_AT(text_fintrz_x_r_1_fsub_s_4f_1_fm) = "\tFINTRZ.X $r,$1\n\tFSUB.S #:4f,$1\n\tFMOVE.L $1,$l\n\tBCHG.L #31,$l";
CCM1Q_ZERO_SPAN(2);
static char text_x_fintrz_y[14] CCM1Q_DATA_AT(text_x_fintrz_y) = "\t$x__fintrz$y";
CCM1Q_ZERO_SPAN(2);
static char text_x_fuintrz_y[15] CCM1Q_DATA_AT(text_x_fuintrz_y) = "\t$x__fuintrz$y";
CCM1Q_ZERO_SPAN(1);
static char text_fmove_b_r_l[15] CCM1Q_DATA_AT(text_fmove_b_r_l) = "\tFMOVE.B\t$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fmove_w_r_l[15] CCM1Q_DATA_AT(text_fmove_w_r_l) = "\tFMOVE.W\t$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_fmove_l_r_l[15] CCM1Q_DATA_AT(text_fmove_l_r_l) = "\tFMOVE.L\t$r,$l";
CCM1Q_ZERO_SPAN(1);
static char text_moveq_l_0_1_move_b_r_1_fmove[44] CCM1Q_DATA_AT(text_moveq_l_0_1_move_b_r_1_fmove) = "\tMOVEQ.L\t#0,$1\n\tMOVE.B\t$r,$1\n\tFMOVE.L\t$1,$l";
CCM1Q_ZERO_SPAN(4);
static char text_moveq_l_0_1_move_w_r_1_fmove[44] CCM1Q_DATA_AT(text_moveq_l_0_1_move_w_r_1_fmove) = "\tMOVEQ.L\t#0,$1\n\tMOVE.W\t$r,$1\n\tFMOVE.L\t$1,$l";
CCM1Q_ZERO_SPAN(4);
static char text_move_l_r_1_bchg_l_31_1_fmove[60] CCM1Q_DATA_AT(text_move_l_r_1_bchg_l_31_1_fmove) = "\tMOVE.L $r,$1\n\tBCHG.L #31,$1\n\tFMOVE.L $1,$l\n\tFADD.S #:4f,$l";
CCM1Q_ZERO_SPAN(4);
static char text_clr_w_l_move_b_r_1_l_clr_w_1[66] CCM1Q_DATA_AT(text_clr_w_l_move_b_r_1_l_clr_w_1) = "\tCLR.W\t$l\n\tMOVE.B\t$r:1,$l\n\tCLR.W\t$1\n\tMOVE.B\t$r:2,$1\n\tMULU.W\t$1,$l";
CCM1Q_ZERO_SPAN(6);
static char text_move_b_r_1_l_ext_w_l_move_b[66] CCM1Q_DATA_AT(text_move_b_r_1_l_ext_w_l_move_b) = "\tMOVE.B\t$r:1,$l\n\tEXT.W\t$l\n\tMOVE.B\t$r:2,$1\n\tEXT.W\t$1\n\tMULU.W\t$1,$l";
CCM1Q_ZERO_SPAN(6);
static char text_move_w_r_1_l_mulu_w_r_2_l[32] CCM1Q_DATA_AT(text_move_w_r_1_l_mulu_w_r_2_l) = "\tMOVE.W\t$r:1,$l\n\tMULU.W\t$r:2,$l";
static char text_move_w_r_1_l_muls_w_r_2_l[32] CCM1Q_DATA_AT(text_move_w_r_1_l_muls_w_r_2_l) = "\tMOVE.W\t$r:1,$l\n\tMULS.W\t$r:2,$l";
static char text_bfins_r_l_o_l[22] CCM1Q_DATA_AT(text_bfins_r_l_o_l) = "\tBFINS\t$r,$l$($O:$L$)";
CCM1Q_ZERO_SPAN(2);
static char text_bfclr_l_o_l[19] CCM1Q_DATA_AT(text_bfclr_l_o_l) = "\tBFCLR\t$l$($O:$L$)";
CCM1Q_ZERO_SPAN(5);
static char text_bfexts_r_l[14] CCM1Q_DATA_AT(text_bfexts_r_l) = "\tBFEXTS\t$r,$l";
CCM1Q_ZERO_SPAN(2);
static char text_bfextu_r_l[14] CCM1Q_DATA_AT(text_bfextu_r_l) = "\tBFEXTU\t$r,$l";
static uint8_t assign_supplementary_forms_padding[2] CCM1Q_DATA_AT(assign_supplementary_forms_padding) = {0};
static SdsInstructionRule assign_supplementary_forms[] CCM1Q_DATA_AT(assign_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, zero_constant_operand_rules, clr_b_l_template),
};
static SdsInstructionRule direct_move_assignment_forms[] CCM1Q_DATA_AT(direct_move_assignment_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, signed_byte_constant_operand_rules, moveq_lrl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, operand_byte_integers_operand_rules, move_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_DISABLED,
         immediate_displacement_indirect_operand_rules, delegate_byte_integers_operand_rules, move_ll2_a7_move_l_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, zero_constant_operand_rules, clr_wl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, signed_byte_constant_operand_rules, moveq_lrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, operand_words_and_pointers_operand_rules, move_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, zero_constant_operand_rules, sub_lll_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, operand_words_and_pointers_operand_rules, move_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_DISABLED,
         immediate_displacement_indirect_operand_rules, word_data_or_address_register_operand_rules, move_ll2_a7_move_l_1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, signed_byte_constant_operand_rules, moveq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, zero_constant_operand_rules, clr_ll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, TEMPORARY_SPECIAL_REGISTER,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, signed_byte_constant_operand_rules, imoveq_lr1_zmove_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, operand_longs_and_pointers_operand_rules, move_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, zero_constant_operand_rules, sub_lll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, operand_integers_and_pointers_operand_rules, move_wrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, operand_longs_and_pointers_operand_rules, move_lrl_template),
};
static SdsInstructionRule float_memory_copy_forms[] CCM1Q_DATA_AT(float_memory_copy_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_DISABLED,
         immediate_displacement_indirect_operand_rules, delegate_longs_and_pointers_operand_rules, move_l_l_2_a7_move_l_d0_a7_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         single_float_move_destination_rules, single_float_immediate_constant_operand_rules, move_l_r_l_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         single_float_move_destination_rules, indirection_or_delegate_single_float_operand_rules, move_lrl_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         wide_float_via_adjacent_long_memory_operand_rules, wide_float_immediate_constant_operand_rules, move_l_r_1_l_move_l_r_2_l_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         wide_float_via_adjacent_long_memory_operand_rules, wide_float_push_source_rules, move_l_r_l_move_l_r_x4_l_x4_template),
};
static SdsInstructionRule effective_address_assignment_forms[] CCM1Q_DATA_AT(effective_address_assignment_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, indexed_or_symbol_or_pc_relative_operand_rules, lea_rl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_WIDE_INTEGER,
         word_alterable_data_operand_rules, indexed_or_symbol_or_pc_relative_operand_rules, lea_r1_move_w1_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_WIDE_INTEGER,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, indexed_or_symbol_or_pc_relative_operand_rules, lea_r1_move_l1_l_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, pc_relative_symbol_only_operand_rules, move_lrglglea_gp_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_WIDE_INTEGER,
         word_alterable_data_operand_rules, pc_relative_symbol_only_operand_rules, move_lrg1_glea_gp_template),
};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(forward_negated_wide_float_operand_template, left_operand_suffix_template, 0)
CCM1Q_DATA_ALIAS(clr_b_l_template, text_clr_b_l, 0)
CCM1Q_DATA_ALIAS(clr_wl_template, text_clr_w_l, 0)
CCM1Q_DATA_ALIAS(clr_ll_template, text_clr_l_l, 0)
CCM1Q_DATA_ALIAS(move_brl_template, text_move_b_r_l, 0)
CCM1Q_DATA_ALIAS(move_wrl_template, text_move_w_r_l, 0)
CCM1Q_DATA_ALIAS(sub_lll_template, text_sub_l_l_l, 0)
CCM1Q_DATA_ALIAS(move_lrl_template, text_move_l_r_l, 0)
CCM1Q_DATA_ALIAS(move_wrl_0_template, text_move_w_r_l_2, 0)
CCM1Q_DATA_ALIAS(moveq_lrl_template, text_moveq_l_r_l, 0)
CCM1Q_DATA_ALIAS(imoveq_lr1_zmove_template, text_i_moveq_l_r_1_z_move_l_1, 0)
CCM1Q_DATA_ALIAS(move_l_r_l_template, text_move_l_r_l_2, 0)
CCM1Q_DATA_ALIAS(move_l_r_1_l_move_l_r_2_l_template, text_move_l_r_1_l_move_l_r_2_l, 0)
CCM1Q_DATA_ALIAS(move_l_r_l_move_l_r_x4_l_x4_template, text_move_l_r_l_move_l_r_x4_l_x4, 0)
CCM1Q_DATA_ALIAS(fmove_s_r_l_template, text_fmove_s_r_l, 0)
CCM1Q_DATA_ALIAS(fmove_s_r_l_template_2, text_fmove_s_r_l_2, 0)
CCM1Q_DATA_ALIAS(fmovecr_x_0x0f_l_template, text_fmovecr_x_0x0f_l, 0)
CCM1Q_DATA_ALIAS(fmovecr_x_0x32_l_template, text_fmovecr_x_0x32_l, 0)
CCM1Q_DATA_ALIAS(fmove_d_r_l_template, text_fmove_d_r_l, 0)
CCM1Q_DATA_ALIAS(fmove_x_r_l_template, text_fmove_x_r_l, 0)
CCM1Q_DATA_ALIAS(lea_rl_template, text_lea_r_l, 0)
CCM1Q_DATA_ALIAS(lea_r1_move_w1_l_template, text_lea_r_1_move_w_1_l, 0)
CCM1Q_DATA_ALIAS(lea_r1_move_l1_l_template, text_lea_r_1_move_l_1_l, 0)
CCM1Q_DATA_ALIAS(move_lrglglea_gp_template, text_move_l_r_g_l_g_lea_g_pc_l, 0)
CCM1Q_DATA_ALIAS(move_lrg1_glea_gp_template, text_move_l_r_g_1_g_lea_g_pc_1, 0)
CCM1Q_DATA_ALIAS(move_l_r_g_1_g_lea_g_pc_1_template, text_move_l_r_g_1_g_lea_g_pc_1_2, 0)
CCM1Q_DATA_ALIAS(move_ll2_a7_move_l_0_template, text_move_l_l_2_a7_move_l_d0_a7, 0)
CCM1Q_DATA_ALIAS(move_ll2_a7_move_l_1_template, text_move_l_l_2_a7_move_l_d0_a7_2, 0)
CCM1Q_DATA_ALIAS(move_l_l_2_a7_move_l_d0_a7_template, text_move_l_l_2_a7_move_l_d0_a7_4, 0)
CCM1Q_DATA_ALIAS(move_l_d0_a7_move_l_l_1_d0_f_template, text_move_l_d0_a7_move_l_l_1_d0_f, 0)
CCM1Q_DATA_ALIAS(move_l_d0_a7_move_l_l_1_d0_f_template_2, text_move_l_d0_a7_move_l_l_1_d0_f_2, 0)
CCM1Q_DATA_ALIAS(move_b_r_z_1_l_1_move_b_template, text_move_b_r_z_1_l_1_move_b, 0)
CCM1Q_DATA_ALIAS(move_b_r_z_1_l_1_move_b_template_2, text_move_b_r_z_1_l_1_move_b_2, 0)
CCM1Q_DATA_ALIAS(move_b_r_z_1_l_1_move_b_template_3, text_move_b_r_z_1_l_1_move_b_4, 0)
CCM1Q_DATA_ALIAS(move_l_l_1_1_g_move_b_r_z_template, text_move_l_l_1_1_g_move_b_r_z, 0)
CCM1Q_DATA_ALIAS(move_l_l_1_g_move_b_r_z_1_template, text_move_l_l_1_g_move_b_r_z_1, 0)
CCM1Q_DATA_ALIAS(move_l_r_z_1_l_1_move_w_template, text_move_l_r_z_1_l_1_move_w, 0)
CCM1Q_DATA_ALIAS(move_l_r_z_1_l_1_move_l_template, text_move_l_r_z_1_l_1_move_l, 0)
CCM1Q_DATA_ALIAS(move_l_r_z_1_l_1_move_l_template_2, text_move_l_r_z_1_l_1_move_l_2, 0)
CCM1Q_DATA_ALIAS(move_l_r_z_1_l_1_move_l_template_3, text_move_l_r_z_1_l_1_move_l_4, 0)
CCM1Q_DATA_ALIAS(move_l_l_2_4_1_1_g_move_template, text_move_l_l_2_4_1_1_g_move, 0)
CCM1Q_DATA_ALIAS(move_l_l_2_4_1_g_move_l_template, text_move_l_l_2_4_1_g_move_l, 0)
CCM1Q_DATA_ALIAS(move_l_l_4_1_1_g_move_l_template, text_move_l_l_4_1_1_g_move_l, 0)
CCM1Q_DATA_ALIAS(move_ll41_gmove_l_template, text_move_l_l_4_1_g_move_l_r_z, 0)
CCM1Q_DATA_ALIAS(x_n_adds_y_j3_template, text_x_n_adds_y_j3, 0)
CCM1Q_DATA_ALIAS(x_n_addd_y_j3_template, text_x_n_addd_y_j3, 0)
CCM1Q_DATA_ALIAS(x_n_subs_y_j3_template, text_x_n_subs_y_j3, 0)
CCM1Q_DATA_ALIAS(x_n_subd_y_j3_template, text_x_n_subd_y_j3, 0)
CCM1Q_DATA_ALIAS(x_n_muls_y_j3_template, text_x_n_muls_y_j3, 0)
CCM1Q_DATA_ALIAS(x_n_muld_y_j3_template, text_x_n_muld_y_j3, 0)
CCM1Q_DATA_ALIAS(x_n_divs_y_j3_template, text_x_n_divs_y_j3, 0)
CCM1Q_DATA_ALIAS(x_n_divd_y_j3_template, text_x_n_divd_y_j3, 0)
CCM1Q_DATA_ALIAS(x_n_negs_y_j2, text_x_n_negs_y_j2, 0)
CCM1Q_DATA_ALIAS(x_n_negd_y_j2, text_x_n_negd_y_j2, 0)
CCM1Q_DATA_ALIAS(x_n_stod_y_j2_template, text_x_n_stod_y_j2, 0)
CCM1Q_DATA_ALIAS(x_n_dtos_y_j2_template, text_x_n_dtos_y_j2, 0)
CCM1Q_DATA_ALIAS(xnstosl_yj1_template, text_x_n_stosl_y_j1, 0)
CCM1Q_DATA_ALIAS(xnstoul_yj1_template, text_x_n_stoul_y_j1, 0)
CCM1Q_DATA_ALIAS(xndtosl_yj1_template, text_x_n_dtosl_y_j1, 0)
CCM1Q_DATA_ALIAS(x_n_dtoul_y_j1_template, text_x_n_dtoul_y_j1, 0)
CCM1Q_DATA_ALIAS(ext_w_d0_ext_l_d0_x_z_n_sltos_template, text_ext_w_d0_ext_l_d0_x_z_n_sltos, 0)
CCM1Q_DATA_ALIAS(extb_l_d0_x_z_n_sltos_y_j1_template, text_extb_l_d0_x_z_n_sltos_y_j1, 0)
CCM1Q_DATA_ALIAS(and_l_0xff_d0_x_z_n_ultos_y_j_template, text_and_l_0xff_d0_x_z_n_ultos_y_j, 0)
CCM1Q_DATA_ALIAS(ext_l_d0_x_z_n_sltos_y_j1_template, text_ext_l_d0_x_z_n_sltos_y_j1, 0)
CCM1Q_DATA_ALIAS(and_l_0xffff_d0_x_z_n_ultos_y_template, text_and_l_0xffff_d0_x_z_n_ultos_y, 0)
CCM1Q_DATA_ALIAS(x_z_n_sltos_y_j1_template, text_x_z_n_sltos_y_j1, 0)
CCM1Q_DATA_ALIAS(x_z_n_ultos_y_j1_template, text_x_z_n_ultos_y_j1, 0)
CCM1Q_DATA_ALIAS(ext_w_d0_ext_l_d0_x_z_n_sltod_template, text_ext_w_d0_ext_l_d0_x_z_n_sltod, 0)
CCM1Q_DATA_ALIAS(extb_l_d0_x_z_n_sltod_y_j1_template, text_extb_l_d0_x_z_n_sltod_y_j1, 0)
CCM1Q_DATA_ALIAS(and_l_0xff_d0_x_z_n_ultod_y_j_template, text_and_l_0xff_d0_x_z_n_ultod_y_j, 0)
CCM1Q_DATA_ALIAS(ext_l_d0_x_z_n_sltod_y_j1_template, text_ext_l_d0_x_z_n_sltod_y_j1, 0)
CCM1Q_DATA_ALIAS(and_l_0xffff_d0_x_z_n_ultod_y_template, text_and_l_0xffff_d0_x_z_n_ultod_y, 0)
CCM1Q_DATA_ALIAS(x_z_n_sltod_y_j1_template, text_x_z_n_sltod_y_j1, 0)
CCM1Q_DATA_ALIAS(x_z_n_ultod_y_j1_template, text_x_z_n_ultod_y_j1, 0)
CCM1Q_DATA_ALIAS(clr_wlmove_brl_template, text_clr_w_l_move_b_r_l, 0)
CCM1Q_DATA_ALIAS(moveq_l0_lmove_br_template, text_moveq_l_0_l_move_b_r_l, 0)
CCM1Q_DATA_ALIAS(moveq_l_0_l_move_w_r_l_template, text_moveq_l_0_l_move_w_r_l, 0)
CCM1Q_DATA_ALIAS(fmove_s_r_l_4, text_fmove_s_r_l_4, 0)
CCM1Q_DATA_ALIAS(fmove_d_r_l_2, text_fmove_d_r_l_2, 0)
CCM1Q_DATA_ALIAS(fintrz_x_r_1_fmove_b_1_l, text_fintrz_x_r_1_fmove_b_1_l, 0)
CCM1Q_DATA_ALIAS(fintrz_x_r_1_fmove_w_1_l, text_fintrz_x_r_1_fmove_w_1_l, 0)
CCM1Q_DATA_ALIAS(fintrz_x_r_1_fmove_l_1_l, text_fintrz_x_r_1_fmove_l_1_l, 0)
CCM1Q_DATA_ALIAS(fintrz_x_r_1_fsub_s_4f_1_fm, text_fintrz_x_r_1_fsub_s_4f_1_fm, 0)
CCM1Q_DATA_ALIAS(x_fintrz_y, text_x_fintrz_y, 0)
CCM1Q_DATA_ALIAS(x_fuintrz_y, text_x_fuintrz_y, 0)
CCM1Q_DATA_ALIAS(fmove_b_r_l, text_fmove_b_r_l, 0)
CCM1Q_DATA_ALIAS(fmove_w_r_l, text_fmove_w_r_l, 0)
CCM1Q_DATA_ALIAS(fmove_l_r_l, text_fmove_l_r_l, 0)
CCM1Q_DATA_ALIAS(moveq_l_0_1_move_b_r_1_fmove, text_moveq_l_0_1_move_b_r_1_fmove, 0)
CCM1Q_DATA_ALIAS(moveq_l_0_1_move_w_r_1_fmove, text_moveq_l_0_1_move_w_r_1_fmove, 0)
CCM1Q_DATA_ALIAS(move_l_r_1_bchg_l_31_1_fmove, text_move_l_r_1_bchg_l_31_1_fmove, 0)
CCM1Q_DATA_ALIAS(clr_wlmove_br1_lc_template, text_clr_w_l_move_b_r_1_l_clr_w_1, 0)
CCM1Q_DATA_ALIAS(move_br1_lext_wlm_template, text_move_b_r_1_l_ext_w_l_move_b, 0)
CCM1Q_DATA_ALIAS(move_wr1_lmulu_wr_template, text_move_w_r_1_l_mulu_w_r_2_l, 0)
CCM1Q_DATA_ALIAS(move_wr1_lmuls_wr_template, text_move_w_r_1_l_muls_w_r_2_l, 0)
CCM1Q_DATA_ALIAS(bfins_r_l_o_l_template, text_bfins_r_l_o_l, 0)
CCM1Q_DATA_ALIAS(bfclr_l_o_l_template, text_bfclr_l_o_l, 0)
CCM1Q_DATA_ALIAS(bfexts_r_l_template, text_bfexts_r_l, 0)
CCM1Q_DATA_ALIAS(bfextu_r_l_template, text_bfextu_r_l, 0)
CCM1Q_DATA_ALIAS(rule_byte_assign_form, assign_supplementary_forms_padding, 2)
CCM1Q_DATA_ALIAS(move_quick_to_byte_register_rule, direct_move_assignment_forms, 0)
CCM1Q_DATA_ALIAS(move_byte_to_data_operand_rule, direct_move_assignment_forms, 24)
CCM1Q_DATA_ALIAS(store_byte_with_spilled_index_rule, direct_move_assignment_forms, 48)
CCM1Q_DATA_ALIAS(clear_word_data_operand_rule, direct_move_assignment_forms, 72)
CCM1Q_DATA_ALIAS(move_quick_to_word_register_rule, direct_move_assignment_forms, 96)
CCM1Q_DATA_ALIAS(move_word_to_data_operand_rule, direct_move_assignment_forms, 120)
CCM1Q_DATA_ALIAS(clear_word_address_register_rule, direct_move_assignment_forms, 144)
CCM1Q_DATA_ALIAS(move_word_to_address_register_rule, direct_move_assignment_forms, 168)
CCM1Q_DATA_ALIAS(store_word_with_spilled_index_rule, direct_move_assignment_forms, 192)
CCM1Q_DATA_ALIAS(move_quick_to_long_register_rule, direct_move_assignment_forms, 216)
CCM1Q_DATA_ALIAS(clear_long_data_operand_rule, direct_move_assignment_forms, 240)
CCM1Q_DATA_ALIAS(move_quick_to_long_operand_via_register_rule, direct_move_assignment_forms, 264)
CCM1Q_DATA_ALIAS(move_long_to_data_operand_rule, direct_move_assignment_forms, 288)
CCM1Q_DATA_ALIAS(clear_long_address_register_rule, direct_move_assignment_forms, 312)
CCM1Q_DATA_ALIAS(move_signed_word_immediate_to_long_address_register_rule, direct_move_assignment_forms, 336)
CCM1Q_DATA_ALIAS(move_long_to_address_register_rule, direct_move_assignment_forms, 360)
CCM1Q_DATA_ALIAS(rule_long_assign_form, float_memory_copy_forms, 0)
CCM1Q_DATA_ALIAS(rule_single_float_assign_form, float_memory_copy_forms, 24)
CCM1Q_DATA_ALIAS(copy_single_float_in_memory_rule, float_memory_copy_forms, 48)
CCM1Q_DATA_ALIAS(rule_wide_float_assign_form, float_memory_copy_forms, 72)
CCM1Q_DATA_ALIAS(copy_wide_float_in_memory_rule, float_memory_copy_forms, 96)
CCM1Q_DATA_ALIAS(load_effective_address_rule, effective_address_assignment_forms, 0)
CCM1Q_DATA_ALIAS(store_word_effective_address_rule, effective_address_assignment_forms, 24)
CCM1Q_DATA_ALIAS(store_long_effective_address_rule, effective_address_assignment_forms, 48)
CCM1Q_DATA_ALIAS(load_pc_relative_address_with_displacement_rule, effective_address_assignment_forms, 72)
CCM1Q_DATA_ALIAS(store_word_pc_relative_address_with_displacement_rule, effective_address_assignment_forms, 96)
