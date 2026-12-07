
void playskills2_1_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 绝命对峙目标死亡效果 
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if ( dead_jiance ( a , b->buff.shenfen ) && i[1] == b->buff.shenfen && b->buff.inti[0]) 
	{
		i[0] = -1 ; 
		b->buff.inti[0] = 0 ;
		print_all ("@s 决斗胜利 \n" , a->play[ b->buff.laiyuan ].name ); 
		unit_hpmax_percentage (a , b->buff.laiyuan , 1); // 回%100血 
		int success = 0 ;
		if ( b->buff.id == 2012 )
			add_buff_xitong(a, "绝命对峙的屏障" , 23, 5, 2, "struct skills", *c, "storey", 4); 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void player_skills2_1_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_1的减伤 
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if ( i[0] >= a->huihe && c->source_damage != i[1]) c->beadd_damage *= b->buff.floati[0];
	if(b->next != NULL) b->next->hanshu (a , b->next , c); 
}
void playskills2_1_2_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 2_1 侵蚀爆发 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->baofa && c->leixing == 1) // 侵蚀爆发 
	{
		int success = 0 ;
		struct buff p5; 
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[2] += c->baofa ; // 添加倍率 
		
		add_buff_xitong(a, "绝命对峙的物理易伤" , 15, -1, 7, 
		"struct skills", *c, "shenfen", b->buff.shenfen, "storey", c->baofa, 
		"storeymax", -1, "qingchu", 0, "floati0", 0.2, "inti2", 0x31); // 物理20%易伤 
	}
}
void playskills2_1_2_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff   i 为敌人进入的位置 
	add_buff_xitong(a, "击锤连弩侵蚀爆发" , 0, -1, 7, 
	"struct skills", a->play[b->buff.laiyuan].skills[b->buff.skills], "position", 1800, "shenfen", i, "zhengfu", -1,
	"hanshu_buff", playskills2_1_2_bedamage, "check", 0, "assemble", "bedamage");
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}
void player_skills2_1_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第1个_等级2
	struct buff p5; 
	if ( c->inti[0] < a->huihe )
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		c->inti[0] = a->huihe + 2 ; // 等效三回合 
		c->inti[1] = b->goal ;
		
		add_buff_xitong(a, "绝命对峙减防" , 11, 4, 4, 
		"struct skills", *c, "shenfen", b->goal, "qingchu", 0, "floati", 1, -0.5 * (c->id % 10));
		
		add_buff_xitong(a, "绝命对峙目标死亡效果" , 0, 4, 7, 
		"struct skills", *c, "position", 7000, "zhengfu", -1, "inti", 1, 1, "shenfen", b->goal, 
		"hanshu_buff", playskills2_1_cause_damage, "assemble", "be");
		
		print_all ("@s进入额外回合\n",b->name);	
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//		a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
	}
	else if(c->id == 2012)
	{
		for ( int i = 0 ; i < 6 ; i ++ ) if ( a->play[ c->inti[1]].die != 1 )
		{
			add_bedamage ( a , c->inti[1], NULL , tiqucanshu (a , b->shenfen , 0) * 0.5 , 1 , 0 , 0); // 造成侵蚀损伤 
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 0.5 , 1 , 1 , b->shenfen , c->inti[1], c->position , 1 , 0); // 50%攻击力物理直伤 
		}
	}
	else 
	{
		int storey = 0, success;
		struct cause_damage *p2 = xunzhao_cause_damage (& (a->play[ c->inti[1]].be) , c->id , 1000 , &success); 
		if ( success ) storey = p2->buff.storey;
		for ( int i = 0 ; i < 6 ; i ++ ) if ( a->play[ c->inti[1]].die != 1 )
		{
			struct bedamage_transfer b1;
			add_bedamage ( a , c->inti[1], &b1 , tiqucanshu (a , b->shenfen , 0) , 1 , c->inti[2] * 0.1 , 0); // 造成侵蚀损伤 
			storey += b1.baofa;
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 1 + c->inti[2] * 0.1 , 1 , b->shenfen , c->inti[1], c->position , 1 , 0); // 100%攻击力物理直伤 
//		print_all ("114514  1919180  @d\n",a->play[ c->inti[1]].die);
//	getch();
		}
		float beilv = 2;
		if ( !a->play[ c->inti[1]].die )
		{
			if ( success && p2->buff.storey * 1000 >= tiqucanshu ( a , c->inti[1], 3) ) 
			{
				print_all ("最后这发赏给你 \n" ); 
				add_cause_damage_max (a , p2->buff.storey * tiqucanshu (a , b->shenfen , 0) , 1 + c->inti[2] * 0.1 , 1 , b->shenfen , c->inti[1], c->position , 1 , 0);
				if ( !a->play[ c->inti[1]].die ) // 随后未目标死亡 
				{
					beilv = 1.5;
					storey = p2->buff.storey;
				}
			}
			else beilv = 0; // 目标未死亡并且血线不够则不触发 
		}
		if(beilv) 
		{
			if(beilv == 2) print_all ("最后这发赏给你 \n" ); 
			else beilv = 0.5;
			int goal ;
			if(goal = diffuse_tiqu_mubiao ( a , c->inti[2], 1))
			add_cause_damage_max (a , storey * tiqucanshu (a , b->shenfen , 0) * beilv , 1 + c->inti[2] * 0.1 , 1 , b->shenfen , goal , c->position , 1 , 0);
			if(goal = diffuse_tiqu_mubiao ( a , c->inti[2], -1))
			add_cause_damage_max (a , storey * tiqucanshu (a , b->shenfen , 0) * beilv , 1 + c->inti[2] * 0.1 , 1 , b->shenfen , goal , c->position , 1 , 0);
		}
	}
}
static void playskills2_1_addsk (struct assemble *a , struct attribute *b , struct skills *c) { // 2_1_addsk
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = -1 ; // 绝命对峙计算的回合数 
	c->inti[1] = -1 ; // 绝命对峙选择的目标 
	
	add_buff_xitong(a, "绝命对峙期间减伤" , 0, -1, 7, 
	"struct skills", *c, "position", 1000, "zhengfu", 1, "floati", 1, 0.5 - 0.25 * (c->id == 2012), 
	"hanshu_buff", player_skills2_1_be, "check", 0, "assemble", "be");
}
void playskills2_1_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_1_2;
	c->id = 2011; 
	playskills2_1_addsk (a, b, c); 
}
void playskills2_1_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_1_2;
	c->id = 2012; 
	c->inti[2] = 0 ; // 额外倍率 
	playskills2_1_addsk (a, b, c); 
	
	for ( int i = 1 ; i < 6 ; i ++ )
	{
		add_buff_xitong(a, "击锤连弩侵蚀爆发" , 0, -1, 7, 
		"struct skills", *c, "position", 1800, "shenfen", i, "zhengfu", -1, 
		"hanshu_buff", playskills2_1_2_bedamage, "check", 0, "assemble", "bedamage");
	}
	
	add_buff_xitong(a, "击锤连弩的初始添加Buff" , 0, -1, 4, 
	"struct skills", *c,"hanshu_buff", playskills2_1_2_beginbeaddbuff, "check", 0, "assemble", "assemble_beginbeaddbuff");
}


static void player_skills2_3_2_cause (struct assemble *a , struct attribute *b , struct skills *c) ; // 百式的弹射 
void player_skills2_3_2 (struct assemble *a , struct attribute *b , struct skills *c) ; // skills2级技能_第3个_等级2 给2_2_3用提前定义 
void player_skills2_2_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_2限伤 position = 2500
	if ( c->type_damage == 1 || c->type_damage == 2 ) // 物法
	{
		float i = tiqucanshu ( a , b->buff.shenfen , 3) ;
		if ( c->sum > i * b->buff.floati[0]) c->sum = i * b->buff.floati[0];
	} 
	b->next->hanshu (a , b->next , c);
}
void playskills2_2_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = playskills_NULL;
	c->id = 2021; 
	play_skill_name ( c->id , c->skillsname ) ;
	
	add_buff_xitong(a, "15%限伤" , 0, -1, 7, 
	"struct skills", *c, "position", 2500, "zhengfu", 1, "floati", 1, 0.15, "hanshu_buff", player_skills2_2_be, "check", 0, "assemble", "be");
	
	add_buff_xitong(a, "25%攻击力增加" , 10, -1, 4, 
	"struct skills", *c, "qingchu", 0, "floati0", 0.25, "check", 0);
	
	add_buff_xitong(a, "25%增伤" , 14, -1, 4, 
	"struct skills", *c, "qingchu", 0, "floati0", 0.25, "check", 0);
}
void player_skills2_2_2_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_2_2造成法直伤增伤和追加附伤 position=2000
	if ( c->type_damage == 2 ) // 法术 
	{
		b->buff.storey ++ ;
		if ( c->type_direct_damage ) // 直伤
		{
			add_cause_damage_max (a, tiqucanshu (a , b->buff.shenfen , 0) * 2, 1, 0, b->buff.shenfen, c->target_damage, b->buff.skills, 2, 0);
			// 200%法术附伤 
			ifdie_hp_mubiao(a, &(c->target_damage) );  // 如果此次攻击击杀目标，则切换目标
		}
		if ( b->buff.storey > 60 ) c->add_damage += 1.8 ;
		else c->add_damage += 0.03 * b->buff.storey ; // 法术增伤 
	}
	b->next->hanshu (a , b->next , c);
}
void player_skills2_2_2_cause_fakang (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_2_2无视50点法抗 
	if ( c->type_damage == 2 ) c->fakang -= 25 ;
	b->next->hanshu (a , b->next , c);
}
void player_skills2_2_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第2个_等级2
	print_all ("宇宙CQC Part5!\n" ); 
	int success = 0 , yichu = 0 ;
	struct buff p5; 
	struct cause_damage *p11 = xunzhao_mark_cause_damage (& (b->cause) , c->id , 1, 2000 , &success) ; 
//	if ( success && p11->hanshu != player_skills2_2_2_cause ) xunzhao_cause_damage ( p11 , c->id , 2000 , &success) ; 
	if ( success && p11->buff.storey >= 60 ) 
	{
		yichu = p11->buff.storey - 60 ;
		
		add_buff_xitong(a, "无视25点法抗" , 25, 3, 7, 
		"struct skills", *c, "zhengfu", 1, "qingchu", 0, "position", 3000, 
		"hanshu_buff", player_skills2_2_2_cause_fakang, "check", 0, "assemble", "cause");
	}
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
		add_cause_damage_max ( a , tiqucanshu (a , b->shenfen , 0) * (1 + 0.2 * p11->buff.storey ) , 1 + 0.01 * yichu , 1 , b->shenfen , j , c->position , 2 , 0 );
	if ( yichu ) p11->buff.storey -= yichu ;
	player_skills2_3_2_cause ( a , b , & ( b->skills[ c->inti[0]]) );// 触发百式的被动攻击
	c->cd = 2 ; 
}
void player_skills2_2_2_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_2_2展示 
	int success = 0 ; 
	struct cause_damage *p11 = xunzhao_cause_damage (& (b->cause) , c->id , 2000 , &success) ; 
	if ( success && p11->hanshu != player_skills2_2_2_cause ) xunzhao_cause_damage ( p11 , c->id , 2000 , &success) ; 
	if ( success )
	{
		if ( p11->buff.storey < 60 ) print_all ("法术增伤层数: @d" , p11->buff.storey);
		else if ( c->inti[0] != -1 ) print_all ("法术增伤层数: @d (已叠满至60层)" , p11->buff.storey);
		else print_all ("法术增伤已叠满至60层");
	}
}
void playskills2_2_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = playskills_NULL;
	c->inti[0] = -1 ;
	c->showskills = player_skills2_2_2_showskills ;
	for ( int i = 0 ; i < c->position ; i ++ )
	{
		if ( b->skills[ i ].id == 2032 || b->skills[ i ].id == 2031 )
		{
			c->hanshu = player_skills2_2_2;
			c->inti[0] = i ;
			if ( b->skills[ i ].id == 2032 )
			{
				b->skills[ i ].hanshu = player_skills2_3_2 ;
			}
		}
	}
	c->id = 2022; 
	play_skill_name ( c->id , c->skillsname ) ;
	
	add_buff_xitong(a, "宇宙CQC 增强版法术增伤" , 0, -1, 8, 
	"struct skills", *c, "position", 2000, "zhengfu", 1, "storey", 0, "mark", 1, 
	"hanshu_buff", player_skills2_2_2_cause, "check", 0, "assemble", "cause");
	
	add_buff_xitong(a, "10%限伤" , 0, -1, 7, 
	"struct skills", *c, "position", 2500, "zhengfu", 1, "floati", 1, 0.1, 
	"hanshu_buff", player_skills2_2_be, "check", 0, "assemble", "be"); // 限伤10% 
	
	add_buff_xitong(a, "50%攻击力增加" , 10, -1, 4, 
	"struct skills", *c, "qingchu", 0, "floati0", 0.5, "check", 0);
	
	add_buff_xitong(a, "50%增伤" , 14, -1, 5, 
	"struct skills", *c, "qingchu", 0, "floati0", 0.5, "check", 0, "mark", 2);
}

void player_skills2_3_2_fashuishang (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_3_2法术易伤 
	if ( c->type_damage == 2 ) // 法伤 
	{
		int p = b->buff.storey ; 
		if ( p > 30 ) p = 30 ;
		c->beadd_damage += p * 0.06 ; // 加算 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
static void player_skills2_3_2_cause (struct assemble *a , struct attribute *b , struct skills *c) { // 百式的弹射 
	if(b->die) return;
	print_all("@s 清除自身所有负面效果\n" , b->name);
	clear_all_debuff ( a , b->shenfen , -1 ) ;
	int success = 0 ;
	struct buff p5; 
	struct cause_damage_transfer e; 
	for ( int j = 0; j < 6 ; j ++ ) // 弹射 
	{
		int i4 ;
		if ( i4 = rand_tiqu_mubiao (a) )
		{
			if ( c->id == 2031 ) 
			{
				if ( add_cause_damage (a , & e , tiqucanshu (a , b->shenfen , 0) , 1 , 1 , b->shenfen , i4 , c->position , 2 , 0 ) ) // 法术直伤
				{
					a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
					if ( e.sum > 0 ) add_bedamage ( a , i4 , NULL , e.sum * 0.2 , 2 , 0 , 0); // 造成灼燃损伤 
				}
			}
			else 
			{
				add_buff_xitong(a, "宇宙CQC 百式的法术易伤" , 15, -1, 5, 
				"struct skills", *c, "shenfen", i4, "qingchu", 0, "hanshu_buff", player_skills2_3_2_fashuishang, "storeymax", -1);
				if ( add_cause_damage (a , & e , tiqucanshu (a , b->shenfen , 0) * 2 , 1 , 1 , b->shenfen , i4 , c->position , 2 , 0 ) ) // 法术直伤
				{
					a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
					if ( e.sum > 0 ) add_bedamage ( a , i4 , NULL , e.sum , 2 , 0 , 0); // 造成灼燃损伤 由20%提升至100% 
				}
			}
		}
		else break;
	}
}
void player_skills2_3_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_2回合开始弹射 position = 100
	player_skills2_3_2_cause ( a , & ( a->play[ b->buff.shenfen ]) , & ( a->play[ b->buff.shenfen ].skills[ b->buff.skills ]) ) ;
	b->next->hanshu (a , b->next);
}
void playskills2_3_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = playskills_NULL;
	c->id = 2031; 
	play_skill_name ( c->id , c->skillsname ) ;
	
	add_buff_xitong(a, "宇宙CQC 百式弹射攻击" , 0, -1, 6,  
	"struct skills", *c, "position", 100, "zhengfu", 1, "hanshu_buff", player_skills2_3_attribute_huihe, "check", 0, "assemble", "begin");
}
void player_skills2_3_2_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_3_2损失血量后回血 position = 900
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if ( !dead_jiance ( a , b->buff.shenfen ) ) unit_hpmax_percentage (a , b->buff.shenfen , 0.06); // 恢复6%最大血量 
//print_all("123 @f  @f\n",a->play[b->buff.shenfen].hp, tiqucanshu(a, b->buff.shenfen, 3));
}
void player_skills2_3_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第3个_等级2
	print_all ("宇宙CQC 里百式!\n" ); 
	
	add_buff_xitong(a, "50%加攻" , 10, 3, 4, 
	"struct skills", *c, "floati0", 0.5, "qingchu", 0, "check", 0);
	add_buff_xitong(a, "50%增伤" , 14, 3, 4, 
	"struct skills", *c, "floati0", 0.5, "qingchu", 0, "check", 0);
	
	player_skills2_3_2_cause ( a , b , c );// 触发百式的被动攻击
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{
		add_buff_xitong(a, "宇宙CQC 百式的法术易伤" , 15, -1, 6, 
		"struct skills", *c, "shenfen", j, "qingchu", 0, "hanshu_buff", player_skills2_3_2_fashuishang, "storeymax", -1, "storey", 6);
		int success;
		struct cause_damage *p2 = xunzhao_cause_damage (& (a->play[ j ].be) , c->id , 1000 , &success); 
		unit_hpmax_percentage (a , b->shenfen , 0.01 * p2->buff.storey); // 恢复层数百分比血量 
		if (success && p2->buff.storey >= 30) 
		{
			int yichu = p2->buff.storey - 30;
			if(add_buff_xitong(a, "减少25点法抗" , 12, 3, 5, 
			"floati0", float(-25), "inti0", 0, "struct skills", *c, "shenfen", j, "qingchu", 0)) // inti[0] = 0; // 加算  
			add_cause_damage_max( a , tiqucanshu (a , b->shenfen , 0) * 2 * ( 1 + yichu ) , 1 , 1 , b->shenfen , j , c->position , 2 , 0 );
			p2->buff.storey -= yichu; // 200%*(1+溢出)法术直伤 
		}
	}
	c->cd = 2 ; 
}
void playskills2_3_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = playskills_NULL;
	for ( int i = 0 ; i < c->position ; i ++ )
	{
		if ( b->skills[ i ].id == 2022 || b->skills[ i ].id == 2021 )
		{
			c->hanshu = player_skills2_3_2 ;
			if ( b->skills[ i ].id == 2022 )
			{
				b->skills[ i ].hanshu = player_skills2_2_2 ;
				b->skills[ i ].inti[0] = c->position ;
			}
		}
	}
	c->id = 2032; 
	play_skill_name ( c->id , c->skillsname ) ;
	
	add_buff_xitong(a, "宇宙CQC 百式弹射攻击" , 0, -1, 6,  
	"struct skills", *c, "position", 100, "zhengfu", 1, "hanshu_buff", player_skills2_3_attribute_huihe, "check", 0, "assemble", "begin");
	
	add_buff_xitong(a, "CQC百式 受伤后回血" , 0, -1, 6,  
	"struct skills", *c, "position", 900, "zhengfu", 1, "hanshu_buff", player_skills2_3_2_be, "check", 0, "assemble", "be"); // 受伤后回%6
}

void player_skills2_4_2 (struct assemble *a , struct attribute *b , struct skills *c);
static int playskills2_4_boom ( struct assemble *a , struct attribute *b , struct skills *c , int j) { // // 2_4炸弹爆炸 
//	if (a->play[ j ].die == 1) return ;
	int success = 0 ;
//	struct buff p5; 
	struct list *p2 = xunzhao_list ( & (a->play[j].list) , c->id , 0 , &success); 
	if (success && p2->buff.storey) 
	{
		p2->buff.storey = 0 ;
		if(c->id == 2041)
		{
			add_buff_xitong(a, "D12的眩晕" , 1, 1, 2, "struct skills", *c, "shenfen", j);
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3 , 1 , 0 , b->shenfen , j , c->position , 1 , 0); // 300%物理附伤 
		}
		else
		{
	    	int goal ;
			for ( int x = -1 ; x <= 1 ; x ++ ) if ( ( !x && !dead_jiance ( a , j ) ) || ( goal = diffuse_tiqu_mubiao ( a , j , x) ) )
			{
				if ( !x ) goal = j ;
				add_buff_xitong(a, "D12的眩晕" , 1, 1, 2, "struct skills", *c, "shenfen", goal);
				xunzhao_control (& (a->play[ goal ].control) , c->id , 500 , &success); 
				if ( success ) add_bedamage ( a , goal , NULL , 500 , 1 , 0 , 0); // 连接上 上一个的眩晕是否有找到 
			 	else add_bedamage ( a , goal , NULL , 1000 , 1 , 0 , 0); // 造成侵蚀损伤 
				add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 5 , 1 , 0 , b->shenfen , goal , c->position , 1 , 0); // 500%物理附伤 
			}
		}
		return 1;
	}
	return 0;
}
static void playskills2_4_2_boom ( struct assemble *a , struct attribute *b , struct skills *c ) { // 2_4_2炸弹全体 
	if ( c->inti[1]) c->inti[1] = 0 , c->inti[0] = 0 ; // 顺便清除计时 
	else return ;
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{
		playskills2_4_boom ( a , b , c , j);
	}
	c->cd = 0 ;
}
void playskills2_4_2_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 目标死亡效果 
	if (dead_jiance ( a , b->buff.shenfen ) == 1) 
	{
		if(playskills2_4_boom ( a , & ( a->play[b->buff.laiyuan ]) , & ( a->play[b->buff.laiyuan ].skills[ b->buff.skills ]) , b->buff.shenfen)) // 先引爆自身的 
		playskills2_4_2_boom ( a , & ( a->play[b->buff.laiyuan ]) , & ( a->play[b->buff.laiyuan ].skills[ b->buff.skills ]) ) ; // 再引爆全体的 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void player_skills2_4_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_4 玩家回合炸弹计时 position = 100 
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if ( i[0] > 0 )
	{
		i[0] -- ;
		if ( i[0] > 0 ) print_all (" @d\n" , 4 - i[0]); 
		else 
		{
			i[0] = 0 ; 
			print_all ("砰! 哈哈哈——\n");
			if ( b->buff.id == 2042 ) playskills2_4_2_boom ( a , & ( a->play[b->buff.laiyuan ]) , & ( a->play[b->buff.laiyuan ].skills[ b->buff.skills ]) ) ;
			else for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			{
				playskills2_4_boom ( a , & ( a->play[b->buff.laiyuan ]) , & ( a->play[b->buff.laiyuan ].skills[ b->buff.skills ]) , j);
			}
		}
	}
	b->next->hanshu (a , b->next);
}
void player_skills2_4_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_4展示  
	if ( c->inti[0] > 0 ) print_all ("炸弹计时: @d" , 4 - c->inti[0]);
}
static void playskills2_4_addsk (struct assemble *a , struct attribute *b , struct skills *c) { // 2_4_addsk
	c->hanshu = player_skills2_4_2;
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = -1 ; // 爆炸cd 
//	c->inti[1] = 1 ; // 全体爆炸 等级二使用 
	c->showskills = player_skills2_4_showskills ;
	
	add_buff_xitong(a, "D12倒计时" , 0, -1, 5, 
	"struct skills", *c, "position", 100, "hanshu_buff", player_skills2_4_attribute_huihe, "check", 0, "assemble", "begin");
}
void playskills2_4_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
//	c->hanshu = player_skills2_4_2;
	c->id = 2041; 
	playskills2_4_addsk (a , b , c);
}
void player_skills2_4_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第4个_等级2
	int success = 0 ;
	struct buff p5; 
	if ( c->inti[0] <= 0 ) c->inti[0] = 3 ; // 等效三回合 
	c->inti[1] = 1 ; 
	// 2_4炸弹 
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{
		add_buff_xitong(a, "炸弹" , 0, -1, 4, "struct skills", *c, "shenfen", j, "zhengfu", -1, "assemble", "list");
		if (c->id == 2042) 
		{
			add_buff_xitong(a, "D12的100%易伤" , 15, 4, 3, "shenfen" , j, "struct skills", *c, "floati", 1, float(1));
			add_buff_xitong(a, "目标死亡效果" , 0, -1, 6, 
			"struct skills", *c, "zhengfu", -1, "shenfen" , j, "position", 7000, "hanshu_buff", playskills2_4_2_cause_damage, "assemble", "be");
		}
	}
//	print_all (" @d\n" , 4 - c->inti[0]); 
	
	c->cd = 3 ;
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//	a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
}
void playskills2_4_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->id = 2042; 
	playskills2_4_addsk (a , b , c);
}

static void player_skills2_5_addshuangkang (struct assemble *a , struct attribute *b , struct skills *c , int cishu) {
	add_buff_xitong(a, "清天碧晓的防御力增加" , 11, 4, 3, 
	"struct skills", *c, "floati", 1, 0.25 * cishu, "hanshu_success", add_buff_success_copy_floati0);
	add_buff_xitong(a, "清天碧晓的法抗增加" , 12, 4, 3, 
	"struct skills", *c, "floati", 1, 0.25 * cishu, "hanshu_success", add_buff_success_copy_floati0);
	if(cishu / 2) unit_hpmax_percentage (a , b->shenfen , 0.25 * int ( cishu / 2 ));
}
void player_skills2_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第5个_等级1
	int cishu = clear_all_debuff ( a , b->shenfen , -1 ) ;
		c->cd = 3 ;
	if ( !cishu ) return ;
	player_skills2_5_addshuangkang (a , b , c , cishu);
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
		add_cause_damage_max ( a , a->play[ j ].value[3] * 0.03 * cishu , 1 , 1 , b->shenfen , j , c->position , 2 , 0 );
}
void playskills2_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_5_1;
	c->id = 2051; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills2_5_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第5个_等级2
	int cishu = clear_all_debuff ( a , b->shenfen , -1 ) + c->inti[0];
	c->inti[0] = 0 ;
	c->cd = 3 ;
	for ( int i = 0 ; i < 5 ; i ++ ) if ( b->bedamage_parametersum[ i ]) cishu ++ , b->bedamage_parametersum[ i ] = 0 ; // 清除损伤 
	if ( !cishu ) return ;
	player_skills2_5_addshuangkang (a , b , c , cishu);
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{
		struct cause_damage_transfer e;  
		if ( add_cause_damage (a , & e , a->play[ j ].value[3] * 0.06 * cishu , 1 , 1 , b->shenfen , j , c->position , 2 , 0 ) ) // 法术直伤  
		{ // 将基础生命值上限改为基础生命值上限 
			e.fakang -= 5 * cishu ;
			a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
		}
	}
	if ( cishu >= 4 ) // 层数达到4层 
	{
		c->inti[0] += ( cishu - 4 ) / 2 ; // 返回溢出一半 
		for ( int i = 0 ; i < b->skillsmax ; i ++ ) if ( b->skills[ i ].cd > 0 ) b->skills[ i ].cd -- ; // 减所有技能1cd 
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//		a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
	}
}
void player_skills2_5_2_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_5_2伤害转损伤 position = 2700
	if ( c->type_direct_damage && ( c->type_damage == 1 || c->type_damage == 2 ) && c->sum > 0 ) // 物法直伤 
	{
		float *i = a->play[b->buff.shenfen].bedamage_parametersum ;
		float p = c->sum * 0.2 , min = i[0];
		int min_i = 1 , min_p[5] = { 0 } ;
		c->sum *= 0.8 ; 
		for ( int x = 1 ; x < 5 ; x ++ ) 
		{
			if ( min == i[x]) 
				min_p[ min_i ] = x , min_i ++ ;
			else if ( min > i[x]) 
				min_i = 1 , min_p[0] = x , min = i[x]; // 找出损伤量相等的 
		}
		for ( int x = 0 ; x < min_i ; x ++ ) if ( !( rand() % ( min_i - x ) ) ) // 按顺序概率平分 
		{
			min_p[0] = min_p[x];
			break ;
		}
		add_bedamage ( a , b->buff.shenfen , NULL , p , min_p[0], 0 , 0); 
	} 
	b->next->hanshu (a , b->next , c);
}
void player_skills2_5_2_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_5_2展示  
	print_all ("层数: @d  " , c->inti[0]);
	int sum = 0 ;
	for ( int i = 0 ; i < 5 ; i ++ ) if ( b->bedamage_parametersum[ i ] > 0 ) sum ++ ;
	print_all ("拥有损伤个数: @d" , sum);
}
void playskills2_5_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_5_2;
	c->id = 2052; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 4 ; // 初始层数 
	c->showskills = player_skills2_5_2_showskills ;
	
	add_buff_xitong(a, "受到的直伤20%转损伤" , 0, -1, 6, 
	"struct skills", *c, "zhengfu", 1, "position", 2700, "hanshu_buff", player_skills2_5_2_be, "check", 0, "assemble", "be");
}

//void player_skills2_6_zhenshang (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_6真伤易伤  position = 1000
//	if ( c->type_damage == 3 ) // 真伤 
//		c->beadd_damage += b->buff.floati[0]; // 加算 
//	if(b->next != NULL) b->next->hanshu (a , b->next , c);
//}
void player_skills2_6_huihe_addhp (struct assemble *a , struct attribute_huihe *b) { // 技能2_6的 回合开始时回血 position = 500
	struct parametersum_transfer addhp; 
	addhp.value = tiqucanshu (a , b->buff.shenfen , 3) * b->buff.floati[0]; 
	a->play[ b->buff.shenfen ].treatment.hanshu (a , & (a->play[ b->buff.shenfen ].treatment) , & addhp);
	b->next->hanshu (a , b->next);
}
void player_skills2_6_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 造成直伤回复50%伤害量血量 position = 2000
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->type_direct_damage && c->sum > 0) unit_hp_recover (a , b->buff.shenfen , c->sum * 0.5 );
}
static void player_skills2_6_cause_damage (struct assemble *a , struct attribute *b , struct skills *c , int goal , float beilv , int direct) { // 2_6 造成伤害 简化代码所用
	struct cause_damage_transfer e;  
	if ( add_cause_damage (a , & e , tiqucanshu (a , b->shenfen , 0) * beilv , 1 , direct , b->shenfen , goal , c->position , 3 , 0 ) ) // 真伤直伤  
	{ 
		int success = 0 ;
		struct buff p5; 
		if ( c->id == 2062 )
		{
			xunzhao_list (& (a->play[ goal ].list) , -14 , 0 , &success) ;
			if (success) e.number *= 1.5 ; // 处于凋亡爆发，倍率*1.5
		} 
		a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
		if ( e.sum > 0 ) add_bedamage ( a , goal , NULL , e.sum , 4 , 0 , 0); // 造成伤害量的凋亡损伤 由20%提升至100% 
		if (c->id == 2062 && e.dead) // 击杀目标
		{
			add_buff_xitong(a, "慈悲愿景加攻" , 10, 1, 4, // 通过time只有1回合，实现只叠层 
			"struct skills", *c, "qingchu", 0, "storeymax", -1, "floati", 1, 0.25);
		}
	}
}
static void player_skills2_6_skjianhua (struct assemble *a , struct attribute *b , struct skills *c) {
	int success = 0 ;
	struct buff p5; 
//	c->inti[0] = 1 ; //标记技能已开启 
	unit_hpmax_percentage (a , b->shenfen , 1); // 回%100血 
	
	add_buff_xitong(a, "回合开始时回血" , 0, 10, 6, 
	"struct skills", *c, "zhengfu", 1, "position", 500, "floati", 1, 0.15 * (c->id % 10), 
	"hanshu_buff", player_skills2_6_huihe_addhp, "assemble", "begin");
	
	add_buff_xitong(a, "造成直伤回复50%伤害量" , 0, 10, 5, 
	"struct skills", *c, "zhengfu", 1, "position", 2000, "hanshu_buff", player_skills2_6_cause, "assemble", "cause");
	
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{ // 全体添加真伤易伤 和 全体一次伤害 
		add_buff_xitong(a, "慈悲愿景的真伤易伤" , 15, 10, 5, 
		"struct skills", *c, "shenfen", j, "qingchu", 0, 
		"inti2", 0x34, "floati0", 0.5 * (c->id % 10));
		player_skills2_6_cause_damage ( a , b , c , j , 5 , 1) ;
	}
	
	struct attribute_huihe *p3 = xunzhao_attribute_huihe ( & (b->end) , c->id , 4800 , &success); 
	if (!success) cuowu(1); 
	else c->inti[1] = p3->buff.storey = a->huihe + 10; // 技能结束时机 
}
void player_skills2_6_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第6个_等级1
	if (!c->inti[0])  // 技能从关闭变成开启 
	{
		c->inti[0] = 1 ; //标记技能已开启 
		player_skills2_6_skjianhua (a , b , c);
	}
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
	{ // 打三 
		int j = diffuse;  
		if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
		{
			int value = 2; 
			if (j == b->goal) value *= 2; // 主目标2倍 
			player_skills2_6_cause_damage ( a , b , c , j , value , 1) ;
		} 
	}
}
void player_skills2_6_huihe_end (struct assemble *a , struct attribute_huihe *b) { // 2_6 的技能结束判定时机 
	if (a->huihe == b->buff.storey)  // 时机 回合数以达到 
	{
		a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[0] = 0; // 刷新技能首次开启 
		a->play[ b->buff.shenfen ].skills[ b->buff.skills ].cd = 99; // 技能进入cd 
	}
	b->next->hanshu (a , b->next);
}
void player_skills2_6_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_6展示  
	if ( !c->cd && c->inti[1] >= a->huihe )
	{
		int i = c->inti[1] - a->huihe ;
		if ( i ) print_all ("技能剩余回合: @d" , i);
		else print_all ("技能将在本回合结束");
	}
}
static void playskills2_6_addsk (struct assemble *a , struct attribute *b , struct skills *c) { // 2_6_addsk
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 0 ; // 技能是否首次开启 
	c->inti[1] = 0 ; // 给展示计算回合数 
	c->showskills = player_skills2_6_showskills ;
	
	add_buff_xitong(a, "技能结束时机", 0, -1, 5,
	"struct skills", *c, "hanshu_buff", player_skills2_6_huihe_end, "storey", -1,  // 技能与回合数比较 的技能结束判定 
	"position", 4800, "assemble", "end");
	
//	struct attribute_huihe *p9 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
//	add_buff (& (p9->buff) , -1 , b->shenfen , 0 , 0 , b->shenfen , c->id , 4800 , c->position);
//	p9->hanshu = player_skills2_6_huihe_end; 
//	p9->buff.storey = -1; // 技能与回合数比较 的技能结束判定 
//	hanshu_attribute_huihe (xunzhao_attribute_huihe (& (b->end) , c->id , p9->buff.position , NULL) , p9); // 技能结束时机 
//	strcpy (p9->buff.name , "技能结束时机");
}
void playskills2_6_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_6_1;
	c->id = 2061; 
	playskills2_6_addsk (a , b , c);
}
void player_skills2_6_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第6个_等级2
	if (!c->inti[0])  // 技能从关闭变成开启 
	{
		int success = 0 ;
		struct buff p5; 
		c->inti[0] = 1 ; //标记技能已开启 
		
		int storey = 0 ;
		for ( int j = 1 ; j < 6 ; j ++ ) if ( !a->play[ j ].die ) storey ++ ;
		add_buff_xitong(a, "慈悲愿景加攻" , 10, 1, 5, "struct skills", *c, "qingchu", 0, "storey", storey, "storeymax", -1, "floati0", 0.25);
		add_buff_xitong(a, "慈悲愿景200%生命上限增加" , 13, 10, 2, "struct skills", *c, "floati0", float(2));
		player_skills2_6_skjianhua (a , b , c);
		int i4 ;
		for ( int j = 0; j < 10 ; j ++ ) // 弹射 
		{
			if ( i4 = rand_tiqu_mubiao (a) ) player_skills2_6_cause_damage ( a , b , c , i4 , 1 , 0) ;
			else break;
		}
		if ( i4 = rand_tiqu_mubiao (a) ) player_skills2_6_cause_damage ( a , b , c , i4 , 2 , 1) ;
	}
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
	{ // 打三 
		int j = diffuse;  
		if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
		{
			int value = 3; 
			if (j == b->goal) value *= 2; // 主目标2倍 
			player_skills2_6_cause_damage ( a , b , c , j , value , 1) ;
		} 
	}
}
void playskills2_6_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_6_2;
	c->id = 2062; 
	playskills2_6_addsk (a , b , c);
}

static void player_skills2_7_cause_damage (struct assemble *a , struct attribute *b , struct skills *c , int goal ) { // 2_7 造成伤害 简化代码所用
	struct cause_damage_transfer e;  
	int success = 0 ;
	struct buff p5; 
	
	float beilv = 2 ; // 倍率 
	int mubiao[6] = { 0 } ; // 统计攻击目标和 
    
	for ( int i = 0 ; i < 5 ; i ++ )
	{
		while ( !a->play[ goal ].die ) // 目标还活着 
		{
			int type_sunshang = bedamage_value_max ( a , goal , NULL ) ;
			
			float i15 = 1 ;
			if ( c->id == 2072 ) // 为二级时，攻击揭露有1.5倍率 
			{
				xunzhao_cause_damage (& (a->play[ goal ].be) , 2072 , 1000 , &success); // 寻找目标是否有揭露 
				if ( success ) i15 = 1.5 ; // 有 
			}
			struct bedamage_transfer b1;
			add_bedamage ( a , goal , &b1 , tiqucanshu (a , b->shenfen , 0) * beilv * i15 , type_sunshang , 0 , 0); // 造成损伤 
			if ( a->play[ goal ].die ) break; // 目标死了直接跳 
			if ( b1.baofa ) // 此次攻击造成爆发，额外造成一次损伤 
			{
				if ( c->id == 2072 && !success ) // !success  如果之前判断了就不用再次判断了 
				{
					xunzhao_cause_damage (& (a->play[ goal ].be) , 2072 , 1000 , &success); // 寻找目标是否有揭露 
					if ( success ) i15 = 1.5 ;
				}
				type_sunshang = bedamage_value_max ( a , goal , NULL ) ;
				add_bedamage ( a , goal , NULL , tiqucanshu (a , b->shenfen , 0) * beilv * i15 , type_sunshang , 0 , 0); // 造成损伤 
				if ( a->play[ goal ].die ) break; // 目标死了直接跳
			}
			if ( c->id == 2072 && !success )
			{
				xunzhao_cause_damage (& (a->play[ goal ].be) , 2072 , 1000 , &success); // 寻找目标是否有揭露
				if ( success ) i15 = 1.5 ;
			}
			if ( type_sunshang != 1 ) 
			{
				xunzhao_list (& (a->play[ goal ].list) , -10 - type_sunshang , 0 , &success) ;
				if ( success ) 
					type_sunshang = bedamage_cd ( a , goal , NULL , NULL ) ; // 目前造成的损伤处于冷却 
			}
			int type = 2 ;
			if ( type_sunshang == 1 ) type = 1 ; // 改为物理伤害 
			add_cause_damage_max ( a , tiqucanshu (a , b->shenfen , 0) * beilv * i15 , 1 , 1 , b->shenfen , goal , c->position , type , 0 ); // 直伤 
			break;
		}
		if ( !mubiao[ goal ]) beilv += 0.25 , mubiao[ goal ] = 1 ; // 攻击未攻击过的倍率增加0.25 
		
		if ( i != 4 ) // !=是省一次提取目标 
		{
			int sum = 0 , sum_i = 0 , i1[5], i2[5]; // sum人头 用于随机范围，i1 存前面的人头，到时候用于随机。 sum_i还没被打的人头 ， i2存前面的人头
		    for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1) // 统计未攻击的数据 给下面选择目标用 
		    {
		    	i1[ sum ] = j , sum ++ ; // 已经快连抄自己的都看不懂了 
		    	if ( !mubiao[ j ]) i2[ sum_i ] = j , sum_i ++ ; // 另外统计未攻击的数据 
			}
		    if (!sum) break; // 没人头了 
		    if ( sum_i ) goal = i2[ rand () % sum_i ]; // 还有未攻击过的 就选你了 有多个未攻击的则再随机  
		    else goal = i1[ rand () % sum ]; // 因为是弹射，所以每次攻击后更换攻击目标 全打过了所以直接全随机 
//		    print_13("@d\n",goal);
		}
	}
}
void player_skills2_7_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第7个_等级1
	int success = 0 ;
	struct buff p5; 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	player_skills2_7_cause_damage ( a , b , c , b->goal ) ;
}
void playskills2_7_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_7_1;
	c->id = 2071; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills2_7_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第7个_等级2
	int success = 0 ;
	struct buff p5; 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	if ( c->inti[0])
	{
		c->inti[0] = 0 ;
		add_buff_xitong(a, "质性揭露100%易伤" , 15, 2, 4, 
		"struct skills", *c, "qingchu", 0, "shenfen" ,b->goal , "floati", 1, float(1));
	}
	xunzhao_cause_damage (& (a->play[ b->goal ].be) , 2072 , 1000 , &success); // 寻找揭露 
	player_skills2_7_cause_damage ( a , b , c , b->goal ) ;
	if ( success ) // 目标处于 质性揭露 额外释放一次技能效果 
	{
		print_all ("彻底疯狂!\n");
		if(!ifdie_hp_mubiao(a, &(b->goal))) return ;// 如果此次追加攻击击杀目标，则切换目标
		player_skills2_7_cause_damage ( a , b , c , b->goal ) ;
	}
}
void playskills2_7_2_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 损伤爆发触发效果 position = 1800
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->baofa) // 爆发
	{
		int success = 0 ;
		if(add_buff_xitong(a, "魔术技巧的受损伤增加50%" , 19, 3, 4, 
		"shenfen", b->buff.shenfen, "struct skills", a->play[b->buff.laiyuan].skills[b->buff.skills], "storeymax", 4, "floati", 1, 0.5) == 1)
		{ // 目标初始有 
			struct bedamage *p2 = xunzhao_bedamage (& (a->play[ b->buff.shenfen ].bedamage) , b->buff.id , 500 , &success); 
			int number = 0 ;
			for ( int i = 1 ; i < 6 ; i ++ ) if ( !a->play[i].die ) number++;
			number = 4 - number ;
			if ( number < 2 ) number = 2 ;
			if ( p2->buff.storey >= number ) // 叠到一定层数 
			{
				add_buff_xitong(a, "质性揭露100%易伤" , 15, 2, 4, 
				"struct skills", *c, "qingchu", 0, "shenfen" ,b->buff.shenfen , "floati", 1, float(1));
			}
		}
	}
}
void playskills2_7_2_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff   i 为敌人进入的位置 
	add_buff_xitong(a, "魔术技巧损伤爆发" , 0, -1, 7, 
	"shenfen", i, "struct skills", a->play[b->buff.laiyuan].skills[b->buff.skills], "position", 1800, "zhengfu", -1, 
	"hanshu_buff", playskills2_7_2_bedamage, "check", 0, "assemble", "bedamage");
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}
void player_skills2_7_2_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_7_2 魔术技巧首回合造成损伤 
	if (b->buff.inti[0]) 
	{
		print_all ("魔术技巧!\n");
		b->buff.inti[0] = 0 ;
		b->buff.time = 1; // 某种方式上实现了自毁
		for ( int j = 1 ; j < 6 ; j ++ )
		add_bedamage ( a , j , NULL , 1000 , b->buff.inti[1], 0 , 0); // 造成损伤 
	}
	b->next->hanshu (a , b->next);
}
void playskills2_7_2_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示敌人是否有质性揭露
	int success = 0 ;
	xunzhao_cause_damage (& (a->play[ i ].be) , 2072 , 1000 , &success); 
	if ( success ) print_13("处于质性揭露中 ");
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , i);
}
void playskills2_7_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_7_2;
	c->id = 2072; 
	c->inti[0] = 1 ;
	play_skill_name ( c->id , c->skillsname ) ;
	
	add_buff_xitong(a, "魔术技巧的初始添加Buff" , 0, -1, 4, 
	"struct skills", *c, "hanshu_buff", playskills2_7_2_beginbeaddbuff, "check", 0, "assemble", "assemble_beginbeaddbuff");
	
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1) // 敌人初始添加 魔术技巧损伤爆发
	{ 
		add_buff_xitong(a, "魔术技巧损伤爆发" , 0, -1, 7, 
		"shenfen", j, "struct skills", *c, "position", 1800, "zhengfu", -1, 
		"hanshu_buff", playskills2_7_2_bedamage, "check", 0, "assemble", "bedamage");
	}
	
	int leixing;
	switch (c->position) 
	{
    	case 0: leixing = 3 ; break; // 撕裂 
    	case 1: leixing = 0 ; break; // 神经 
    	case 2: leixing = 1 ; break; // 侵蚀 
    	case 3: leixing = 4 ; break; // 凋亡 
    	case 4: leixing = 2 ; break; // 灼燃 
    }
	add_buff_xitong(a, "首回合魔术技巧造成损伤" , 0, -1, 7, 
	"struct skills", *c, "zhengfu", 1, "inti", 2, 1, leixing, "position", 100, 
	"hanshu_buff", player_skills2_7_2_attribute_huihe, "check", 0, "assemble", "begin"); //  玩家首回合开始时触发一次追加攻击
	
	add_buff_xitong(a, "质性揭露展示" , 0, -1, 5, // 质敌人性揭露展示
	"struct skills", *c, "hanshu_buff", playskills2_7_2_showenemy, "position", 1000, "check", 0, "assemble", "showenemy");
}


void player_skills2_8_2_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_8_2 position = 1000
	if ( c->type_direct_damage ) c->number += tiqucanshu (a , b->buff.laiyuan , 0) * b->buff.storey * 0.5 ; 
	b->next->hanshu (a , b->next , c); 
}
static void player_skills2_8_cause_damage (struct assemble *a , struct attribute *b , struct skills *c , int goal , int i ) { // 2_8 造成伤害 简化代码所用
	if ( c->id == 2081 )
	{
		struct cause_damage_transfer e; 
		if ( add_cause_damage (a, &e, tiqucanshu (a , b->shenfen , 0) * 4.25, 1, 1, b->shenfen, goal, c->position, 1, 0))
		{
			a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
			if (a->play[goal].die || e.dead)
			{
				print_all ("@s进入额外回合\n",b->name);
				b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	//			a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
			}
		}
	}
	else
	{
		int success = 0 ;
//		struct buff p5; 
		float beilv = 8.5 ; // 倍率 
		if ( i == 2 ) beilv = 4.4 ;
		struct cause_damage_transfer e; 
		if ( add_cause_damage (a, &e, tiqucanshu (a , b->shenfen , 0) * beilv, 1, 1, b->shenfen, goal, c->position, 1, 0))
		{
			a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
			struct cause_damage *p2 = xunzhao_cause_damage(& (a->play[ b->shenfen ].cause) , c->id , 2000 , & success ) ; 
			if (a->play[goal].die || e.dead)
			{
				if (success) // 如果已经有增伤 
				{
					p2->buff.storey ++ ;
					if ( p2->buff.time < 3 ) p2->buff.time ++ ;
				}
				else 
					add_buff_xitong(a, "乱蝶的50%增伤" , 14, 1, 4, 
					"struct skills", *c, "qingchu", 0, "storeymax", -1, "floati", 1, 0.5);
					
				print_all ("@s进入额外回合\n",b->name);
				b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
				c->hanshu(a, b, c); // 进入额外回合后再次释放此技能 
			}
			else if ( success )
			{
				add_buff_xitong(a, "受到的直伤增加玩家50%攻击力" , 26, 3, 8,
				"struct skills", *c, "hanshu_buff", player_skills2_8_2_be, "shenfen", goal, 
				"zhengfu", -1, "qingchu", 1, "storeymax", 6, "position", 1000, "assemble", "be");
			}
		}
	}
}
void player_skills2_8_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第8个_等级1
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	player_skills2_8_cause_damage ( a , b , c , b->goal , 1 ) ;
}
void playskills2_8_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_8_1;
	c->id = 2081; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills2_8_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第8个_等级2
	int success = 0 ;
	struct buff p5; 
	xunzhao_cause_damage(& (b->cause) , c->id , 2000 , & success );
	if ( success )
	{
		print_all ("早点给你给个痛快。\n");
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		player_skills2_8_cause_damage ( a , b , c , b->goal , 2 ) ; // 4.4
		print_all ("这就让你解脱\n");
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		print_all ("随蝴蝶一起消散吧，旧日的幻影!\n");
		player_skills2_8_cause_damage ( a , b , c , b->goal , 1 ) ; // 8.5
	}
	else 
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		player_skills2_8_cause_damage ( a , b , c , b->goal , 1 ) ;
	}
}
void player_skills2_8_2_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_8_2 额外回合获得增伤
	int success = 0 ;
	struct cause_damage *p2 = xunzhao_cause_damage(& (a->play[ b->buff.shenfen ].cause) , b->buff.id , 2000 , & success ) ; 
	if (success) 
	{
		p2->buff.storey ++ ;
		if ( p2->buff.time < 3 ) p2->buff.time ++ ;
	}
	else 
		add_buff_xitong(a, "乱蝶的50%增伤" , 14, 1, 4, 
		"struct skills", a->play[ b->buff.shenfen ].skills[b->buff.skills], "qingchu", 0, "storeymax", -1, "floati", 1, 0.5);
	b->next->hanshu (a , b->next); // a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti
}
void player_skills2_8_2_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_7_2展示  
	int success = 0 ;
	struct cause_damage *p2 = xunzhao_cause_damage(& (b->cause) , c->id , 2000 , & success );
	if ( success ) print_all ("增伤持续时间: @d", p2->buff.time);
}
void playskills2_8_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_8_2;
	c->id = 2082; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills2_8_2_showskills ;
	
	add_buff_xitong(a, "进入额外回合获得增伤" , 0, -1, 5, 
	"struct skills", *c, "hanshu_buff", player_skills2_8_2_attribute_huihe, "position", 1000, "check", 0, "assemble", "additional");
}
// 在做完希尔的之后设计头三个三级技能，随后再开始继续设计下面的二级技能 

void player_skills2_9_2 (struct assemble *a , struct attribute *b , struct skills *c) ;
static void player_skills2_9_zibao (struct assemble *a , struct attribute *b , struct skills *c) { // 2_9自爆 
	print_all ("愿 死亡 捍卫你我\n"); 
	if( c->id == 2092 )
	{
		float value = c->floati[1];
		for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 生命值上限百分比法术 
				add_cause_damage_max (a , value * 2 , 1 , 0 , b->shenfen , j , c->position , 2 , 0); 
		c->floati[1] = value * 0.3; // 返回30%存储量 
	}
	for ( int i = 0 ; i < 6 + c->inti[1]; i ++ )
	{
		int goal = rand_tiqu_mubiao ( a ) ;
		if ( !goal ) break;
		struct cause_damage_transfer p ; 
		add_cause_damage (a , &p , tiqucanshu (a , b->shenfen , 3) *  ( 0.25 + c->inti[2] * 0.25 ) , 1 , 1 , b->shenfen , goal , c->position , 2 , 0); 
		p.fakang -= c->inti[2] * 15;
		b->cause.hanshu (a , & (b->cause) , & p);
	}
	c->floati[0] = 0, c->inti[0] = 0; // 标志死龙结束
	
	if ( c->id == 2092 ) // 二级技能 
	{
		unit_hpmax_percentage (a , b->shenfen , 0.25);  // 回25%血 
		if ( c->inti[1] < 3 ) c->inti[1] ++ ; // 统计自爆次数 
	}
	c->inti[2] = 0; // 清除累计攻击次数 
}
static int player_skills2_9_chooseskills (struct assemble *a , struct attribute *b , struct skills *c) { // 2_9技能选择 返回选择 
	while(1)
	{
		int max = 2;
		int i_length[ max ] = { 0 } , i_width[ max ] = { 0 } , i_succes[ max ] = { 0 } , weiji = -2 ;
		char skillsname[][9] = {"群体攻击", "中止攻击"}; 
		while  ( 1 )
		{
			int shibai = 0 ;
			weiji ++ ; // 最多循环两次 
			if ( weiji > 0 ) 
			{
				print_all ("警告，屏幕长度不够！");
				cuowu(10);
			}
			int i1 = length_now , i2 = width_now ; // 记录数据 
			a->showenemy.hanshu (a , & (a->showenemy) , 1); // 打印敌人数据 
			for ( int j = 0 ; j < max ; j ++ ) 
			{
				i_length[ j ] = length_now ;
				i_width[ j ] = width_now ;
				print_all("    @d: @s\n", j + 1 , skillsname[j]);
				if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
				{
					produce_big_broder_1 ();
					shibai = 1 ;
					break ;
				}
			}
			if ( shibai ) continue ;
			print_13("死龙血量: @f% ",c->floati[0] * 100);
			if(c->id == 2092)
			if( c->inti[1] < 3 ) 
			{
				print_13("累计自爆次数: @d ",c->inti[1]);
			}
			else print_13("累计自爆次数达到3 ");
			if(c->inti[2] < 2) print_13("此次累计攻击次数: @d\n",c->inti[2]);
			else print_13("此次累计攻击次数达到两次\n");
			print_all("选择功能(通过ws上下移动)，输入换行进行确定\n");
			if ( length_now < i1 ) // 检测到下一页 
			{
				produce_big_broder_1 ();
			}
			else break ;
		}
		int now = 0 ;
		while (1) 
		{
			char charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
			if ( charp1 == 'w' ) // 往上 
			{
				for ( int i = now - 1 ; i >= 0 ; i -- ) 
				{
					now = i ;
					break ;
				} 
			}
			else if ( charp1 == 's' ) // 往下 
			{
				for ( int i = now + 1 ; i < max ; i ++ ) 
				{
					now = i ;
					break ;
				} 
			}
			else if ( charp1 == 't' ) // 进入菜单 
			{ 
				// 进入菜单
				menu_from_fight ( a ) ; 
				break ;
			}
			else if ( charp1 == 13 ) // 换行
			{
				gotoxy ( width_begin , length_now ) ;
				return now ;
			}
		}
	}
}
static void player_skills2_9_xinrui(struct assemble *a , struct attribute *b , struct skills *c, float hp){ // 将hp转血池或护盾 
	float i = hp / b->value[3];
	if ( i > 1 ) i = 1;
	c->floati[0] += i ;
	if(c->floati[0] > 6) c->floati[0] = 6;
	if( !c->inti[0] && c->floati[0] >= 2)
	{
		c->inti[0] = 1; 
		if(a->huihe != c->inti[3]) c->inti[3] = a->huihe, c->cd = 0;
		print_all ("拥抱 新生 吧\n");
	}
}
void player_skills2_9_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_9 position = 3500 受伤时防护叠加新蕊
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
	float *f = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati;
	if (i[0] && c->sum > 0) // 有死龙 
	{
		if ( a->play[b->buff.shenfen].hp < 0.1 || c->sum > a->play[b->buff.shenfen].hp * tiqucanshu (a , b->buff.shenfen , 3)) // 血量低于10%或伤害量大于剩余血量 
		if (check_goal (a , c->target_damage , c->source_damage)) // 检测选择目标是否正确 
		if( c->sum < tiqucanshu (a , b->buff.shenfen , 3) * f[0] / 2 ) // 伤害量低于死龙血量 
		{  
			f[0] -= c->sum / tiqucanshu (a , b->buff.shenfen , 3) * 2;
			print_all("死龙格挡了 @f 伤害\n" , c->sum);
			c->sum = 0; 
		}
		else 
		{
			float p = tiqucanshu (a , b->buff.shenfen , 3) * f[0] / 2;
			c->sum -= p;
			print_all("死龙格挡了 @f 伤害\n" , p);
			f[0] = 0;
			player_skills2_9_zibao (a , &(a->play[ b->buff.laiyuan ]) , &(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ])); // 自爆 
		}
	}
	
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if ( !c->dead && c->sum > 0 ) // 没死且有造成伤害 
	{
//		float i = tiqucanshu ( a , b->buff.shenfen , 3) ;
//		if ( c->sum > i * b->buff.floati[0]) c->sum = i * b->buff.floati[0];
		player_skills2_9_xinrui(a , &(a->play[ b->buff.shenfen ]) , &(a->play[ b->buff.shenfen ].skills[ b->buff.skills ]), c->sum); // 叠加伤害量的 
		
	}
	if ( b->buff.id == 2092 && !c->dead && ( c->type_direct_damage || c->type_damage == 4 ) ) // 受直伤或流失时回5%血 等级二限定 
	{
		unit_hpmax_percentage (a , b->buff.shenfen , 0.05);  // 回5%血 
	}
}
void player_skills2_9_addhp (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 2_9 position = 1750 受治疗时叠加新蕊
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->sum > 0 && !a->play[ b->buff.shenfen ].die) 
		player_skills2_9_xinrui(a , &(a->play[ b->buff.shenfen ]) , &(a->play[ b->buff.shenfen ].skills[ b->buff.skills ]), 
		c->sum * 0.25 * ( 1 + ( a->play[b->buff.shenfen].hp < 1 )));
}
void player_skills2_9_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_9展示 
	if( c->inti[0] ) // 有死龙 
	{
		print_13("死龙血量: @f% ",c->floati[0] * 100);
		if(c->id == 2092)
		if( c->inti[1] < 3 ) 
		{
			print_13("累计自爆次数: @d ",c->inti[1]);
		}
		else print_13("累计自爆次数达到3 ");
		if(c->inti[2])
		if(c->inti[2] < 2) print_13("此次累计攻击次数: @d ",c->inti[2]);
		else print_13("此次累计攻击次数达到两次 ");
	}
	else // 无死龙 
	{
		print_13("血池累计: (@f% / 200%) ",c->floati[0] * 100);
	}
}
static void playskills2_9_addsk (struct assemble *a , struct attribute *b , struct skills *c) {
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills2_9_showskills ;
	c->inti[0] = 0; // 初始有死龙 
	c->inti[1] = 0; // 累计自爆次数 
	c->inti[2] = 0; // 当此死龙攻击次数 
	c->inti[3] = -1; // 刷新cd效果 
	c->floati[0] = 0; // 死龙生命值百分比 或 累计损失生命值百分比 
	c->floati[1] = 0; // 累计治疗量 
	
	add_buff_xitong(a, "受伤时叠加新蕊与回血" , 0, -1, 6, 
	"struct skills", *c, "position", 3500, "zhengfu", 1, 
	"hanshu_buff", player_skills2_9_be, "check", 0, "assemble", "be");
	
	add_buff_xitong(a, "受治疗时叠加新蕊" , 0, -1, 6, 
	"struct skills", *c, "position", 1750, "zhengfu", 1, 
	"hanshu_buff", player_skills2_9_addhp, "check", 0, "assemble", "treatment");
	
}
void playskills2_9_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_9_2;
	c->id = 2091; 
	playskills2_9_addsk (a , b , c);
}
void player_skills2_9_2_cause_fakang (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_9_2无视法抗 
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]&& c->type_damage == 2 ) c->fakang -= 20 ;
	b->next->hanshu (a , b->next , c);
}
void player_skills2_9_2_revive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_9 position = 5500 复活
	if ( c->dead && b->buff.inti[0]) 
	{
		b->buff.inti[0] = 0;
		print_all ("月茧之庇\n"); 
		a->play[b->buff.shenfen].hp = 0.01;
		a->play[b->buff.shenfen].die = 0;
		c->dead = 0;
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		float *f = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati;
		i[0] = 1;
		f[0] = 2.00;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void player_skills2_9_2_treatment(struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 2_9 position = 500 受治疗提升 
	if( a->play[b->buff.shenfen].hp > 0 ) c->magnification_ride += ( 1 - a->play[b->buff.shenfen].hp ) * 2;
	b->next->hanshu (a , b->next , c);
}
void player_skills2_9_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第9个_等级2
	if ( c->inti[0])
	{
		float i = 0;
		if(c->id == 2092)
		{
			if(rand() % 2)print_all ("返归尘土\n");
			else print_all ("暗幕，同行\n");
			if( b->hp > 0.025 ) i = b->hp * 0.6;
			else if( b->hp > 0.01 ) i = b->hp - 0.01;
			if (i)
			{
				player_skills2_9_xinrui(a, b, c, i);
				add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * i , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身血量 
			}
			for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 生命值上限百分比法术 
				add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) *  ( 0.5 + c->floati[0] * 0.25 ) , 1 , 1 , b->shenfen , j , c->position , 2 , 0); 
			unit_hpmax_percentage (a , b->shenfen , 0.2);  // 回20%血 
		}
		
		int zibao = 0;
		while( 1 )
		{
			int choose = 0;
			if( (c->inti[2] < 2 || c->floati[0] > 0) && !zibao ) choose = player_skills2_9_chooseskills(a,b,c);
			if( choose ) // 中止攻击 
			{
				for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 生命值上限百分比法术 
				add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) *  0.5 , 1 , 1 , b->shenfen , j , c->position , 2 , 0); 
				break;
			}
			else if ( zibao ) // 自爆 
			{
				player_skills2_9_zibao (a , b , c); // 自爆 
				break;
			}
			else 
			{
				if ( c->inti[2] < 2 && c->id == 2092 ) i = 1; // 前两次不消耗生命值 
				else if(c->floati[0] > 0 && !zibao ) 
				{
					if( c->floati[0] >= 1 ) i = 1, c->floati[0] -= 1; // 消耗100%死龙血量 
					else i = c->floati[0], c->floati[0] = 0; // 消耗剩余所有死龙血量 
					if(c->floati[0] <= 0) zibao = 1; // 曾经由于刚好为1，导致f0 == 0,导致死循环死龙一直喷 
				}
				if(c->inti[2] < 2) c->inti[2]++;
				for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 生命值上限百分比法术 
				{
					struct cause_damage_transfer p ; 
					add_cause_damage (a , &p , tiqucanshu (a , b->shenfen , 3) *  ( 0.5 + c->inti[2] * 0.25 ) * i , 1 , 0 , b->shenfen , j , c->position , 2 , 0); 
					p.fakang -= c->inti[2] * 15;
					b->cause.hanshu (a , & (b->cause) , & p);
				}
				if (!zibao && !live_enemy_number(a)) // 群体攻击击杀所有敌人时
				{
					unit_hpmax_percentage (a , b->shenfen , 0.2);  // 回20%血 
					return;
				}
			}
		}
	}
	else
	{
		c->cd = 1;
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		print_all ("就此凋零\n");
		
		float i ;
		if( b->hp > 0.0167 ) i = b->hp * 0.4;
		else if( b->hp > 0.01 ) i = b->hp - 0.01;
		if(i)
		{
			player_skills2_9_xinrui(a, b, c, i);
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * i , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身血量 
		}
		for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 生命值上限百分比法术 
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.5 * ( 1 + (j == b->goal) ) , 1 , 1 , b->shenfen , j , c->position , 2 , 0); 
		if( i >= 0.4 ) // 消耗有40%最大血量获得额外回合 
		{
			print_all ("@s进入额外回合\n",b->name);
			b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//			a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
		}
	}
}
void player_skills2_9_2_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_9_2 增伤 position=2000
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] ) // 有死龙 
		c->add_damage += 0.3 * a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1] ; // 增伤 
	b->next->hanshu (a , b->next , c);
}
void playskills2_9_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_9_2;
	c->id = 2092; 
	playskills2_9_addsk (a , b , c);
//	play_skill_name ( c->id , c->skillsname ) ;
//	c->showskills = player_skills2_9_showskills ;
	c->inti[0] = 1; // 初始有死龙 
//	c->inti[1] = 0; // 累计自爆次数 
//	c->inti[2] = 0; // 当此死龙攻击次数 
	c->floati[0] = 2.00; // 死龙生命值百分比 或 累计损失生命值百分比 
//	c->floati[1] = 0; // 累计治疗量 
	
	add_buff_xitong(a, "新蕊受治疗提升" , 21, -1, 4, 
	"struct skills", *c, "qingchu", 0, "hanshu_buff", player_skills2_9_2_treatment, "check", 0); // 玻吕刻斯 名字不好听，用 新蕊 替代 
	
	add_buff_xitong(a, "死龙期间无视20法抗" , 25, -1, 6, 
	"struct skills", *c, "position", 3000, "qingchu", 0, 
	"hanshu_buff", player_skills2_9_2_cause_fakang, "check", 0, "assemble", "cause"); 
	
	add_buff_xitong(a, "生命上限增加50%" , 13, -1, 5, 
	"struct skills", *c, "zhengfu", 1, "qingchu", 0, "check", 0, "floati", 1, 0.5);
	
	add_buff_xitong(a, "死龙期间50%增伤" , 14, -1, 4, 
	"struct skills", *c, "qingchu", 0, "hanshu_buff", player_skills2_9_2_cause, "check", 0); 
	
	add_buff_xitong(a, "月茧之庇" , 0, -1, 7, 
	"struct skills", *c, "position", 5500, "zhengfu", 1, "inti0", 1, // inti[0] = 1; // 复活一次 
	"hanshu_buff", player_skills2_9_2_revive, "check", 0, "assemble", "be"); 
	//玻吕刻斯 
}

void player_skills2_10_2 (struct assemble *a , struct attribute *b , struct skills *c) ;
void player_skills2_10_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_10 position = 900后 受伤叠加忆质 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if ( !c->dead && c->sum > 0 ) 
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		i[0] += 3;
		if( i[1] && i[0] >= 16 )
		{
			clear_kongzhi_debuff(a, b->buff.shenfen); // 清除楚负面效果 
			if (kongzhipandaun (a , b->buff.shenfen) == -1) return; // 受控制时跳过 由于后函数，所以可以直接跳 
			int value = i[0]; // 记录层数 
			i[0] = 0; // 层数清0 
			i[1]--; // 者按之谜层数消耗 
			if( b->buff.id == 2102 ) i[2] += value; // 统计消耗层数 
			print_all ("今夜与我同行\n");
			if(  a->play[ b->buff.laiyuan ].hp > 0.1 ) 
			{
				add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 3) * (a->play[ b->buff.laiyuan ].hp - 0.1) , 
				1 , 0 , -1 , b->buff.shenfen , -1 , 4 , 0) ; // 流失自身血量 
			}
			unit_hpmax_percentage (a , b->buff.shenfen , value * 0.01 * ( 7 - i[1] ));   // 回血 
			if (b->buff.id == 2102)
				add_buff_xitong(a, "长夜月的增伤" , 14, 2, 4, 
				"struct skills", *c, "storeymax", 2, "mark", 1, "floati", 1, 0.5);
			a->play[ b->buff.laiyuan ].choosegoal.hanshu (a , & (a->play[ b->buff.laiyuan ].choosegoal)); // 选择目标  
			if (check_goal (a , a->play[ b->buff.laiyuan ].goal , a->play[ b->buff.laiyuan ].shenfen))  // 检测选择目标是否正确
			{
				for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) 
				{
					add_cause_damage_max (a , tiqucanshu (a , a->play[ b->buff.laiyuan ].shenfen , 3) 
					* ( 0.5 + value * 0.05 * ( 1 + ( j == a->play[ b->buff.laiyuan ].goal ) * 0.5 ) ) * ( 1 - 0.5 * ( b->buff.id == 2101 ) )  , 
					1 , 1 , b->buff.shenfen , j , b->buff.skills , 2 , 0);
					if (a->play[ b->buff.laiyuan ].goal == j) ifdie_rand_mubiao (a , &(a->play[ b->buff.laiyuan ].goal) ); // 如果击杀选择目标，则切换目标
				}
			}
		}
	}
}
void player_skills2_10_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_10 position = 2000 造成直伤后流失血量 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if(c->type_direct_damage) // 造成直伤 
	{
		if(a->play[ b->buff.laiyuan ].hp > 0.1)
		add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 3) * 0.01 , 1 , 0 , -1 , b->buff.shenfen , -1 , 4 , 0) ; // 流失自身血量 
	}
}
void player_skills2_10_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_10展示 
	print_13("忆质层数：(@d / 16) 至暗之谜层数: @d ",c->inti[0] ,c->inti[1]);
}
//void player_skills2_10_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第10个_等级1
//	int jishu = c->inti[1] ;
//	c->inti[1] = 0;
//	c->inti[0] += 16; // 增加忆质 
//	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) 
//	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.5 , 1 , 1 , b->shenfen , j , c->position , 2 , 0);//造成法术直伤生命值上限 
//	if(jishu) 
//	for ( int j = 0 ; j < 4 * jishu ; j ++ ) // 造成弹射直伤 
//	{
//		int goal = rand_tiqu_mubiao ( a ) ;
//		if ( !goal ) break;
//		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.325 , 1 , 1 , b->shenfen , goal , c->position , 2 , 0);//造成法术直伤生命值上限 
//	}
//	c->inti[1] += c->inti[0] / 16 ; // 至暗之迷 
//	if(c->inti[1] > 4) c->inti[1] = 4;
//	c->cd = 1;
//	print_all ("@s进入额外回合\n",b->name);
//	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
////	a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
//}
static void playskills2_10_addsk (struct assemble *a , struct attribute *b , struct skills *c) {
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[2] = 0; // 统计消耗层数 
	c->showskills = player_skills2_10_showskills ;
	
	add_buff_xitong(a, "受伤叠加忆质" , 0, -1, 6, 
	"struct skills", *c, "position", 900, "zhengfu", 1, 
	"hanshu_buff", player_skills2_10_be, "check", 0, "assemble", "be");
	
	add_buff_xitong(a, "造成直伤流失血量" , 0, -1, 7, 
	"struct skills", *c, "position", 2000, "zhengfu", 1, "mark", 2, 
	"hanshu_buff", player_skills2_10_cause, "check", 0, "assemble", "cause");
}
void playskills2_10_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_10_2;
//	strcpy (c->skillsname , "普攻攻击");
	c->id = 2101; 
	c->inti[0] = 0; // 忆质初始0层 
	c->inti[1] = 0; // 初始0层 
	playskills2_10_addsk (a , b , c);
}
void player_skills2_10_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第10个_等级2
	int jishu = c->inti[1] ;
	c->inti[1] = 0;
	c->inti[0] += 16 + c->inti[2] * 0.3 * (c->id == 2102); // 增加忆质 
	c->inti[2] = 0; // 累计层数清0 
	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * ( 1 - 0.5 * (c->id != 2102) ) , 1 , 1 , b->shenfen , j , c->position , 2 , 0);//造成法术直伤生命值上限 
	if(jishu) 
	for ( int j = 0 ; j < 4 * jishu ; j ++ ) // 造成弹射直伤 
	{
		int goal = rand_tiqu_mubiao ( a ) ;
		if ( !goal ) break;
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.75 * ( 1 - 0.5 * (c->id != 2102) ) , 1 , 1 , b->shenfen , goal , c->position , 2 , 0);//造成法术直伤生命值上限 
	}
	c->inti[1] += c->inti[0] / 16 ; // 至暗之迷 
	if(c->inti[1] > 4) c->inti[1] = 4;
	c->cd = 1;
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//	a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
}
void playskills2_10_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_10_2;
//	strcpy (c->skillsname , "普攻攻击");
	c->id = 2102; 
	c->inti[0] = 16; // 忆质初始16层 
	c->inti[1] = 2; // 初始2层 
	playskills2_10_addsk (a , b , c);

	add_buff_xitong(a, "生命上限增加50%" , 13, -1, 5, 
	"struct skills", *c, "zhengfu", 1, "qingchu", 0, "check", 0, "floati", 1, 0.5);
}

void player_skills2_11_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c);
static float player_skills2_11_2_cundangjiance (struct assemble *a, float *p1, int *p2, int j, int skills){ // 存档检测 
	if(a->play[j].die || a->play[j].hp <= 0) return 0;
	int success = 0 ;
	xunzhao_cause_damage (& (a->play[ j ].be) , skills , 900 , &success ); // skills 这里图省事不是赋值技能位置，而是直接赋值技能id 
	if(!success) p2[0]++; // 记录人数 
	return !success;
}
void player_skills2_11_2_be_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 受直伤加数值  position = 1000
	if ( c->type_direct_damage && b->buff.storey ) // 直伤且有层数 
	{
		c->number += tiqucanshu (a , b->buff.laiyuan , 0) * 2 ; 
		b->buff.storey -- ;
		if(!b->buff.storey) b->buff.time = 1; // 没有层数时持续时间改为1 
	}
	b->next->hanshu (a , b->next , c);
}
static void player_skills2_11_addcundang (struct assemble *a , struct attribute *b , struct skills *c , int goal) { // 对一个目标添加存档 
	if(a->play[goal].hp < 0) goal = -1;
	if( goal == -1 ) // 表示优先向一个没有存档的单位添加  改变选择目标 
	{
		if(live_enemy_number(a) == 1) return;
		float p1[6]; // 0表示有或死亡，1表示没有该 buff 
		int p2[6] = {0};
		enemy_condition_sort(a, p1, p2, c->id, player_skills2_11_2_cundangjiance);
		if(!p1[p2[1]]) goal = rand_tiqu_mubiao (a); // 最大值为0，代表全都有 
		else goal = p2[rand() % p2[0] + 1];
	}
	if ( !goal ) return;
	if(a->play[goal].hp > 0 && add_buff_xitong(a, "39式步枪的存档" , 0, -1, 7, 
	"struct skills", *c, "shenfen", goal, "zhengfu", -1, "position", 900, 
	"hanshu_buff", player_skills2_11_be, "inti", 1, 1, "assemble", "be") == 1)
	{ // 对已经有存档再次添加存档时 
		int success = 0 ;
		struct cause_damage *p2 = xunzhao_cause_damage (& (a->play[ goal ].be) , c->id , 900 , & success ); 
		if(success) p2->buff.inti[0] = 1; // 重置斩杀次数 
		if(c->id == 2112) // 额外添加debuff 
		{
			add_buff_xitong(a, "受到的直伤增加" , 26, -1, 10,
			"struct skills", *c, "hanshu_buff", player_skills2_11_2_be_cause, "mark", 2, "storey", 4, "shenfen", goal,  
			"qingchu", 0, "zhengfu", -1, "storeymax", -1, "position", 1000, "assemble", "be");
		}
	}
	if(c->id == 2112) // 等级2添加存档时会额外添加50%易伤 
		add_buff_xitong(a, "39式步枪的50%易伤" , 15, 3, 4, "struct skills", *c, "shenfen" ,goal , "mark", 1, "floati", 1, 0.5);
}
void player_skills2_11_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_11 position = 900后 存档，斩杀 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if(b->buff.inti[0] && (a->play[ b->buff.shenfen ].hp <= (0.2 + 0.1 * a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] * (b->buff.id == 2112)))) 
	// 伤害目标血量低于20% + 0.1 * a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] * (b->buff.id == 2112) 额外斩杀线为等级二效果 
	{
		b->buff.inti[0] = 0; // 每个buff只能触发一次斩杀 
		struct buff p5; 
		int success = 0 ;
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] ++; // 统计斩杀次数 以此影响攻击力加成和等级二的增伤加成 
		add_buff_xitong(a, "39式步枪50%攻击力提升" , 10, -1, 4, 
		"buff", b->buff, "qingchu", 0, "floati0", 0.5, "storeymax", -1);
		add_buff_xitong(a, "39式步枪50%增伤" , 14, -1, 4, 
		"buff", b->buff, "qingchu", 0, "floati0", 0.5, "storeymax", -1);
		if(a->play[ b->buff.shenfen ].hp > 0) // 目标血量大于0 
			add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 3) , 1 , 0 , b->buff.laiyuan , b->buff.shenfen , b->buff.skills , 3 , 0); // 触发伤害 
		else if(b->buff.id == 2112) // 目标血量小于0且 等级2 。不触发伤害
			player_skills2_11_addcundang (a , &(a->play[ b->buff.laiyuan ]) , &(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ]) , -1); 
		player_skills2_11_addcundang (a , &(a->play[ b->buff.laiyuan ]) , &(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ]) , -1); 
	}
}
void player_skills2_11_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 2_11 攻击力增加 
	c->magnification_ride += 0.5 * a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]; // 层数来源于技能参数 
	b->next->hanshu (a , b->next , c); 
}
void player_skills2_11_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第11个_等级1
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	player_skills2_11_addcundang (a , b , c , b->goal) ; // 添加存档 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3 , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 300%攻击力物理直伤
}
void player_skills2_11_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_11展示 
	print_13("斩杀次数: @d ",c->inti[0]);
	if(c->id == 2112 ) 
	{
		if(c->inti[0] < 7) print_13("斩杀线: @d% ",(c->inti[0] + 2) * 10);
		else print_13("斩杀线已达到最高：90% ");
	}
}
void playskills2_11_showenemy (struct assemble *a , struct showenemy *b , int i) { // 斩杀线展示 
	if(b->buff.id == 2112)
	{
		int *i1 = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		if(a->play[ i ].hp <= (0.2 + 0.1 * i1[0]))
		if(i1[0] < 7) print_13("已达到@d%斩杀线 " , (i1[0] + 2) * 10);
		else print_13("已达到最高90%斩杀线 ");
	}
	else if(a->play[ i ].hp <= 0.2) print_13("已达到20%斩杀线 ");
	b->next->hanshu (a , b->next , i);
}
static void playskills2_11_addsk (struct assemble *a , struct attribute *b , struct skills *c) {
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 0; // 累计斩杀次数 
	c->showskills = player_skills2_11_showskills ;
	
//	add_buff_xitong(a, "39式步枪50%攻击力提升" , 10, -1, 5, 
//	"struct skills", *c, "zhengfu", 1, "qingchu", 0, "hanshu_buff", player_skills2_11_parametersum, "check", 0);
	add_buff_xitong(a, "39式步枪50%攻击力提升" , 10, -1, 6, 
	"struct skills", *c, "qingchu", 0, "floati", 1, 0.5, "storey", 0, "storeymax", -1, "check", 0);
	
	add_buff_xitong(a, "39式步枪斩杀线展示" , 0, -1, 5, 
	"struct skills", *c, "position", 1000, "hanshu_buff", playskills2_11_showenemy, "check", 0, "assemble", "showenemy");
}
void playskills2_11_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_11_1;
	c->id = 2111; 
	playskills2_11_addsk (a , b , c);
}
void player_skills2_11_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第11个_等级2
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	player_skills2_11_addcundang (a , b , c , b->goal) ; // 添加存档 
	
	add_buff_xitong(a, "39式步枪100%减防" , 11, 1, 3, 
	"struct skills", *c, "shenfen", b->goal, "floati", 1, float(-1));
	
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * (6 + c->inti[0]) , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 600%攻击力物理直伤
//print_all ("@s进入额外回合\n",b->name);
//a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
}
void player_skills2_11_2_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 增伤 position = 2000
	c->add_damage += 0.5 * a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]; // 层数来源于技能参数 
	b->next->hanshu (a , b->next , c);
}
void player_skills2_11_2_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 玩家回合开始添加
	if (b->buff.inti[0]) 
	{
		b->buff.inti[0] = 0;
		b->buff.time = 1; // 某种方式上实现了自毁
		player_skills2_11_addcundang(a, &(a->play[b->buff.laiyuan]) , &(a->play[b->buff.laiyuan].skills[b->buff.skills]) , -1);
	}
	b->next->hanshu (a , b->next);
}
void playskills2_11_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_11_2;
	c->id = 2112; 
	playskills2_11_addsk (a , b , c);
	
//	add_buff_xitong(a, "39式步枪50%增伤" , 14, -1, 4, 
//	"struct skills", *c, "qingchu", 0, "check", 0, "hanshu_buff", player_skills2_11_2_cause_damage);
	add_buff_xitong(a, "39式步枪50%增伤" , 14, -1, 6, 
	"struct skills", *c, "qingchu", 0, "check", 0, "storey", 0, "floati", 1, 0.5, "storeymax", -1);
	
	add_buff_xitong(a, "玩家首回合开始添加存档" , 0, -1, 6, 
	"struct skills", *c, "position", 70, "check", 0, 
	"hanshu_buff", player_skills2_11_2_attribute_huihe, "inti", 1, 1, "assemble", "begin");
}

void player_skills2_12_2 (struct assemble *a , struct attribute *b , struct skills *c) ; 
void playskills2_12_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_12 伤害检测 position = 500
	if (c->type_direct_damage == 1) // 受到直伤 
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] ++ ;
	
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	
	if ( (c->sum > 0) && ( (c->type_damage == 1) || (c->type_damage == 2) ) ) // 有受到伤害 且为物理或法术伤害 
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati[0] += c->sum; // 统计伤害量 
}
void playskills2_12_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff   i 为敌人进入的位置 
	add_buff_xitong(a, "提宝的伤害检测" , 0, -1, 6, 
	"struct skills", a->play[b->buff.shenfen].skills[b->buff.skills], "position", 500, "check", 0, "shenfen", i, 
	"hanshu_buff", playskills2_12_cause_damage, "assemble", "be");
	
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}
static void player_skills2_12_zhuiji(struct assemble *a , struct attribute *b , struct skills *c){ // 提宝追击 
	if(rand()%2) print_all ("冲啊！\n");
	else print_all ("起飞~\n"); 
	if(c->cd > 0) c->cd -- ;
	if (c->id == 2122) 
		add_buff_xitong(a, "提宝的增伤" , 14, 2, 3, 
		"struct skills", *c, "storeymax", 3, "floati", 1, 0.243);
	
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.5 * ( 1 - 0.5 * (c->id != 2122) ) , 1 , 1 , b->shenfen , j , c->position , 2 , 0); // 追加攻击 
}
void player_skills2_12_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_12 提宝的选择技能 position = 500
	b->next->hanshu (a , b->next); 
	if(b == NULL) return;
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	int choose = a->play[b->buff.laiyuan].choose ;
	if( (choose >= 0) && (choose < a->play[b->buff.laiyuan].skillsmax) && !(i[1] & (0x01 << choose)) && // 选择在范围内 
	(choose != b->buff.skills) ) // 通过位运算，算出选择技能有没有触发 原技能不触发追加攻击          // 选择的不是本技能 
	{
		i[1] |= 0x01 << choose; // 通过位运算，将置入对应位 
		player_skills2_12_zhuiji(a, &(a->play[ b->buff.shenfen ]), &(a->play[ b->buff.shenfen ].skills[ b->buff.skills ])); // 提宝追击 
	}
}
void player_skills2_12_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_12展示 
	char p[6];
	for(int i = 0; i < 5 ; i ++) p[i] = 48 + bool(c->inti[1] & (0x01 << i)); // 有无转单字符 进行赋值 
	p[5] = '\0'; 
	print_13("追击触发情况: @s ",p);
	if(c->id == 2122) print_13("累计伤害：@f ",c->floati[0]);
}
static void playskills2_12_addsk (struct assemble *a , struct attribute *b , struct skills *c) {
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 0; // 统计敌人受到直伤次数 
	c->inti[1] = 0; // 统计技能是否触发追击 
	c->floati[0] = 0; // 统计敌人受到伤害量 
	c->showskills = player_skills2_12_showskills ;
	
	add_buff_xitong(a, "提宝的初始添加Buff" , 0, -1, 4, // 本来想改成小火减，但想了想还是尊重提宝 
	"struct skills", *c, "hanshu_buff", playskills2_12_beginbeaddbuff, "check", 0, "assemble", "assemble_beginbeaddbuff");
	
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1) // 敌人初始添加 
	{ 
		add_buff_xitong(a, "提宝的伤害检测" , 0, -1, 6, 
		"struct skills", *c, "shenfen", j,  "hanshu_buff", playskills2_12_cause_damage, "position", 500, "check", 0, "assemble", "be");
	}
	
	add_buff_xitong(a, "提宝的选择技能" , 0, -1, 5, 
	"struct skills", *c,  "hanshu_buff", player_skills2_12_attribute_huihe, "position", 500, "check", 0, "assemble", "chooseskills");
}
void playskills2_12_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_12_2;
	c->id = 2121; 
	playskills2_12_addsk (a , b , c) ;
}
void player_skills2_12_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第12个_等级2
	int jishu = c->inti[0];
	c->inti[0] = 0;
	if(c->id == 2122) c->inti[1] = 0x01 << c->position; // 重置技能选择 
	else c->inti[1] = 0; // 重置技能选择 
	struct buff p5; 
	int success = 0 ;
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{ 
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
		{
			add_buff_xitong(a, "提宝的易伤" , 15, 3, 3, 
			"struct skills", *c, "shenfen" ,j , "floati", 1, 0.729 / (1 + (c->id != 2122) * 2));
		}
	}
	if(c->id == 2122) for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{ 
		// 对所有敌人造成生命上限百分比的法术直伤 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * (0.5 + jishu * 0.1) , 1 , 1 , b->shenfen , j , c->position , 2 , 0);
	}
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	print_all ("乘着西风，出发喽。\n");
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * (0.5 + jishu * 0.3) , 1 , 0 , b->shenfen , b->goal , c->position , 2 , 0);
	if((c->id == 2122) && ifdie_hp_mubiao(a, &(b->goal))) // 死了就切换目标 
	{
		float value = c->floati[0] * 0.24;
		c->floati[0] = 0;
		if(value) add_cause_damage_max (a , value , 1 , 0 , b->shenfen , b->goal , c->position , 3 , 0);
	}
	
	c->cd = 5;
	if(c->id == 2122) player_skills2_12_zhuiji(a, b, c); // 提宝追击 
	
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
}
void playskills2_12_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_12_2;
	c->id = 2122; 
	playskills2_12_addsk (a , b , c) ;
}

void player_skills2_13_2 (struct assemble *a , struct attribute *b , struct skills *c) ;
static void player_skills2_13_laozhugu (struct assemble *a , struct attribute *b , struct skills *c);
void playskills2_13_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_13 伤害检测 position = 500
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if ( c->sum > 0 ) // 有受到伤害
	{
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati[0] += c->sum; // 统计伤害量 
	}
}
void playskills2_13_dead (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 老主顾目标死亡效果 
	if (dead_jiance ( a , b->buff.shenfen ) == 1 && b->buff.inti[0]) 
	{
		int success = 0 ;
		struct buff p5; 
		b->buff.inti[0] = 0 ;
		struct cause_damage *p3 = xunzhao_cause_damage (& (a->play[ b->buff.shenfen ].be) , b->buff.id , 500 , &success);
		if ( success ) clear_cause_damage ( p3 ) ; // 清除老主顾
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] = enemy_hp_panding ( a ) ;
		player_skills2_13_laozhugu (a,&(a->play[ b->buff.laiyuan ]),&(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ]));  // 添加老主顾
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
static void player_skills2_13_laozhugu (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 老主顾 以 c->inti[1]为目标 简化代码所用 
	// 这个没有检测没有buff，需要在使用前检测 
	if ( c->inti[0] == -1 ) return ;
	add_buff_xitong(a, "老主顾" , 0, -1, 5, 
	"struct skills", *c, "shenfen" ,c->inti[0] ,  "hanshu_buff", playskills2_13_cause_damage, 
	"position", 500, "assemble", "be");
	
	add_buff_xitong(a, "老主顾死亡检测" , 0, -1, 6, 
	"struct skills", *c, "shenfen" ,c->inti[0] ,  "hanshu_buff", playskills2_13_dead, "inti", 1, 1, 
	"position", 7000, "assemble", "be");
}
static void player_skills2_13_zhuiji (struct assemble *a , struct attribute *b , struct skills *c) { // 猫猫追击 
	if (kongzhipandaun (a , b->shenfen) == -1) return; // 受控制时跳过 
	if(rand()%2) print_all ("跑不掉，喵~\n");
	else print_all ("发现我啦，欸嘿\n"); 
	c->inti[1] ++ ; // 累计追击次数 
	int success = 0 ;
	struct buff p5; 
	if(c->inti[0] == -1)
	{
		c->inti[0] = enemy_hp_panding ( a );
		if(c->inti[0] == -1) return;
		player_skills2_13_laozhugu(a, b, c); // 添加老主顾
	}
	else
	{
		xunzhao_list (& (a->play[ c->inti[0]].list) , c->id , 500 , &success);
		if(!success)
		{
			c->inti[0] = enemy_hp_panding ( a );
			player_skills2_13_laozhugu(a, b, c); // 添加老主顾
		}
	}
	if(c->id == 2132)
	{
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
		{ // 
			add_buff_xitong(a, "猫猫的易伤" , 15, 1, 3, "struct skills", *c, "shenfen" ,j , "floati", 1, 0.5);
		}
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 2 , 1 , 1 , b->shenfen , c->inti[0] , c->position , 1 , 0); // 对老主顾追加攻击
	}
	else
	{
		add_buff_xitong(a, "猫猫的易伤" , 15, 1, 3, "struct skills", *c, "shenfen" ,c->inti[0] , "floati", 1, 0.25); // 对老主顾添加易伤 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 0.5 , 1 , 1 , b->shenfen , c->inti[0] , c->position , 1 , 0); // 对老主顾追加攻击
	}
}
void player_skills2_13_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_13 猫猫的选择技能 position = 500
	b->next->hanshu (a , b->next); // a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti
	if(b == NULL) return;
	player_skills2_13_zhuiji (a , &(a->play[b->buff.laiyuan]) , &(a->play[b->buff.laiyuan].skills[b->buff.skills])); // 执行追击 
}
void player_skills2_13_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_12展示 
	print_13("累计伤害：@f ",c->floati[0]);
	if(c->id == 2132) print_13("累计追击次数: @d ",c->inti[1]);
}
static void playskills2_13_addsk (struct assemble *a , struct attribute *b , struct skills *c) {
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = -1; // 储存老主顾目标位置，为-1表示没有。初始为-1 
	c->inti[1] = 0; // 累计追击次数 
	c->floati[0] = 0; // 统计伤害量 
	c->showskills = player_skills2_13_showskills ;
	
	add_buff_xitong(a, "猫猫的选择技能" , 0, -1, 5, 
	"struct skills", *c,  "hanshu_buff", player_skills2_13_attribute_huihe, "position", 500, "check", 0, "assemble", "chooseskills");
}
void playskills2_13_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_13_2;
	c->id = 2131; 
	playskills2_13_addsk (a , b , c);
}
void player_skills2_13_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第13个_等级2
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	c->cd = 4;
	int success = 0 ;
	struct buff p5; 
	if(c->inti[1] > 0 && c->id == 2132) // 累计追击次数大于0 
	{
		int jishu = c->inti[1];
		c->inti[1] = 0;
		add_buff_xitong(a, "猫猫的增伤" , 14, 2, 3, "struct skills", *c, "storey", jishu, "floati", 1, 0.2);
	}
	if(c->inti[0] != b->goal) // 若选择目标不是老主顾
	{
		struct cause_damage *p3 = xunzhao_cause_damage (& (a->play[ c->inti[0] ].be) , c->id , 500 , &success);
		if ( success ) clear_cause_damage ( p3 ) ; 
		p3 = xunzhao_cause_damage (& (a->play[ c->inti[0] ].be) , c->id , 7000 , &success);
		if ( success ) clear_cause_damage ( p3 ) ; 
		c->inti[0] = b->goal;
		player_skills2_13_laozhugu(a, b, c); // 添加老主顾
		add_buff_xitong(a, "猫猫的易伤" , 15, -1, 3, "struct skills", *c, "shenfen" ,b->goal , "floati", 1, 0.5);
	}
	diffuse_cause_damage_3 (a , b->shenfen , c->position , 6 , 6 , 1 , b->goal , 1); // 主目标 6 副目标 6 附伤  物理 
	if(ifdie_hp_mubiao(a, &(b->goal)) && c->floati[0] > 0) // 死了就切换目标 
	{
		float value = c->floati[0];
		if(c->id == 2132) 
		{
			c->floati[0] *= 0.25; // 只消耗75% 
			add_cause_damage_max (a , value * 0.36 , 1 , 1 , b->shenfen , b->goal , c->position , 3 , 0); // 真实直伤
			if(a->play[b->goal].die == 1)
			{
				c->floati[0] += value * 0.25; // 再返回25% 
				c->cd = 0;
			}
		}
		else 
		{
			c->floati[0] = 0; 
			add_cause_damage_max (a , value * 0.24 , 1 , 1 , b->shenfen , b->goal , c->position , 3 , 0); // 真实直伤
		}
	}
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
}
void player_skills2_13_2_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_13_2 玩家回合开始追击 
	if (b->buff.inti[0]) 
	{
		b->buff.inti[0] = 0;
		b->buff.time = 1; // 某种方式上实现了自毁
		player_skills2_13_zhuiji (a , &(a->play[b->buff.laiyuan]) , &(a->play[b->buff.laiyuan].skills[b->buff.skills])); // 执行追击
	}
	b->next->hanshu (a , b->next);
}
void playskills2_13_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_13_2;
	c->id = 2132; 
	playskills2_13_addsk (a , b , c);
	
	add_buff_xitong(a, "首回合的追加攻击" , 0, -1, 7, 
	"struct skills", *c, "zhengfu", 1, "inti", 1, 1, "position", 100, 
	"hanshu_buff", player_skills2_13_2_attribute_huihe, "check", 0, "assemble", "begin");  //  玩家首回合开始时触发一次追加攻击 
}

void player_skills2_14_2 (struct assemble *a , struct attribute *b , struct skills *c); // 直接将两技能缝一块了 
//void player_skills2_14_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 2_14 彩色增伤 position=2000
//	if ( c->type_damage == 1 && b->buff.skills == 2 ) c->add_damage += 0.25 * b->buff.storey ; // 物理增伤 
//	else if ( c->type_damage == 2 && b->buff.skills == 1 ) c->add_damage += 0.25 * b->buff.storey ; // 法术增伤 
//	else if ( c->type_damage == 3 && b->buff.skills == 3 ) c->add_damage += 0.25 * b->buff.storey ; // 真伤增伤 
//	else if ( c->type_direct_damage == 1 && b->buff.skills == 0 ) c->add_damage += 0.25 * b->buff.storey ; // 直伤增伤 
//	b->next->hanshu (a , b->next , c);
//}
void player_skills2_14_dot (struct assemble *a , struct attribute_huihe *b) {  // 2_14_神经 dot 
	add_cause_damage_max (a , tiqucanshu (a , b->buff.laiyuan , 0) * 0.5 * b->buff.storey, 
	1 , 0 , -1 , b->buff.shenfen , b->buff.skills , 3 , 1); // 真实附伤dot 
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void player_skills2_14_2_be_damage_shenjing (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 神经dot易伤 position = 1000
	if ( c->dot ) // 受到dot伤害
	{
		c->beadd_damage += 0.25 * b->buff.storey ; // 易伤 
	}
	b->next->hanshu (a , b->next , c); 
}
void player_skills2_14_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_14展示 
	char name[5][ 10 ] = {"撕裂损伤", "灼燃损伤", "侵蚀损伤", "凋亡损伤", "神经损伤"} ;
	print_13("选择了 @s ",name[c->position]);
	if(c->id == 2142)
	{
		if(c->inti[0]) print_13("攻击力层数：@d ",c->inti[0]);
		if(c->floati[0] > 0) print_13("累计法伤：@f ",c->floati[0]);
	}
}
static void playskills2_14_addsk (struct assemble *a , struct attribute *b , struct skills *c) {
	c->inti[0] = 0; // 侵蚀期间累计次数 
	c->floati[0] = 0; // 灼燃期间累计伤害 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills2_14_showskills ;
	
	if(c->position < 4) // 不是最后一个 
	{
		int zhenshang;
		if ( c->position == 2 ) zhenshang = 0x31 ; // 物理增伤 
		else if ( c->position == 1 ) zhenshang = 0x32 ; // 法术增伤 
		else if ( c->position == 3 ) zhenshang = 0x34 ; // 真伤增伤 
		else if ( c->position == 0 ) zhenshang = 0x27 ; // 直伤增伤 
		else cuowu(c->id);
		add_buff_xitong(a, "忘归人的增伤" , 14, -1, 5, 
		"struct skills", *c, "qingchu", 0, "floati0", 0.25 * (c->id % 2), "inti2", zhenshang, "check", 0);
	}
}
void playskills2_14_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_14_2;
	c->id = 2141; 
	playskills2_14_addsk (a , b , c) ;
}
void player_skills2_14_2_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_14_2 神经 回合开始引爆dot position = 900
	int success = 0 ;
	struct control_transfer c;
	a->play[ b->buff.shenfen ].control.hanshu (a , & (a->play[ b->buff.shenfen ].control) , & c);
	if (c.frost != 1) // 不处于眩晕 
	{
		a->play[ b->buff.shenfen ].DoT.hanshu (a , & (a->play[ b->buff.shenfen ].DoT)); // 执行目标dot函数 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void player_skills2_14_2_bedamage_1800 (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 凋亡 position = 1800
	b->next->hanshu (a , b->next , c); 
	if(b == NULL) return;
	int success = 0 ;
	struct list *p2 = xunzhao_list ( & (a->play[ b->buff.shenfen ].list) , -14 , 0 , &success); 
	if(success && c->yichu > 0)
	{
		b->buff.floati[0] += c->yichu;
		while(b->buff.floati[0] > 1000)
		{
			b->buff.floati[0] -= 1000;
			add_cause_damage_max (a , tiqucanshu (a , b->buff.laiyuan , 0) * 2 , 1 , 0 , b->buff.laiyuan , b->buff.shenfen , b->buff.skills , 3 , 0); // 真实附伤
		}
	}
}
void player_skills2_14_2_be_damage_zhuoran (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 灼燃 position = 500
	b->next->hanshu (a , b->next , c); 
	if(b == NULL) return;
	int success = 0 ;
	struct list *p2 = xunzhao_list ( & (a->play[ b->buff.shenfen ].list) , -12 , 0 , &success); // 处于灼燃冷却期间 // 法伤且有受到伤害
	if ( success && c->type_damage && c->sum > 0 ) a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati[0] += c->sum; // 统计伤害量 
}
void player_skills2_14_2_be_damage_silie (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 撕裂 position = 400
	b->next->hanshu (a , b->next , c); 
	if(b == NULL) return;
	if ( c->type_direct_damage == 1 && c->sum > 0 ) // 直伤 
	{
		add_cause_damage_max (a, c->sum * 0.25, 1, 0, b->buff.laiyuan, b->buff.shenfen, 
		b->buff.skills, c->type_damage - (c->type_damage == 4), c->dot); // 造成一次对应同类型(除流失)伤害量25%的附伤 
	}
}
void player_skills2_14_2_be_damage_diaowang (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 凋亡 position = 900
	b->next->hanshu (a , b->next , c); 
	if(b == NULL) return;
	int success = 0 ; // 配合阿米娅时能利用损伤转真伤，配合奏能加生存 
	struct list *p2 = xunzhao_list ( & (a->play[ b->buff.shenfen ].list) , -14 , 0 , &success); // 处于凋亡冷却期间 
	if ( success && c->type_damage == 3 && c->sum > 0 ) unit_hp_recover (a , b->buff.laiyuan , c->sum * 0.1); // 真伤 
}
void player_skills2_14_2_be_damage_qinshi (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 侵蚀 position = 1000
	if ( c->type_damage == 1 ) // 受到物理伤害
	{
		c->number += tiqucanshu (a , b->buff.laiyuan , 0) * 0.2 * a->play[b->buff.laiyuan].skills[b->buff.laiyuan].inti[0]; 
	}
	b->next->hanshu (a , b->next , c); 
}
void player_skills2_14_2_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // position = 1900
	b->next->hanshu (a , b->next , c); 
	if(b == NULL) return;
	if(c->yichu > 0) c->yichu *= 1.5; // 溢出量*1.5 
	if(c->baofa)
	{ // 自1_8后 Buff最多的一集 
//		struct attribute *play = &(a->play[b->buff.laiyuan]);
//		struct skills *skill = &(a->play[b->buff.laiyuan].skills[b->buff.skills]);
		struct buff p5; 
		int success = 0 ;
		if(c->leixing == 0) // 神经
		{
			if(a->play[b->buff.laiyuan].skills[b->buff.skills].cd > 0) a->play[b->buff.laiyuan].skills[b->buff.skills].cd -- ; // 神经爆发时每次均减1cd 
			struct control *p1 = xunzhao_control (& (a->play[ b->buff.shenfen ].control) , -10 , 500 , &success); // 寻找神经损伤造成的眩晕 
			if(success && p1->buff.time < 2) p1->buff.time = 2; // 找到时延长至两回合 
			// 敌人回合 
			add_buff_xitong(a, "忘归人回合开始条件引爆dot" , 0, 2, 6,
			"struct skills", *c, "hanshu_buff", player_skills2_14_2_attribute_huihe, "shenfen", b->buff.shenfen, 
			"zhengfu", -1, "assemble", "begin", "position", 900);
			
			a->play[ b->buff.shenfen ].DoT.hanshu (a , & (a->play[ b->buff.shenfen ].DoT)); // 执行目标dot函数 
		}
		else if(c->leixing == 1) // 侵蚀 
		{
			if(b->buff.inti[0] != a->huihe) b->buff.inti[0] = a->huihe, b->buff.inti[1] = 0; // 重置次数
			if(b->buff.inti[1] < 3) // 减cd每回合最多触发三次 
			{
				if(b->buff.inti[1] + c->baofa > 3)
				{
					int jishu = 3 - b->buff.inti[1];
					b->buff.inti[1] = 3;
					a->play[b->buff.laiyuan].skills[b->buff.skills].cd -= jishu ; // 爆发时每次均减cd 
					if(a->play[b->buff.laiyuan].skills[b->buff.skills].cd < 0) a->play[b->buff.laiyuan].skills[b->buff.skills].cd = 0;
				}
				else
				{
					b->buff.inti[1] += c->baofa;
					a->play[b->buff.laiyuan].skills[b->buff.skills].cd -= c->baofa ; // 爆发时每次均减cd 
					if(a->play[b->buff.laiyuan].skills[b->buff.skills].cd < 0) a->play[b->buff.laiyuan].skills[b->buff.skills].cd = 0;
				}
			}
			a->play[b->buff.laiyuan].skills[b->buff.skills].inti[0] += c->baofa; // 累计侵蚀爆发次数 
			
			add_buff_xitong(a, "受物理伤害增加" , 26, 2, 6,
			"struct skills", *c, "hanshu_buff", player_skills2_14_2_be_damage_diaowang, "shenfen", b->buff.shenfen, "inti", 1, 2, "mark", 2, 
			"qingchu", 0);
		}
		else if(c->leixing == 2) // 灼燃 
		{
			//受伤  计算伤害量 position = 500
			add_buff_xitong(a, "灼燃冷却期间统计法伤" , 0, 2, 6,
			"struct skills", *c, "hanshu_buff", player_skills2_14_2_be_damage_zhuoran, "shenfen", b->buff.shenfen, 
			"zhengfu", -1, "assemble", "be", "position", 500);
		}
		else if(c->leixing == 3) // 撕裂 
		{
			//受伤  计算伤害量 额外造成一次伤害 position = 400
			add_buff_xitong(a, "受到直伤额外受到附伤" , 0, 3, 6,
			"struct skills", *c, "hanshu_buff", player_skills2_14_2_be_damage_silie, "shenfen", b->buff.shenfen, 
			"zhengfu", -1, "assemble", "be", "position", 400);
		}
		else if(c->leixing == 4) // 凋亡 
		{
			print_all("@s 所有正面效果被清除\n" , a->play[b->buff.shenfen].name);
			clear_all_debuff ( a , b->buff.shenfen , 1 ) ;
			//受伤 计算伤害量 治疗 position = 900
			add_buff_xitong(a, "受到真伤时治疗玩家" , 0, 3, 6,
			"struct skills", *c, "hanshu_buff", player_skills2_14_2_be_damage_diaowang, "shenfen", b->buff.shenfen, 
			"zhengfu", -1, "assemble", "be", "position", 400);

			//损伤  损伤和计算 
			add_buff_xitong(a, "凋亡冷却期间累计损伤溢出量" , 0, 3, 7,
			"struct skills", *c, "hanshu_buff", player_skills2_14_2_bedamage_1800, "shenfen", b->buff.shenfen, "floati", 1, 0, 
			"zhengfu", -1, "assemble", "be", "position", 1800);
		}
		int jishu = c->baofa;
		while(jishu)
		{
			jishu--;
			int type = 3;
			if(b->buff.skills == 1) type = 2;
			else if(b->buff.skills == 2 || b->buff.skills == 0) type = 1; // 侵蚀 撕裂 为物理 
			add_cause_damage_max (a , tiqucanshu (a , b->buff.laiyuan , 0) * 3 , 1 , 0 , 
			b->buff.laiyuan , b->buff.shenfen , b->buff.skills , type , b->buff.skills == 4); // 每次爆发造成一次对应伤害的附伤 
		}
	}
}
void player_skills2_14_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第14个_等级2
	struct buff p5; 
	int success = 0 ;
	c->cd = 3;
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确  添加损失buff 
	{
		add_buff_xitong(a, "忘归人的受到损伤增加" , 19, 3, 4, 
		"shenfen", j, "struct skills", *c, "qingchu", 0, "floati", 1, 0.5 * (c->id % 10));
	}
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{
		int type = 0;
		if(c->position == 1) type = 2;
		else if(c->position == 2) type = 1;
		else if(c->position == 0) type = 3;
		else if(c->position == 3) type = 4;
		add_bedamage ( a , j , NULL , tiqucanshu (a , b->shenfen , 0) * 3 , type , 0 , 0); // 造成损伤
	}
//print_all("@d\n",c->position != 4);
//getch();  这里曾经没触发技能1_2的直伤转谜底，你猜猜为什么 
	if(c->position == 4) // 最后位置的专属 
	{
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确  添加易伤 
		{
			add_buff_xitong(a, "忘归人dot易伤" , 15, 3, 7, 
			 "struct skills", *c, "shenfen", j, "storey", c->id % 10, "qingchu", 0, "inti", 1, 4, "mark", 4, 
			"hanshu_buff", player_skills2_14_2_be_damage_shenjing);
		}
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确  添加dot 
		{
			add_buff_xitong(a, "忘归人真伤dot" , 18, 3, 6, 
			"shenfen", j,  "struct skills", *c, "qingchu", 0, "position", 550, "storey", c->id % 10, 
			"hanshu_buff", player_skills2_14_dot);
		}
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			a->play[ j ].DoT.hanshu (a , & (a->play[ j ].DoT)); // 执行目标dot函数 
	}
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{
//print_all ("114514  ---\n");
		int type = 3;
		if(c->position == 1) type = 2;
		else if(c->position == 2 || c->position == 0) type = 1; // 侵蚀 撕裂 为物理 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3 , 1 , c->position != 4 , b->shenfen , j , c->position , type , c->position == 4);
	}
	if(c->floati[0] > 0) // 灼燃损伤累计法伤 
	{
		float value = c->floati[0] / live_enemy_number(a); // 均分 
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			add_cause_damage_max (a , value , 1 , 1 , b->shenfen , j , c->position , 2 , 0); // 法术直伤
		c->floati[0] = 0;
	}
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
}
void player_skills2_14_2_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 2_14_2 攻击力增加 
	c->magnification_ride += a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] * 0.25; 
	b->next->hanshu (a , b->next , c); 
}
void playskills2_14_2_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff   i 为敌人进入的位置 
	add_buff_xitong(a, "忘归人损伤爆发" , 0, 1, 7, 
	"buff", b->buff.skills, "zhengfu", -1, "check", 0, "position", 1900, "shenfen", i, 
	"hanshu_buff", player_skills2_14_2_bedamage , "assemble", "bedamage");
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}
void playskills2_14_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_14_2;
	c->id = 2142; 
	playskills2_14_addsk (a , b , c) ;
	
	add_buff_xitong(a, "忘归人的攻击力提升" , 10, 1, 5, 
	"struct skills", *c, "qingchu", 0, "zhengfu", 1, "check", 0, "hanshu_buff", player_skills2_14_2_parametersum );
	
	add_buff_xitong(a, "忘归人的初始添加Buff" , 0, -1, 4, 
	"struct skills", *c, "hanshu_buff", playskills2_14_2_beginbeaddbuff, "check", 0, "assemble", "assemble_beginbeaddbuff");
	
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1) // 敌人初始添加 魔术技巧损伤爆发
	{ 
		add_buff_xitong(a, "忘归人损伤爆发" , 0, 1, 7, 
		"struct skills", *c, "zhengfu", -1, "check", 0, "position", 1900, "shenfen", j, 
		"hanshu_buff", player_skills2_14_2_bedamage , "assemble", "bedamage");
	}
}

void player_skills2_15_2 (struct assemble *a , struct attribute *b , struct skills *c) ;
void player_skills2_15_dot_550 (struct assemble *a , struct attribute_huihe *b) {  // 2_15_真伤dot position = 550 
	add_cause_damage_max (a , a->play[b->buff.shenfen].value[3] * 0.05 , 1 , 0 , -1 , b->buff.shenfen , b->buff.skills , 3 , 1); 
	if(b->next != NULL) b->next->hanshu (a , b->next); // 5%基础血量的真伤 (由10%削成5%) 
}
void player_skills2_15_dot (struct assemble *a , struct attribute_huihe *b) {  // 2_15_ dot  position = 500
	struct buff p5; 
	int success = 0 ;
	
	add_buff_xitong(a, "海瑟音的加攻" , 10, 1, 5, 
	"buff", b->buff, "shenfen", b->buff.laiyuan, "storey", 1 + (b->buff.storey >= 12), "storeymax", -1, "floati", 1, 0.1);
	// 先加攻击力再打伤害 
	float value = tiqucanshu (a , b->buff.laiyuan , 0) * 2 * b->buff.storey ;
	if(b->buff.id == 2152 && b->buff.storey >= 4) // 等级二且层数达到4层 
	{
		struct cause_damage_transfer e; 
		if(b->buff.storey < 8)
		{
			if ( add_cause_damage (a , & e , value , 1 , 0 , -1 , b->buff.shenfen , b->buff.skills , 2 , 1 ) ) 
			{
				e.fakang -= a->play[b->buff.shenfen].value[2] * 0.5 ;  // 无视50%基础法抗 
				a->play[ b->buff.shenfen ].be.hanshu (a , & (a->play[ b->buff.shenfen ].be) , & e);
				add_bedamage ( a , b->buff.shenfen , NULL , e.sum , 2 , 0 , 0); // 造成伤害100%的灼燃损伤 
			}
		}
		else 
		{
			for (int diffuse = b->buff.shenfen - 1; diffuse <= b->buff.shenfen + 1; diffuse ++) 
			{ // 打三 
				int j = diffuse;  
				if ( j != b->buff.shenfen ) j = diffuse_tiqu_mubiao (a , b->buff.shenfen , diffuse - b->buff.shenfen); // 获取目标 
				if ( add_cause_damage (a , & e , value * ( 1 - ( j != b->buff.shenfen ) ) , 1 , 0 , -1 , b->buff.shenfen , b->buff.skills , 2 , 1 ) ) 
				{
					e.fakang -= a->play[j].value[2] * 0.5 ;  // 无视50%法抗 
					a->play[ j ].be.hanshu (a , & (a->play[ j ].be) , & e);
					struct bedamage_transfer b1;
					add_bedamage ( a , j , &b1 , e.sum , 2 , 0 , 0); // 造成伤害100%的灼燃损伤 
					if(b->buff.storey >= 12 && b1.yichu > 0) 
					{
						add_bedamage ( a , j , NULL , b1.yichu / 2 , 3 , 0 , 0); // 造成溢出损伤一半撕裂损伤 
						add_bedamage ( a , j , NULL , b1.yichu / 2 , 4 , 0 , 0); // 造成溢出损伤一半凋亡损伤 
					}
				}
			}
		}
	}
	else add_cause_damage_max (a , value, 1 , 0 , -1 , b->buff.shenfen , b->buff.skills , 2 , 1); 
	// 打完伤害再叠加层数 
	if(b->buff.id == 2152) // 等级二的层数到达效果 
	{
		if(b->buff.storey < 12) b->buff.storey ++ ;
		if(b->buff.storey >= 12) // 首次到达12层 
		{
			if(b->buff.inti[1])
			{
				b->buff.inti[1] = 0; // 限制一次 
				add_buff_xitong(a, "海瑟音100%dot易伤" , 15, -1, 5, 
				"buff", b->buff, "shenfen", b->buff.shenfen, "storey", 4, "qingchu", 0, 
				"hanshu_buff", player_skills2_14_2_be_damage_shenjing); // 借一下忘归人的函数 
				
				a->play[b->buff.laiyuan].skills[b->buff.skills].cd = 0; // 触发时，使技能cd归0 
			}
		}
		else if(b->buff.storey >= 8 && b->buff.inti[0]) // 首次到达8层 
		{
			b->buff.inti[0] = 0; // 限制一次 
			add_buff_xitong(a, "海瑟音真伤dot" , 18, -1, 5, 
			"shenfen", b->buff.shenfen, "buff", b->buff, "qingchu", 0, "position", 550, "hanshu_buff", player_skills2_15_dot_550);
		}
	}
	else if(b->buff.storey < 4) b->buff.storey ++ ; 
	if(b->next != NULL) b->next->hanshu (a , b->next); // dot 函数没有结尾链表，需要检测哦 
}
void playskills2_15_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_15_2;
	c->id = 2151; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills2_15_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第5个_等级2
	c->cd = 3;
	for ( int j = 1 ; j < 6 ; j ++ ) if (a->play[ j ].die != 1)
	{
		add_buff_xitong(a, "海瑟音减攻" , 10, 3, 5, 
		"shenfen", j, "struct skills", *c, "qingchu", 0, "storeymax", -1, "floati", 1, -0.25 * (c->id % 10));
	}
	for ( int j = 1 ; j < 6 ; j ++ ) if (a->play[ j ].die != 1)
	{
		add_buff_xitong(a, "海瑟音dot" , 18, -1, 6, 
		"shenfen", j, "struct skills", *c, "qingchu", 0, "storeymax", 4 + 8 * (c->id == 2152), "floati", 1, -0.25 * (c->id % 10), 
		"hanshu_buff", player_skills2_15_dot);
		
		if ((c->id == 2152)) a->play[ j ].DoT.hanshu (a , & (a->play[ j ].DoT)); // 执行目标dot函数 
		else 
		{
			int success = 0 ;
			struct attribute_huihe *p2 = xunzhao_attribute_huihe (& (a->play[ j ].DoT) , c->id , 500 , &success); 
			if(success && p2->buff.storey >= 4) a->play[ j ].DoT.hanshu (a , & (a->play[ j ].DoT)); // 执行目标dot函数 
		}
	}
	for ( int j = 1 ; j < 6 ; j ++ ) if (a->play[ j ].die != 1)
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3 , 1 , 1 , b->shenfen , j , c->position , 2 , 0); // 300%攻击力法术直伤
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
}
void playskills2_15_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_15_2;
	c->id = 2152; 
	play_skill_name ( c->id , c->skillsname ) ;
}

void player_skills2_16_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第16个_等级1
	c->cd = 4;
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	if((b->choose >= 0) && (b->choose < b->skillsmax) && (b->skills[b->choose].cd == 0)) // 选择的技能不处于cd时再次执行该技能 
		b->skills[b->choose].hanshu (a , b , & (b->skills[b->choose])); 
}
void playskills2_16_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_16_1;
	c->id = 2161; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills2_16_2_shuangchuang (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 双穿 position = 3000
	if ( c->type_damage == 1 ) c->defense -= a->play[c->target_damage].value[1];
	else if ( c->type_damage == 2 ) c->fakang -= a->play[c->target_damage].value[2] * 0.5;
	b->next->hanshu (a , b->next , c);
}
void player_skills2_16_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第16个_等级2
	c->cd = 4;
	if(c->inti[1] >= 6 && (!c->inti[2]))
	{
		print_all("汝等，满盘皆输！\n");
		c->inti[2] = 1; // 进入爵位 
		c->inti[1] -= 6;
		
		add_buff_xitong(a, "爵位100%加攻" , 10, 1, 3, 
		"struct skills", *c, "qingchu", 0,  "floati0", float(1));
		add_buff_xitong(a, "爵位100%增伤" , 14, 1, 4, 
		"struct skills", *c, "qingchu", 0, "mark", 1, "floati0", float(1));
		add_buff_xitong(a, "爵位双穿" , 24, 1, 6, 
		"struct skills", *c, "zhengfu", 1, "qingchu", 0, "position", 3000, 
		"hanshu_buff", player_skills2_16_2_shuangchuang, "assemble", "cause");
		
		for ( int j = 1 ; j < 6 ; j ++ ) if (a->play[ j ].die != 1)
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3 , 1 , 1 , b->shenfen , j , c->position , 2 , 0); // 300%攻击力法术直伤
		
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
		if((b->choose >= 0) && (b->choose < b->skillsmax) && (b->skills[b->choose].cd == 0)) // 选择的技能不处于cd时再次执行该技能 
		{
			c->inti[0] = b->choose; // 使选择的技能为当前的选择技能 
			print_all("血战到底\n");
			b->skills[b->choose].hanshu (a , b , & (b->skills[b->choose])); 
			c->inti[1] ++ ; // 再执行结束时，叠加一层军功 
		}
		
		int success = 0 ; // 清除前面给的buff 
		struct parametersum *p4 = xunzhao_parametersum (& (a->play[ b->shenfen ].parametersum[0]) , c->id , 500 , &success); 
		if(success) clear_parametersum(p4);
		struct cause_damage *p6 = xunzhao_mark_cause_damage (& (a->play[ b->shenfen ].cause) , c->id , 1, 2000 , &success); 
		if(success) clear_cause_damage(p6);
		struct cause_damage *p7 = xunzhao_cause_damage (& (a->play[ b->shenfen ].cause) , c->id , 3000 , &success); 
		if(success) clear_cause_damage(p7);
		c->inti[2] = 0; // 退出爵位 
	}
	else
	{
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
		if((b->choose >= 0) && (b->choose < b->skillsmax) && (b->skills[b->choose].cd == 0)) // 选择的技能不处于cd时再次执行该技能 
		{
			c->inti[0] = b->choose;
			print_all("血战到底\n");
			b->skills[b->choose].hanshu (a , b , & (b->skills[b->choose])); 
			c->inti[1] ++ ; // 再执行结束时，叠加一层军功 
		}
	}
}
void player_skills2_16_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 2_16 选择技能 position = 500
	b->next->hanshu (a , b->next); 
	if(b == NULL) return;
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	int choose = a->play[b->buff.laiyuan].choose ;
	if((choose >= 0) && (choose < a->play[b->buff.laiyuan].skillsmax) && (i[0] == choose) || (i[0] == b->buff.skills)) // 选择在范围内  
	{
		if(i[1] >= 6 && a->play[b->buff.laiyuan].skills[b->buff.skills].cd > 1) a->play[b->buff.laiyuan].skills[b->buff.skills].cd -- ;
		else i[1] ++ ;
	}
}
void player_skills2_16_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 2_16展示  
	print_13 ("选择技能 @s ", b->skills[c->inti[0]].skillsname);
	print_13 ("军功层数: (@d / 6) ", c->inti[1]);
	if(c->inti[2]) print_13 ("目前处于爵位 ");
}
void player_skills2_16_2_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 造成直伤时附加附伤 position = 2000
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->type_direct_damage == 1 && c->skills == a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[0] && a->play[c->target_damage].hp > 0)  
	{ // 选择的技能造成直伤
		add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 0) , 1 , 0 , b->buff.shenfen , c->target_damage , b->buff.skills , 2 , 0); // 100%攻击力法术附伤
	}
}
void playskills2_16_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills2_16_2;
	c->id = 2162; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills2_16_showskills ;
	c->inti[0] = 0 + !(c->position); // 此技能选择的技能 
	c->inti[1] = 6 ; // 军功层数 
	c->inti[2] = 0 ; // 爵位 
	
	add_buff_xitong(a, "造成直伤时附加附伤" , 0, -1, 7, 
	"struct skills", *c, "position", 2000, "mark", 2, "zhengfu", 1, 
	"hanshu_buff", player_skills2_16_2_cause_damage, "check", 0, "assemble", "cause");
	
	add_buff_xitong(a, "凯撒的选择技能" , 0, -1, 5, 
	"struct skills", *c, "position", 500, 
	"hanshu_buff", player_skills2_16_attribute_huihe, "check", 0, "assemble", "chooseskills"); // 选泽技能
}

void exchange_skill_2(int choose_ch, int p_lv, int now){
	void (* p_playskills) (struct assemble *a , struct attribute *b , struct skills *c);
	switch ( choose_ch )
		{
	    	case 1: 
					if ( p_lv == 1 ) p_playskills = playskills2_1_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_1_2 ;
					break; 
	    	case 2: 
					if ( p_lv == 1 ) p_playskills = playskills2_2_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_2_2 ;
					break; 
	    	case 3: 
					if ( p_lv == 1 ) p_playskills = playskills2_3_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_3_2 ;
					break; 
	    	case 4: 
					if ( p_lv == 1 ) p_playskills = playskills2_4_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_4_2 ;
					break; 
	    	case 5: 
					if ( p_lv == 1 ) p_playskills = playskills2_5_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_5_2 ;
					break; 
	    	case 6: 
					if ( p_lv == 1 ) p_playskills = playskills2_6_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_6_2 ;
					break; 
	    	case 7: 
					if ( p_lv == 1 ) p_playskills = playskills2_7_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_7_2 ;
					break; 
	    	case 8: 
					if ( p_lv == 1 ) p_playskills = playskills2_8_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_8_2 ;
					break; 
	    	case 9: 
					if ( p_lv == 1 ) p_playskills = playskills2_9_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_9_2 ;
					break; 
	    	case 10: 
					if ( p_lv == 1 ) p_playskills = playskills2_10_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_10_2 ;
					break; 
	    	case 11: 
					if ( p_lv == 1 ) p_playskills = playskills2_11_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_11_2 ;
					break; 
	    	case 12: 
					if ( p_lv == 1 ) p_playskills = playskills2_12_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_12_2 ;
					break; 
	    	case 13: 
					if ( p_lv == 1 ) p_playskills = playskills2_13_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_13_2 ;
					break; 
	    	case 14: 
					if ( p_lv == 1 ) p_playskills = playskills2_14_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_14_2 ;
					break; 
	    	case 15: 
					if ( p_lv == 1 ) p_playskills = playskills2_15_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_15_2 ;
					break; 
	    	case 16: 
					if ( p_lv == 1 ) p_playskills = playskills2_16_1 ;
					else if ( p_lv == 2 ) p_playskills = playskills2_16_2 ;
					break; 
		}
	playskills[ now ] = p_playskills ;
}


//void player_skills2_9_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills2级技能_第9个_等级1
//	if ( c->inti[0])
//	{
////		if(rand() % 2)print_all ("返归尘土\n");
////		else print_all ("暗幕，同行\n");
//		float i = 0;
//		int zibao = 0;
//		while( 1 )
//		{
//			int choose ;
//			if( c->floati[0] >= 1 ) choose = player_skills2_9_chooseskills(a,b,c);
//			else choose = 0;
//			if( choose ) // 中止攻击 
//			{
//				for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 生命值上限百分比法术 
//				add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) *  0.5 , 1 , 1 , b->shenfen , j , c->position , 2 , 0); 
//				break;
//			}
//			else
//			{
//				if ( zibao ) // 自爆 
//				{
//					player_skills2_9_zibao (a , b , c); // 自爆 
//					break;
//				}
//				if( c->floati[0] > 0 ) 
//				{
//					if( c->floati[0] >= 1 ) i = 1, c->floati[0] -= 1; // 消耗100%死龙血量 
//					else i = c->floati[0], c->floati[0] = 0 , zibao = 1; // 消耗剩余所有死龙血量 
//				}
//				c->inti[2] ++; 
//				if(c->inti[2] > 2)c->inti[2] = 2;
//				for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 生命值上限百分比法术 
//				{
//					struct cause_damage_transfer p ; 
//					add_cause_damage (a , &p , tiqucanshu (a , b->shenfen , 3) *  ( 0.5 + c->inti[2] * 0.25 ) * i , 1 , 0 , b->shenfen , j , c->position , 2 , 0); 
//					p.fakang -= c->inti[2] * 15;
//					b->cause.hanshu (a , & (b->cause) , & p);
//				}
//				if(!zibao)
//				if (!live_enemy_number(a)) // 群体攻击击杀所有敌人时
//				{
//					struct parametersum_transfer addhp; 
//					addhp.value = tiqucanshu (a , b->shenfen , 3) * 0.2;  // 回20%血 
//					a->play[ b->shenfen ].treatment.hanshu (a , & (a->play[ b->shenfen ].treatment) , & addhp); 
//					return;
//				}
//			}
//		}
//	}
//	else
//	{
//		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
//		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
//		print_all ("就此凋零\n");
//		
//		float i ;
//		if( b->hp > 0.0167 ) i = b->hp * 0.4;
//		else if( b->hp > 0.01 ) i = b->hp - 0.01;
//		if(i)
//		{
//			player_skills2_9_xinrui(a, b, c, i);
//			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * i , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身血量 
//		}
//		for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 生命值上限百分比法术 
//			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.5 * ( 1 + (j == b->goal) ) , 1 , 1 , b->shenfen , j , c->position , 2 , 0); 
//		c->cd = 1;
//		if( i >= 0.4 ) // 消耗有40%最大血量获得额外回合 
//		{
//			print_all ("@s进入额外回合\n",b->name);
//			b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
////			a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
//		}
//	}
//}
