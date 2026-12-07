
static void player_skills3_1_jizhenchi (struct assemble *a , struct attribute *b , struct skills *c, int goal) ;
void player_skills3_1_1 (struct assemble *a , struct attribute *b , struct skills *c) ; // skills3级技能_第1个_等级1
void player_skills3_1_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // 集真赤
	if (c->buff.zhengfu == -1) a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] ++ ;
	if(b == NULL) return;
	if ( b->next != NULL ) b->next->hanshu (a , b->next , c);
}
void playskills3_1_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 集真赤目标死亡效果 
	if ((dead_jiance ( a , b->buff.shenfen ) == 1) && b->buff.inti[0]) 
	{
		b->buff.inti[0] = 0 ;
//		int success = 0 ;
//		struct beaddbuff *p3 = xunzhao_beaddbuff (& (a->play[ b->buff.shenfen ].beaddbuff) , b->buff.id , 500 , &success) ;
//		if ( success ) clear_beaddbuff ( p3 ) ; // 清除鸡胗赤 
		player_skills3_1_jizhenchi (a, &(a->play[ b->buff.laiyuan ]), &(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ]), enemy_hp_panding(a));  // 添加鸡胗赤
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
static void player_skills3_1_jizhenchi (struct assemble *a , struct attribute *b , struct skills *c, int goal) { // 添加 集真赤 简化代码所用 
	// 这个没有检测没有buff，需要在使用前检测 
	int success = 0;
	if (c->inti[1] != goal) // 添加新目标 
	{
		if(c->inti[1] != -1) // 清除旧目标的buff, 当然要检测是否有旧目标 
		{
			struct beaddbuff *p3 = xunzhao_beaddbuff (& (a->play[c->inti[1]].beaddbuff) , c->id , 500 , &success) ;
			if ( success ) clear_beaddbuff ( p3 ) ; // 清除鸡胗赤 
			struct cause_damage *p4 = xunzhao_cause_damage (& (a->play[c->inti[1]].be) , c->id , 7000 , &success) ;
			if ( success ) p4->buff.inti[0] = 0 ; // 不清除，使用赋值0的方式实现等效清除效果，防止清除导致访问野指针 
		}
		success = 1; // 记录是添加新目标 
	}
	c->inti[1] = goal;
	if(c->inti[1] == -1) return;
	
	add_buff_xitong(a, "集真赤" , 0, -1, 7, 
	"struct skills", *c, "position", 500, "zhengfu", -1, "shenfen", goal, 
	"hanshu_buff", player_skills3_1_beaddbuff, "check", 0, "assemble", "beaddbuff"); //  skills3_1 的被添加负面 
	
	add_buff_xitong(a, "集真赤死亡检测" , 0, -1, 6, 
	"struct skills", *c, "position", 7000, "shenfen", goal, "inti", 1, 1, 
	"hanshu_buff", playskills3_1_cause_damage, "assemble", "be");
	
	add_buff_xitong(a, "集真赤减防" , 11, 1, 4, 
	"shenfen", goal, "struct skills", *c, "floati", 1, -0.5, "qingchu", 0);
	
	if(success && c->inti[0] >= 9)	player_skills3_1_1(a, b, c);
}
void player_skills3_1_cause_hujia (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 无视100%基础护甲 position = 3000
	if (c->type_damage == 1) c->defense -= a->play[c->target_damage].value[1];
	b->next->hanshu (a , b->next , c);
}
void player_skills3_1_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_1 30%物理增伤 position = 2000
	if ( c->type_damage == 1 ) c->add_damage += 0.3 * b->buff.storey ; // 物理增伤 
	b->next->hanshu (a , b->next , c);
}
void player_skills3_1_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills3级技能_第1个_等级1
	int success = 0 ;
	struct buff p5; 
	if ( c->inti[0] >= 9 ) // 残梦 有9层
	{
		c->inti[0] -= 9 ; 
		color( 12 );
		print_all("我为逝者哀哭... ...\n");
		color( color_now );
		
		add_buff_xitong(a, "无视100%护甲" , 24, 1, 3, 
		"struct skills", *c, "qingchu", 0, "hanshu_buff", player_skills3_1_cause_hujia);
		
		for ( int i = 0 ; i < 3 ; i ++ ) // 前三次斩击 
		{
			add_buff_xitong(a, "30%物理增伤" , 14, 1, 4, 
			"struct skills", *c, "floati", 1, 0.3, "inti2", 0x31, "storeymax", 3);
			
			b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
			if (! check_goal (a , b->goal , b->shenfen)) continue; // 检测选择目标是否正确
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 2 , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 200%攻击力物理直伤
			for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 1 , 0 , b->shenfen , j , c->position , 1 , 0); // 100%攻击力物理附伤
		}
		color( 12 );
		print_all("暮雨，终将落下。\n");
		color( color_now );
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确 最后的全体斩击 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3 , 1 , 1 , b->shenfen , j , c->position , 1 , 0); // 300%攻击力物理直伤
		
		int erwai = 0 ; // 额外减少层数 
		if ( c->inti[0] > 9 ) // 仅剩余层数大于9层时生效 
		{
			if ( c->inti[0] < 45 )
			{
				erwai += ( c->inti[0] - 9 ) / 2 ; // 额外减少大于9层的一半 
				c->inti[0] -= ( c->inti[0] - 9 ) / 2 ;
			}
			else 
			{
				erwai += 18 ; // 最多额外减少18层 
				c->inti[0] -= 18 ;
			}
		}
		for ( int i = 0 ; i < 6 ; i ++ )
		{
			int goal = rand_tiqu_mubiao ( a ) ;
			if ( !goal ) break;
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * ( 0.5 + ( 5 + erwai - i ) / 6 * 0.5 )  , 1 , 0 , b->shenfen , goal , c->position , 1 , 0); //物理附伤
		}
		
		if ( erwai ) 
		{
			ifdie_hp_mubiao(a, &(a->play[ b->shenfen ].goal)); // 如果此次攻击击杀目标，则切换目标
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 0.5 * erwai  , 1 , 0 , b->shenfen , b->goal , c->position , 1 , 0); //物理附伤
		}
		int success;
		struct cause_damage *p2 = xunzhao_cause_damage(&b->cause, c->id, 3000, &success);
		if (success) clear_cause_damage ( p2 ) ; // 清除  无视100%护甲
	}
	else 
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		c->inti[0] ++ ;
		if ( b->goal == c->inti[1]) c->inti[0] ++ ;
		else player_skills3_1_jizhenchi (a, b, c, b->goal);  // 添加鸡胗赤
		
		for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
		{ // 打三 
			int j = diffuse;  
			if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
			{
				int value = tiqucanshu (a , b->shenfen , 0) * 2; // 200%攻击力
				if (j == b->goal) value *= 2; // 主目标2倍 
				struct cause_damage_transfer p ; 
				add_cause_damage (a , &p , value , 1 , 1 , b->shenfen , j , c->position , 1 , 0); // 物理直伤
				b->cause.hanshu (a , & (b->cause) , & p);
				add_bedamage ( a , j , NULL , p.sum , 1 , 0 , 0); // 造成侵蚀损伤 
			} 
		}
	}
}
void player_skills3_1_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 玩家回合开始添加残梦 position = 50
	int success = 0 ;
	struct buff p5; 
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if ( i[1] == -1 ) // 目前没有 
	{
		player_skills3_1_jizhenchi (a, &(a->play[ b->buff.laiyuan ]), &(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ]), enemy_hp_panding(a)); // 添加鸡胗赤
	}
	else 
	{
		xunzhao_beaddbuff (& (a->play[i[1]].beaddbuff) , b->buff.id , 500 , &success); // 找不到 
		if (!success) 
		{
			player_skills3_1_jizhenchi (a, &(a->play[ b->buff.laiyuan ]), &(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ]), enemy_hp_panding(a)); // 添加鸡胗赤
		}	
		else add_buff_xitong(a, "集真赤减防" , 11, 1, 4, "shenfen", i[1], "buff", b->buff, "floati0", -0.5, "qingchu", 0);
	}
	
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void playskills3_1_showenemy (struct assemble *a , struct showenemy *b , int i) { // 集真赤展示
	if ( i == a->play[b->buff.laiyuan].skills[b->buff.skills].inti[1])
	{
		color( 12 );
		print_13("集真赤 ");
		color( color_now );
	}
	b->next->hanshu (a , b->next , i);
}
void player_skills3_1_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_1展示  
	color( 12 );
	print_all ("残梦层数: (@d / 9)", c->inti[0]);
	color( color_now );
}
void playskills3_1_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills3_1_1;
	c->id = 3011; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills3_1_showskills ;
	
	c->inti[0] = 6 ; // 残梦 初始6层
	c->inti[1] = -1 ; // 集真赤目标
	
	add_buff_xitong(a, "玩家回合开始添加残梦" , 0, -1, 5, 
	"struct skills", *c, "hanshu_buff", player_skills3_1_attribute_huihe, "check", 0, 
	"position", 50, "assemble", "begin");
	
	add_buff_xitong(a, "集真赤展示" , 0, -1, 5, 
	"struct skills", *c, "position", 1000, "hanshu_buff", playskills3_1_showenemy, "check", 0, "assemble", "showenemy");
}

void player_skills3_2_1 (struct assemble *a , struct attribute *b , struct skills *c); // skills3级技能_第2个_等级1
static void player_skills3_2_huoruo (struct assemble *a , struct attribute *b , struct skills *c , int goal) { // 添加火弱点 
	add_buff_xitong(a, "火弱点" , 19, 2, 5, 
	"shenfen", goal, "struct skills", *c, "qingchu", 0, "floati", 1, float(1), "inti1", 0x04); 
}
void player_skills3_2_kill (struct assemble *a , struct attribute *b , struct skills *c , int baofa , int goal ) { // 3_1 击杀或击破增强法穿和再动 简化代码 
	int success = 0 ;
//	struct buff p5; 
	c->inti[2] ++ ; //熔火能量增加
	
	struct list *p2 = xunzhao_list ( & (a->play[ b->shenfen ].list) , c->id , 0 , &success); 
	if (success) 
	{
		if (baofa) player_skills3_2_huoruo (a , b , c , goal) ; //若击破且已有法穿则额外为目标添加火弱 
		p2->buff.time = 2 ;
	}
	else add_buff_xitong(a, "流萤变身器法穿增加50%" , 0, 2, 3, "struct skills", *c, "assemble", "list", "zhengfu", 1);
	
	if ( c->inti[4] != a->huihe ) // 条件再动 
	{
		c->inti[4] = a->huihe ;
		if ( c->inti[5]) c->inti[6] = 1; // 处于技能技能期间，将额外回合放在技能末尾生效 
		else player_skills3_2_1(a, b, c); // 不处于技能技能期间，则额外释放一次此技能 
	}
}
static void player_skills3_2_cause (struct assemble *a , struct attribute *b , struct skills *c, int goal, float value, int type) { // 3_1 造成伤害函数 仅燃烧时使用 简化代码 
	if ( a->play[goal].die ) return ; // 这两不加会死机 现在不加又不会了 
	struct cause_damage_transfer p ; 
	add_cause_damage (a , &p , value , 1 , type , b->shenfen , goal , c->position , 2 , 0); // 法伤
	b->cause.hanshu (a , & (b->cause) , & p);
	if(p.dead) player_skills3_2_kill (a , b , c , 0 , goal ) ; // 击杀 
}
static void player_skills3_2_sunshang (struct assemble *a , struct attribute *b , struct skills *c, int goal, float value) { // 3_1 造成损伤函数 简化代码 
	if ( a->play[goal].die ) return ; // 这两不加会死机 现在不加又不会了 
	struct bedamage_transfer b1;
	add_bedamage ( a , goal , &b1 , value , 2 , 0 , 0); // 造成损伤 
	if ( b1.baofa ) player_skills3_2_kill (a , b , c , 1 , goal ) ; // 击破 
	if ( b1.yichu > 0 ) player_skills3_2_cause (a, b, c, goal, b1.yichu , 0); // 造成溢出损伤的法术附伤 
}
void player_skills3_2_detreatment (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 3_1减疗 position = 500
	if (a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]) c->magnification_ride -= 0.9 ; // 处于完全燃烧  
	b->next->hanshu (a , b->next , c); 
}
void player_skills3_2_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills3级技能_第2个_等级1
	int success = 0 ;
	struct buff p5; 
	c->inti[5] = 1 ; // 进入技能期间 
	if ( c->inti[0]) // 燃烧期间 
	{
		if ( c->inti[2] < 3 ) // 融火能量小于3 
		{
			if ( c->inti[1] < 4 ) c->inti[1] ++ ; // 增加燃烧层数 
			c->inti[2]++;
			unit_hpmax_percentage (a , b->shenfen , 0.35); // 恢复35%血量 
			b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
			if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
			for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
			{ // 打三 
				int j = diffuse;  
				if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
				{
					int value = 2 ;
					if (j == b->goal)  
					{
						value *= 2; // 主目标2倍
						player_skills3_2_huoruo (a , b , c , j); // 添加火弱 
					}
					player_skills3_2_sunshang (a , b , c, j, tiqucanshu (a , b->shenfen , 0) * value) ; // 打灼燃损伤 
					player_skills3_2_cause (a , b , c, j, tiqucanshu (a , b->shenfen , 0) * value, 1) ; // 打法术直伤
				} 
			}
		}
		else  // 融火能量达到3
		{
			int ronghuo = c->inti[2];
			c->inti[2] = 0 ;
			print_all ("DHGDR-超新星过载\n");
			if ( c->inti[1] < 4 ) c->inti[1] = 4 ; // 增加燃烧层数
			unit_hpmax_percentage (a , b->shenfen , 0.05 + 0.1 * ronghuo); // 回血
			for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die != 1) // 全体攻击 
			{
				player_skills3_2_huoruo (a , b , c , j); // 添加火弱 
				add_buff_xitong(a, "100%法术易伤" , 15, 2, 5, 
				"struct skills", *c, "shenfen", j, "floati0", float(1), "inti2", 0x32, "check", 0);
				player_skills3_2_sunshang (a , b , c, j , tiqucanshu (a , b->shenfen , 0) * 4) ; // 打灼燃损伤 
				player_skills3_2_cause (a , b , c, j , tiqucanshu (a , b->shenfen , 0) * 4, 1) ; // 打法术直伤 
			}
			for ( int j = 0 ; j < ronghuo * 2 ; j ++ ) // 弹射攻击 
			{
				int goal = rand_tiqu_mubiao ( a ) ;
				if ( !goal ) break;
				player_skills3_2_sunshang (a , b , c, goal , tiqucanshu (a , b->shenfen , 0) * 0.5) ; // 打灼燃损伤 
				player_skills3_2_cause (a , b , c, goal , tiqucanshu (a , b->shenfen , 0) * 0.5, 1) ; // 打法术直伤
			}
		}
	}
	else // 未进入燃烧 
	{
		c->inti[1] += 4 ; // 获得4层燃烧 
		if ( b->hp > 0.51 ) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.5 , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身50%血量 
		else if ( b->hp > 0.01 ) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * ( b->hp - 0.01 ) , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身血量 
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 2 , 1 , 1 , b->shenfen , b->goal , c->position , 2 , 0); // 200%攻击力法术直伤
		if ( c->inti[1] >= 8 ) // 达到8层燃烧时 
		{
			c->inti[1] = 0 ;
			print_all ("↑→↓↑→\n");
			c->inti[3] = 4 ;
			c->inti[2] += 3 ; // 每次进入时获得三层融火 
			c->inti[0] = 1 ; // 进入完全燃烧 
			clear_all_debuff ( a , b->shenfen , -1 ) ;
			
			for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)
			{
				add_buff_xitong(a, "燃烧减疗" , 21, -1, 5, 
				"struct skills", *c, "shenfen" , j, "zhengfu", -1, "qingchu", 0, "hanshu_buff", player_skills3_2_detreatment);
				xunzhao_list (& (a->play[ j ].list) , -12 , 0 , &success); // 若处于灼燃爆发 
				if ( success ) player_skills3_2_huoruo (a , b , c , j); // 则额外添加火弱 
			}
			print_all ("@s进入额外回合\n",b->name);
			b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//			a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
		}
	}
	c->inti[5] = 0 ; // 退出技能期间 
	if (c->inti[6])
	{
		c->inti[6] = 0 ; // 进入额外回合 
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//		a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
	}
}
void playskills3_2_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff   i 为敌人进入的位置 
	if ( a->play[ b->buff.inti[0]].skills[ b->buff.inti[1]].inti[0])
	{
		add_buff_xitong(a, "燃烧减疗" , 21, -1, 5, 
		"buff", b->buff, "shenfen" , i, "zhengfu", -1, "qingchu", 0, "hanshu_buff", player_skills3_2_detreatment);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}
void player_skills3_2_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_2展示  
	if ( c->inti[0]) 
	{
		if(c->inti[1] < 4) print_all ("完全燃烧剩余回合: @d 熔火能量: @d 完全燃烧: @d ",c->inti[3],c->inti[2],c->inti[1]);
		else print_all ("完全燃烧剩余回合: @d 熔火能量: @d 完全燃烧已充满 ",c->inti[3],c->inti[2]);
	}
	else print_all ("目前未处于完全燃烧状态,完全燃烧层数: @d ",c->inti[1]);
}
void player_skills3_2_cause_fakang (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_2无视法抗 
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] && c->type_damage == 2 && a->play[c->target_damage].value[2] > 0 ) 
	{
		float i = 0.2;
		int success = 0 ;
		xunzhao_list (& (a->play[ c->target_damage ].list) , -12 , 0 , &success) ; // 处于灼燃冷却期间 
		if ( success ) i += 0.15 ;
		xunzhao_bedamage (& (a->play[ c->target_damage ].bedamage) , b->buff.id , 500 , &success); // 有火弱点 
		if ( success ) i += 0.15 ;
		xunzhao_list ( & (a->play[ b->buff.shenfen ].list) , b->buff.id , 0 , &success); // 有list的强化 
		if ( success ) i += 0.5 ;
		c->fakang -= a->play[c->target_damage].value[2] * i ;
	}
	b->next->hanshu (a , b->next , c);
}
void player_skills3_2_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 3_2 攻击力增加 
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]) c->magnification_ride += 0.5; 
	b->next->hanshu (a , b->next , c); 
}
void player_skills3_2_add_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 2000 50%增伤和条件法术转损伤 
	if (a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]) c->add_damage += 0.5 ;
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] && c->type_direct_damage == 1 && c->type_damage == 2 && c->sum > 0 ) // 燃烧 直伤 法术 有伤害 
	{
		int success = 0 ;
		xunzhao_bedamage (& (a->play[ c->target_damage ].bedamage) , b->buff.id , 500 , &success); 
		if (success) // 有火弱 
		{
			float sum = c->sum ;
			if(c->skills != b->buff.skills ) sum /= 0.5 ; // 非本技能伤害来源 造成的损伤减半 
			player_skills3_2_sunshang (a , &(a->play[b->buff.shenfen]) , &(a->play[b->buff.shenfen].skills[b->buff.skills]), c->target_damage, sum);
		}
	}
}
void player_skills3_2_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 50%减伤 position = 1000
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]) c->reduce_damage *= 0.5 ; // 燃烧期间50%减伤
	b->next->hanshu (a , b->next , c);
}
void player_skills3_2_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // 免控 position = 1000
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] && beaddbuff_kongzhi_success ( c ) ) c->success = 0 ; 
	if ( b->next != NULL ) b->next->hanshu (a , b->next , c);
}
void player_skills3_2_attribute_huihe (struct assemble *a , struct attribute_huihe *b) {  // 3_2 回合开始  position = 8000
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	if ( i[0]) // 处于燃烧期间 
	{
		i[3] -- ; // 回合数减1 
		if ( !i[3]) // 归0时 
		{
			i[0] = 0 ; // 退出燃烧状态 
			i[4] = -1 ; // 重新结算额外回合，其实此时已经意识到在第五回合计算前可以提前打出这个额外回合，但会导致本回合没有了，那既然这样就刷新一下吧 
			print_all ("已退出完全燃烧状态\n"); 
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void playskills3_2_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills3_2_1;
	c->id = 3021; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills3_2_showskills ;
	c->inti[0] = 0 ; // 0表示未进入完全燃烧状态 
	c->inti[1] = 4 ; //完全燃烧层数 
	c->inti[2] = 0 ; //熔火能量层数 
	c->inti[3] = 0 ; //完全燃烧状态剩余回合数 
	c->inti[4] = -1 ; //额外回合是否生效 
	c->inti[5] = 0 ; //是否处于技能期间 ，使得能不能在技能期间最后进入额外回合 
	c->inti[6] = 0 ; //是否能在技能期间进入额外回合 
	
	add_buff_xitong(a, "完全燃烧期间无视法抗" , 25, -1, 4, 
	"struct skills", *c, "qingchu", 0, "check", 0, 
	"hanshu_buff", player_skills3_2_cause_fakang);
	
	add_buff_xitong(a, "完全燃烧期间50%攻击力提升" , 10, -1, 5, 
	"struct skills", *c, "qingchu", 0, "zhengfu", 1, "check", 0, 
	"hanshu_buff", player_skills3_2_parametersum);
	
	add_buff_xitong(a, "完全燃烧50%增伤和转伤" , 14, -1, 4, 
	"struct skills", *c, "qingchu", 0, "check", 0, 
	"hanshu_buff", player_skills3_2_add_damage);
	
	add_buff_xitong(a, "完全燃烧期间50%减伤" , 16, -1, 4, 
	"struct skills", *c, "qingchu", 0, "check", 0, 
	"hanshu_buff", player_skills3_2_be);
	
	add_buff_xitong(a, "完全燃烧期间免疫控制" , 0, -1, 6, 
	"struct skills", *c, "zhengfu", 1, "check", 0, "position", 1000, 
	"hanshu_buff", player_skills3_2_beaddbuff, "assemble", "beaddbuff");
	
	add_buff_xitong(a, "完全燃烧结算" , 0, -1, 5, 
	"struct skills", *c, "check", 0, "position", 8000, 
	"hanshu_buff", player_skills3_2_attribute_huihe, "assemble", "begin");
	
	add_buff_xitong(a, "流萤变身器的初始添加Buff" , 0, -1, 4, 
	"struct skills", *c, "hanshu_buff", playskills3_2_beginbeaddbuff, "check", 0, "assemble", "assemble_beginbeaddbuff");
}

int time_all_debuff_beone ( struct buff *buff, int j ) { // buff_p->time = 1 ;   函数的一格参数 
	if ( buff->zhengfu == j && buff->qingchu && buff->time > 0 ) 
	{
		buff->time = 1;
		return 1;
	}
	return 0;
}
static void player_skills3_3_bufftime (int *min_time, int *sum, int *sum_i, int time, int i){ //  简化代码所用 
	if ( *min_time > time ) sum_i[0] = i , *sum = 1 , (*min_time) = time ;
	else if ( *min_time == time ) sum_i[*sum] = i , (*sum) ++ ;
}
static void player_skills3_3_adddebuff (struct assemble *a , struct attribute *b , struct skills *c) { // 对玩家添加一个负面buff 简化代码所用 
	int success = 0 ;
	struct buff p5; 
	int min_time = 3 , sum = 0 , sum_i[6];
	struct bedamage *p4 = xunzhao_bedamage (& (a->play[ b->shenfen ].bedamage) , c->id , 500 , &success); 
	player_skills3_3_bufftime (&min_time, &sum, sum_i, success * p4->buff.time, 0);
	for ( int i = 0 ; i < 3 ; i ++ )
	{
		struct parametersum * p2 = xunzhao_parametersum (& (a->play[ b->shenfen ].parametersum[ i ]) , c->id , 500 , & success ); 
		player_skills3_3_bufftime (&min_time, &sum, sum_i, success * p2->buff.time, i + 1);
	}
	struct cause_damage *p2 = xunzhao_mark_cause_damage(& (a->play[ b->shenfen ].cause) , c->id , 1, 2000 , & success ) ; 
//	if ( success && p2->buff.zhengfu != -1 ) p2 = xunzhao_cause_damage (p2 , c->id , 2000 , &success); //找到另一个的情况 
	player_skills3_3_bufftime (&min_time, &sum, sum_i, success * p2->buff.time, 4);
	struct cause_damage *p1 = xunzhao_cause_damage (& (a->play[ b->shenfen ].be) , c->id , 1000 , &success);
	player_skills3_3_bufftime (&min_time, &sum, sum_i, success * p1->buff.time, 5);
	
	int choose = sum_i[rand()%sum];
	if(choose)
	{
		add_buff_xitong(a, "盘旋1%受到损伤提升" , 19, 3, 3, 
		"struct skills", *c, "floati", 1, 0.01, "qingchu", 0);
		return ;
	}
	for ( int i = 2 ; i >= 0 ; i -- ) if ( choose == i + 1 )
	{
		char name[20];
		if ( i == 0 ) strcpy (name , "盘旋1%减攻");
		else if ( i == 1 ) strcpy (name , "盘旋1%减防");
		else if ( i == 2 ) strcpy (name , "盘旋1%减抗");
		add_buff_xitong(a, name , 10 + i, 3, 3, 
		"struct skills", *c, "floati", 1, -0.01, "qingchu", 0);
		return ;
	}
	if ( choose == 4 )
	{
		add_buff_xitong(a, "盘旋1%造成伤害减少" , 14, 3, 4, 
		"struct skills", *c, "floati", 1, -0.01, "qingchu", 0, "mark", 1);
		return ;
	}
//	struct cause_damage *p1 = xunzhao_cause_damage (& (a->play[ b->shenfen ].be) , c->id , 1000 , &success);
	add_buff_xitong(a, "盘旋1%易伤" , 15, 3, 3, 
	"struct skills", *c, "floati0", 0.01, "qingchu", 0);
}
void player_skills3_3_zhencause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_3 100%真伤增伤 position=2000
	if ( c->type_damage == 3 ) c->add_damage += 1 ; // 真伤增伤 
	b->next->hanshu (a , b->next , c);
}
void player_skills3_3_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills3级技能_第3个_等级1
	int success = 0 ;
	struct buff p5; 
	c->cd = 3;
	if ( b->hp > 0.11 ) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.1 , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身10%血量 
	else if ( b->hp > 0.01 ) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * ( b->hp - 0.01 ) , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; 
	print_all("@s 清除所有敌人正面效果\n" , b->name);
	for ( int j = 1 ; j < 6 ; j ++ ) if (a->play[ j ].die != 1) clear_all_debuff ( a , j , 1 ) ;
	
	add_buff_xitong(a, "盘旋100%真伤增伤" , 14, 3, 4, 
	"struct skills", *c, "mark", 2, "inti2", 0x34, "floati0", float(1));
	
	for ( int j = 1 ; j < 6 ; j ++ ) if (a->play[ j ].die != 1)
	{
		int sum = 0 ;
		if(add_buff_xitong(a, "盘旋50%易伤" , 15, 3, 4, 
			"struct skills", *c, "shenfen" ,j , "floati", 1, 0.5, "qingchu", 0) == 1) sum ++ ;
		for ( int i = 0 ; i < 3 ; i ++ )
		{
			char name[20];
			if ( i == 0 ) strcpy (name , "盘旋50%减攻");
			else if ( i == 1 ) strcpy (name , "盘旋50%减防");
			else if ( i == 2 ) strcpy (name , "盘旋50%减抗");
			if(add_buff_xitong(a, "" , 10 + i, 3, 4, 
			"struct skills", *c, "shenfen", j, "floati", 1, -0.5, "qingchu", 0) == 1) sum ++ ;
		}
		if(add_buff_xitong(a, "盘旋50%造成伤害减少" , 14, 3, 4, 
			"struct skills", *c, "shenfen" ,j , "floati", 1, -0.5, "qingchu", 0) == 1) sum ++ ;
		if(add_buff_xitong(a, "盘旋50%受到损伤提升" , 19, 3, 4, 
			"struct skills", *c, "shenfen" ,j , "floati", 1, 0.5, "qingchu", 0) == 1) sum ++ ;
		
		add_bedamage ( a , j , NULL , 1000 , 0 , 0 , 0); // 造成神经损伤
		add_bedamage ( a , j , NULL , 1000 , 4 , 0 , 0); // 造成凋亡损伤
		if ( sum )
		{
			add_cause_damage_max (a , ( tiqucanshu (a , b->shenfen , 0) * 1.5 + a->play[ j ].value[3] * 0.05 ) * sum , 
			1 , 1 , b->shenfen , j , c->position , 3 , 0) ;
//			150%攻击力和目标5%最大生命值 乘 次数 
			player_skills3_3_adddebuff (a , b , c) ; // 对玩家添加一个负面buff 
		}
	}
	player_skills3_3_adddebuff (a , b , c) ; // 对玩家添加一个负面buff 
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//	a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
}
void player_skills3_3_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // 检测被添加负面 position = 500
	if ( c->buff.zhengfu == -1 ) // 被添加负面buff 
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
		int goal = c->buff.laiyuan ; // 对添加Buff来源 
		if (goal == b->buff.shenfen || !check_goal (a , goal , b->buff.shenfen)) 
			goal = rand_tiqu_mubiao ( a ) ; // 来源不能时随机 
		int success = 0 ;
		xunzhao_mark_cause_damage(& ( a->play[ b->buff.laiyuan ].cause) , b->buff.id , 2, 2000 , & success ) ; 
		if ( !success && i[1] != a->huihe && a->play[b->buff.shenfen].skills[b->buff.skills].cd ) // 找不到真伤增伤buff 且技能处于cd 
		{
			i[1] = a->huihe ; // 限制每回合触发一次 
			a->play[b->buff.shenfen].skills[b->buff.skills].cd = 0; // cd归0 
		}
		if(goal) // 伤害目标正确 
			add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 0) * 3 , 1 , 0 , b->buff.shenfen , goal , b->buff.skills , 3 , 0) ;
//		300% 攻击力的真伤附伤 
		if ( c->buff.qingchu ) // 该负面buff可清除 
		{
			i[0] ++ ;
			if ( i[0] >= 6 && i[2] != a->huihe && a->play[b->buff.shenfen].skills[b->buff.skills].cd ) // 计数达到6个 且技能处于cd 
			{
				i[2] = a->huihe ; // 限制每回合触发一次 
				a->play[b->buff.shenfen].skills[b->buff.skills].cd = 0;
				for ( int i1 = 0 ; i1 < a->play[b->buff.shenfen].skillsmax ; i1 ++ ) 
					if ( a->play[b->buff.shenfen].skills[ i1 ].cd > 0 ) 
						a->play[b->buff.shenfen].skills[ i1 ].cd -- ; // 减所有技能1cd 
				time_all_debuff (a , b->buff.shenfen , -1 , time_all_debuff_beone); // 使自身所有可清除负面buff持续时间大于0的改为1 
			}
		}
		if ( b->buff.id != c->buff.id ) // 如果不是此技能添加负面buff 
		player_skills3_3_adddebuff (a , &(a->play[b->buff.shenfen]) , &(a->play[b->buff.shenfen].skills[b->buff.skills])); // 对玩家添加一个负面buff 
	}
	if ( b->next != NULL ) b->next->hanshu (a , b->next , c);
}
void playskills3_3_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills3_3_1;
	c->id = 3031; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 0 ; // 被添加负面计数 
	c->inti[1] = -1 ; // 被负面添加buff的反击检测buff条件使此技能cd归0 
	c->inti[2] = -1 ; // 累计负面达到6个时触发的cd归0 和 负面持续为1 
	
	add_buff_xitong(a, "盘旋检测被添加负面" , 0, -1, 6, 
	"struct skills", *c, "position", 500, "zhengfu", 1,  
	"hanshu_buff", player_skills3_3_beaddbuff, "check", 0, "assemble", "beaddbuff");
}

// 在写到2_16 增加了 add_buff_xitong 大修改之后，添加了下面技能 
void player_skills3_4_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_4展示  
	if (c->inti[0] > 0 )
	{
		print_all ("弹药余量: @d ", c->inti[0]);
	}
	int success = 0 ;
	struct cause_damage *p2 = xunzhao_cause_damage (& (a->play[b->shenfen].be) , c->position , 3100 , &success ); 
	if(p2->buff.floati[0] > 0) 
	print_all ("魂灵之影剩余血量百分比: @f ", p2->buff.floati[0]);
	if(p2->buff.inti[1]) print_all ("无视防御层数: @d ", c->inti[1]);
//	print_all ("魂灵之影剩余血量百分比: @f 剩余层数: @d", p2->buff.floati[0], int(p2->buff.floati[0] / 2) + (int(p2->buff.floati[0] / 2) != p2->buff.floati[0] / 2));
}
void player_skills3_4_1_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position = 500
	int success = 0 ;
	struct cause_damage *p2 = xunzhao_cause_damage (& (a->play[b->buff.shenfen].be) , b->buff.id , 3100 , & success ); 
	if(success) 
	{ // 有护盾时
		if(b->buff.inti[0]) c->magnification_ride += 2; // 防御力增加200% 
		else c->magnification_add += 50; // 法抗增加50点 
	}
	else cuowu(b->buff.id);
	b->next->hanshu (a , b->next , c);
}
static float player_skills3_4_1_zhadanjiance (struct assemble *a, float *p1, int *p2, int j, int skills){ // 炸弹检测 
	if(a->play[j].die || a->play[j].hp <= 0) return -1;
	p2[0]++; // 记录人数 
	int success = 0 ;
	struct list *p = xunzhao_list ( &(a->play[j].list) , 3041 , 0 , &success);
	if(success) return 1 + !(p->buff.storey - 1); // 2改1，1改2 实现 1 2 0 -1 的排序方式 
	else return 0;
}
static void player_skills3_4_cause (struct assemble *a , struct attribute *b , struct skills *c , int goal , float beilv , int direct) { // 3_4 造成伤害 简化代码所用
	struct cause_damage_transfer e; 
	float value =  tiqucanshu (a , b->shenfen , 0) * beilv;
	if ( add_cause_damage (a , &e , value , 1 , direct , b->shenfen , goal , c->position , 1 , 0 ) ) // 物理  
	{
//		if(a->play[goal].additional[1] > 0) 
		e.defense -= a->play[goal].value[1] * 0.2 * c->inti[1]; // 无视目标 0.2 * inti[1] * 基础防御力 
		a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
		if (e.dead) c->inti[1] ++; // 击杀目标增加一层无视防御buff 
	}
}
static void player_skills3_4_1_boom(struct assemble *a , struct attribute *b , struct skills *c , int goal){ // 炸弹爆炸
	int success = 0 ;
	struct list *p = xunzhao_list ( &(a->play[goal].list) , 3041 , 0 , &success); 
	if(success && p->buff.storey >= 2) 
	{
		clear_list(p);
		for (int diffuse = goal - 1; diffuse <= goal + 1; diffuse ++) 
		{ // 打三 
			int j = diffuse;  
			if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - goal))) if(a->play[j].die != 1)
			{
				add_buff_xitong(a, "眩晕" , 1, 1, 2, "struct skills", *c, "shenfen", j);
				player_skills3_4_cause (a , b, c, j, 2.5, 0); // 250% 物理附伤 
			} 
		}
	}
}
static void player_skills3_4_1_addboom(struct assemble *a , struct attribute *b , struct skills *c , int goal, int storey){ // 添加炸弹 goal == 0 时表示随机 
	if(!goal) // 表示优先向一个没有炸弹的单位添加
	{
		float p1[6]; // 0表示有或死亡，1表示没有该 buff 
		int p2[6] = {0};
		enemy_condition_sort(a, p1, p2, c->id, player_skills3_4_1_zhadanjiance);
		if(p1[p2[1]] == -1) return; // 无人存活 
		else if(p1[p2[1]] == p1[p2[p2[0]]]) goal = p2[rand() % p2[0] + 1]; // 最大值和非-1的最小值相等，返回其中随机之一 
		else 
		{
			int sum = 1;
			for(int i = 2 ; i <= 5 ; i ++)
			{
				if(p1[p2[i]] == p1[p2[1]]) sum++;
				else break;
			}
			goal = p2[rand() % sum + 1]; // 返回最大值的其中之一 
		}
	}
	add_buff_xitong(a, "炸弹" , 0, -1, 6, // 添加炸弹 
	"struct skills", *c, "storeymax" , 2, "storey", storey, "shenfen", goal, "zhengfu", -1, "assemble", "list");
	if(storey == 1) // 添加1层时，表示是 魂灵之影 的攻击 
		player_skills3_4_cause (a , b, c, goal, 2, 1); // 200% 物理直伤 
}
static int player_skills3_4_1_chooseskills (struct assemble *a , struct attribute *b , struct skills *c) { // 3_4 技能选择 返回选择 
	int max = 2;
	int i_length[ max ] = { 0 } , i_width[ max ] = { 0 } , i_succes[ max ] = { 0 } , weiji = -2 ;
	char skillsname[][9] = {"执行攻击", "结束技能"}; 
	while  ( 1 )
	{
		int shibai = 0 ;
		weiji ++ ; // 最多循环两次 
		if ( weiji > 0 ) 
		{
			print_all ("警告，屏幕长度不够！");
			cuowu(c->id);
		}
		int i1 = length_now , i2 = width_now ; // 记录数据 
		a->showenemy.hanshu (a , & (a->showenemy) , 1); // 打印敌人数据 
		player_skills3_4_showskills(a, b, c); // 打印弹药等 
		open_new_line(-1);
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
		else if ( charp1 == 13 ) break ;// 换行 
	}
	gotoxy ( width_begin , length_now ) ;
	return now ;
}
void player_skills3_4_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills3级技能_第4个_等级1
	add_buff_xitong(a, "50%增伤" , 14, 1, 2, "struct skills", *c, "floati", 1, 0.5);
	add_buff_xitong(a, "150%加攻" , 10, 1, 2, "struct skills", *c, "floati", 1, 1.5);
	if(!c->inti[0]) // 没弹药，为首次释放 
	{
		c->inti[0] = 6;
		int success = 0 ;
		struct cause_damage *p2 = xunzhao_cause_damage (& (b->be) , c->id , 3100 , & success ); 
		if(success) 
		{
			
			p2->buff.floati[0] += 4;
			if(p2->buff.floati[0] > 6) p2->buff.floati[0] = 6;
		}
		else cuowu(c->id);
		for(int i = 1; i < 6; i++ ) player_skills3_4_1_addboom(a , b , c , i, 2); // 向所有敌人添加两层炸弹 
		if(success)
		{
			for(int i = 0 ; i < p2->buff.floati[0] / 2 ; i++ ) 
			player_skills3_4_1_addboom(a, b, c, 0, 1); // 随机添加炸弹 
		}
	}
	int choose = 1;
	if(c->inti[0] > 1) 
	{
		choose = player_skills3_4_1_chooseskills(a, b, c);
		if(choose == 1) c->inti[1] += c->inti[0] - 1; // 选择结束技能时，穿防层数增加剩余弹药大于1的层数 
	}
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	player_skills3_4_1_addboom(a , b , c , b->goal, 2); // 添加两层炸弹 
	for(int i = 1; i <= 5; i++ ) if (a->play[ i ].die != 1) player_skills3_4_1_boom(a, b, c, i);
	for(int i = 1; i <= 5; i++ ) if (a->play[ i ].die != 1) // 群体攻击 
	{
		float beilv = 1;
		if(beilv == b->goal) beilv = 1.25;
			player_skills3_4_cause (a , b, c, i, 4 * beilv, 1); // 250% 物理直伤 
			player_skills3_4_cause (a , b, c, i, 2 * beilv, 0); // 250% 物理附伤 
			player_skills3_4_cause (a , b, c, i, 2 * beilv, 0); // 250% 物理附伤 
	}
	if(choose == 1)
	{
		c->inti[0] = 0;
		c->cd = 5; // 技能进入5cd 
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	//	a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
	}
	else c->inti[0]--; // 减少一颗弹药 
}
void player_skills3_4_1_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 3_4_1回合开始 position = 100
	int success = 0 ;
	struct cause_damage *p2 = xunzhao_cause_damage (& (a->play[b->buff.shenfen].be) , b->buff.id , 3100 , &success ); 
	if(success)
	{
		for(int i = 0 ; i < p2->buff.floati[0] / 2 ; i++ ) 
		player_skills3_4_1_addboom(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills], 0, 1); // 随机添加炸弹 
	}
	else cuowu(b->buff.id);
	b->next->hanshu (a , b->next);
}
void playskills3_4_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills3_4_1;
	c->id = 3041; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 0; // 剩余弹药，为0时表示下次为首次释放 
	c->inti[1] = 0; // 击杀个数，也是无视防御层数 
	c->showskills = player_skills3_4_showskills ;
	
	add_buff_xitong(a, "魂灵之影" , 22, -1, 6, 
	"struct skills", *c, "qingchu", 0, "floati", 1, float(2), "check", 0, "position", 3100, "inti2", 0); // "inti2"  0  取消自毁 
		
	add_buff_xitong(a, "魂灵之影回合开始时攻击" , 0, -1, 6,  
	"struct skills", *c, "position", 100, "zhengfu", 1, 
	"hanshu_buff", player_skills3_4_1_attribute_huihe, "check", 0, "assemble", "begin");
	
	add_buff_xitong(a, "魂灵之影的防御力增加" , 11, -1, 6, 
	"struct skills", *c, "zhengfu", 1, "qingchu", 0, "inti", 1, 1, 
	"hanshu_buff", player_skills3_4_1_parametersum, "check", 0);
	add_buff_xitong(a, "魂灵之影的法抗增加" , 12, -1, 6, 
	"struct skills", *c, "zhengfu", 1,  "qingchu", 0, "inti", 1, 0, 
	"hanshu_buff", player_skills3_4_1_parametersum, "check", 0);
}

static int player_skills3_5_chooseskills (struct assemble *a , struct attribute *b , struct skills *c) { // 3_5 技能选择 返回选择 
	while(1)
	{
		int max = 3;
		color(14); // 黄色 
		char charp1;
		int i_length[ max ] = { 0 } , i_width[ max ] = { 0 } , i_succes[ max ] = { 0 } , weiji = -2 ;
		char skillsname[][21] = {"创生·血棘渡亡(扩散)", "灾厄·弑魂焚诏(强化)", "支柱·死星天裁(弹射)"}; 
		while  ( 1 )
		{
			int shibai = 0 ;
			weiji ++ ; // 最多循环两次 
			if ( weiji > 0 ) 
			{
				print_all ("警告，屏幕长度不够！");
				cuowu(c->id);
			}
			int i1 = length_now , i2 = width_now ; // 记录数据 
			a->showenemy.hanshu (a , & (a->showenemy) , 1); // 打印敌人数据 
			if(!weiji || c->inti[9] == 4) // c重新打印或选择4毁伤进入额外回合时，打印玩家信息 
				print_all ("玩家血量剩余 @f \n", a->play[0].hp * tiqucanshu (a , 0 , 3));
			c->showskills(a, b, c); // 展示技能信息 
			open_new_line(-1);
			for ( int j = 0 ; j < max ; j ++ ) 
			{
				i_length[ j ] = length_now ;
				i_width[ j ] = width_now ;
				i_succes[j] = 1;
				if(j == 2 && c->inti[2] <= 0)
				{
					i_succes[j] = 0;
					print_all("    @d: @s (毁伤不足)\n", j + 1 , skillsname[j]);
				}
				else if(j == 0 && c->inti[5]) print_all("    @d: @s  buff: @d\n", j + 1 , skillsname[j], c->inti[5]);
				else print_all("    @d: @s\n", j + 1 , skillsname[j]);
				if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
				{
					shibai = 1 ;
					produce_big_broder_1 ();
					break ;
				}
			}
			if ( shibai ) continue ;
			print_all("选择功能(通过ws上下移动)，输入换行进行确定\n");
			if ( length_now < i1 ) // 检测到下一页 
			{
				produce_big_broder_1 ();
			}
			else break ;
		}
		color(color_now);
		int now = 0 ;
		while (1) 
		{
			charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
			if(!keyboard_move_success_sw(charp1, &now, 3, i_succes));
			else if ( charp1 == 't' ) // 进入菜单 
			{ 
				// 进入菜单
				menu_from_fight ( a ) ; 
				break ;
			}
			else if ( charp1 == 13 ) break ;// 换行 
		}
		if ( charp1 == 13 ) // 换行
		{
			gotoxy ( width_begin , length_now ) ;
			return now ;
		}
	}
}
static float player_skills3_5_cause (struct assemble *a , struct attribute *b , struct skills *c, float beilv, int goal, int direct) { // 3_5 造成伤害 简化代码  
	struct cause_damage_transfer e; 
	if ( add_cause_damage (a, &e, tiqucanshu (a, b->shenfen, 0) * beilv, 1, direct, b->shenfen, goal, c->position, 1, 0)) // 物理伤害 
	{
		if(b->hp >= 0.5) e.defense -= a->play[goal].value[1] / 2; // 血量达到50%时，无视目标50%基础防御力 
		a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
		if (c->inti[5]) // 有技能1的buff时 
		{
			add_bedamage ( a , goal , NULL , e.sum / 2 , 1 , 0 , 0); // 造成侵蚀损伤
			if(live_enemy_number(a) == 1) // 只有一个敌人时 
			{
				int success;
				xunzhao_list(& (a->play[ goal ].list) , -13 , 0 , &success); // 不处于撕裂损伤冷却期间 
				if (!success) add_bedamage ( a , goal , NULL , e.sum / 2 , 1 , 0 , 0); // 造成撕裂损伤
			}
		}
	}
	return e.sum; // 返回伤害量 
}
static void player_skills3_5_zibao(struct assemble *a , struct attribute *b , struct skills *c){ // 3_5 自爆 
	print_all("众星俱焚\n");
	int die = 0;
	if(b->hp <= 0) // 没血了，说明是被打出状态的 
	{
		a->play[b->shenfen].hp = 0.5;
		a->play[b->shenfen].die = 0;
		die = 1;
	}
	float beilv = (9.6 + 0.2 * c->inti[4]) * (1 + 0.1 * (6 + c->inti[0] - c->inti[3])) / live_enemy_number(a); // 每经过1回合，自爆倍率增加10% 
	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) player_skills3_5_cause(a, b, c, beilv, j, 1);
	
	
	c->inti[3] = -1;
	c->inti[5] = c->inti[6] = c->inti[7] = c->inti[8] = 0; // 剩余回合数  技能12的buff 技能2累计层数 反击 一律归0 
	int huozhong = c->inti[4] + 3;
	if(huozhong > 12) huozhong = 12;
	c->inti[1] += huozhong;
	c->inti[0] ++; // 记录一次 退出状态次数 
	if(!die)
	{
		if(c->inti[9] == 4 && !die) // 最后是释放4毁伤 
		{
			print_all ("@s进入额外回合\n",b->name);
			b->additional.hanshu(a, &(b->additional)); // 获得一个额外回合 
		}
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	}
}
static void player_skills3_5_fanji(struct assemble *a , struct attribute *b , struct skills *c){ // 3_5 自爆 
	if (c->inti[8]) // 执行反击 
	{
		int *i = c->inti;
		print_all("铭记，痛楚！\n");
		i[8] = 0;
		i[6] = i[7];
		for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) // 全体攻击 
			player_skills3_5_cause(a, b, c, 2.5 + 0.2 * i[4] + i[6] * 0.2, j, 1);
		for ( int j = 0 ; j < 4 ; j ++ ) if(live_enemy_number(a)) // 4次弹射 
			player_skills3_5_cause(a, b, c, 1.5 + 0.2 * i[4] + i[6] * 0.2, rand_tiqu_mubiao(a), 0);
		i[7] = 0; // 清空累计层数 
		unit_hpmax_percentage(a, b->shenfen, 0.2); // 每次释放技能后恢复20%最大生命值
	}
	if(!c->inti[3]) player_skills3_5_zibao(a, b, c); // 剩余回合数为0时，自爆退出 
}
void player_skills3_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills3级技能_第5个_等级1
	player_skills3_5_fanji(a, b, c); // 由于有刻律类似的双重技能释放，因此要在释放技能处检测一次反击 
	if(c->inti[3] > 0) // 变身期间 
	{
		c->inti[3]--; // 回合数减1 
		c->inti[9] = player_skills3_5_chooseskills (a, b, c); // 获取选择 
		if(c->inti[9] == 0)
		{
			c->inti[5] = 2; // 记录buff 
			c->inti[2] += 2; // 获得两点毁伤 
			if(c->inti[2] > 12) c->inti[2] = 12; 
			b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
			if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
			if(rand()%2) print_all("空壳而已\n");
			else print_all("徒有灵魂\n");
			for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
			{ // 打三 
				int j = diffuse;  
				if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
					player_skills3_5_cause(a, b, c, 5 + 5 * (j == b->goal) + 0.2 * c->inti[4] , j, 1 );
			}
		}
		else if(c->inti[9] == 1)
		{
			print_all("以血，淬火！\n");
			c->inti[8] = 1; // 记录持有反击 
			c->inti[7] = 4; // 初始有4层 
			c->inti[2] += live_enemy_number(a); // 获得敌人数目的毁伤 
			if(c->inti[2] > 12) c->inti[2] = 12; 
			for ( int i = 0 ; i < 5 ; i ++ ) if ( b->bedamage_parametersum[ i ]) b->bedamage_parametersum[ i ] = 0 ; // 清除损伤 
		}
		else if(c->inti[9] == 2)
		{
			if(rand()%2) print_all("烈阳  撕裂长空\n");
			else print_all("余烬  来世破晓\n");
			int cishu = 0;
			if(c->inti[2] >= 4)
			{
				c->inti[2] -= 4;
				cishu = 4;
				c->inti[9] = 4; // 记录释放的4毁伤技能 
			}
			else cishu = c->inti[2], c->inti[2] = 0;
			float value = 0;
			for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) value += player_skills3_5_cause(a, b, c, 4 + 0.2 * c->inti[4], j, 1);
			for ( int j = 0 ; j < 2 * cishu ; j ++ ) if(live_enemy_number(a)) // 弹射 
				value += player_skills3_5_cause(a, b, c, 2 + 0.2 * c->inti[4], rand_tiqu_mubiao(a), 0); // 附伤 
			if(cishu == 4)
			{
				float beilv = (12 + 0.2 * c->inti[4]) / live_enemy_number(a);
				for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) value += player_skills3_5_cause(a, b, c, beilv, j, 1);
				int goal = enemy_hp_panding(a);
				if(goal != -1 && value > 0) add_cause_damage_max (a , value * 0.36 , 1 , 0 , b->shenfen , goal , c->position , 3 , 0); // 造成伤害量36%的真伤附伤 
			}
		}
		unit_hpmax_percentage(a, b->shenfen, 0.2); // 每次释放技能后恢复20%最大生命值 
		if(c->inti[5] > 0) c->inti[5]-- ; // 技能1 buff结算 
		if(c->inti[6]) c->inti[6] = 0 ; // 技能2 buff结算 
		if(!c->inti[3] && c->inti[9] == 1 && c->inti[8]) player_skills3_5_zibao(a, b, c); // 没有额外回合时，释放自爆  最后释放反击除外，要等反击触发后再自爆 
		else if(c->inti[9] == 4) player_skills3_5_1(a, b, c); // 再释放一次此技能 
	}
	else // 非变身期间 
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		diffuse_cause_damage_3 (a , b->shenfen , c->position , 4 , 2 , 1 , b->goal , 1); // 主目标 4 副目标 2 直伤  物理 
		c->inti[1] += 2;
		if(c->inti[1] >= 12)
		{
			print_all("燃尽此生\n");
			if(rand()%2) print_all("\n");
			else print_all("\n");
			c->inti[1] -= 12; 
			c->inti[3] = 6 + c->inti[0];
			c->inti[2] += 4;
			if(c->inti[2] > 12) c->inti[2] = 12; 
			clear_all_debuff ( a , b->shenfen , -1 ) ; // 清除所有可清除负面 
			time_all_debuff (a , b->shenfen , 1 , time_all_debuff_minus); // 延长所有可清除正面Buff 一回合 
			player_skills3_5_1(a, b, c); // 进入牛逼状态首回合 
//			回合首次进入时会打印两次敌人信息
//			技能2出bug cuowu(c->id)了 
		}
	}
}
void player_skills3_5_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // 检测被添加buff position = 1000
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	if(i[3] < 0) // 非变身期间 
	{
		if ( c->buff.zhengfu == 1 && c->buff.qingchu == 1) 
		{
			a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1]++; // 被添加可清楚正面buff时 获得一点火种 
		}
	}
	else if ( c->buff.zhengfu == -1 && c->buff.qingchu == 1) c->success = 0 ; // 变身期间免疫可清楚负面 
	if ( b->next != NULL ) b->next->hanshu (a , b->next , c);
}
void player_skills3_5_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_5 直伤检测 和减伤 position = 1000
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	if (c->type_direct_damage) 
	{
		if(i[3] < 0) a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1]++; // 非变身期间 受到直伤时 获得一点火种 
		else if(i[8]) i[7]++; // 反击期间叠加层数 
	}
	if(i[8]) c->reduce_damage *= 0.25; // 反击期间75%减伤 
	b->next->hanshu (a , b->next , c);
}
void player_skills3_5_choose (struct assemble *a , struct attribute_huihe *b) { // 3_5 的强制修改选择技能 position = 999 
	if(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[3] >= 0)
	{
		if(b->next->buff.id != -1 || b->next->buff.position != 1000) cuowu(b->buff.id);
//		print_all("轮回之中不能改变选择\n");
		a->play[b->buff.laiyuan].choose = b->buff.skills;
		if(b->next->next != NULL)b->next->next->hanshu (a , b->next->next); // 跳过玩家选择技能 
	}
	else b->next->hanshu (a , b->next);
}
void player_skills3_5_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 3_5 反击时间段 5500
//	int *i = a->play[b->buff.laiyuan].skills[b->buff.skills].inti;
//	if (i[8]) // 执行反击 
//	{
//		print_all("铭记，痛楚！\n");
//		i[8] = 0;
//		i[6] = i[7];
//		for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) // 全体攻击 
//			player_skills3_5_cause(a, &a->play[b->buff.laiyuan], &a->play[b->buff.laiyuan].skills[b->buff.skills], 
//				2.5 + 0.2 * i[4] + i[6] * 0.2, j, 1);
//		for ( int j = 0 ; j < 4 ; j ++ ) if(live_enemy_number(a)) // 4次弹射 
//			player_skills3_5_cause(a, &a->play[b->buff.laiyuan], &a->play[b->buff.laiyuan].skills[b->buff.skills], 
//				1.5 + 0.2 * i[4] + i[6] * 0.2, rand_tiqu_mubiao(a), 0);
//		i[7] = 0; // 清空累计层数 
//		unit_hpmax_percentage(a, b->buff.shenfen, 0.2); // 每次释放技能后恢复20%最大生命值
////	 各种台词还没打呢 
//	}
	player_skills3_5_fanji(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills]);
	if(a->play[b->buff.shenfen].skills[b->buff.skills].inti[3] > 0) time_all_debuff (a , b->buff.shenfen , 1 , time_all_debuff_minus); // 延长所有可清除正面Buff 一回合 
	b->next->hanshu (a , b->next);
}
void player_skills3_5_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 3_5 四维数值 
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		if (i[3] >= 0) 
		{
			if(b->buff.inti[0] == 0) c->magnification_ride += 1 + 0.25 * i[0]; // 攻击力 
			else if(b->buff.inti[0] == 3) c->magnification_ride += 2.7; // 生命上限 
			else c->magnification_ride += 1 + 0.2 * (6 + i[0] - i[3]); // 双抗 
		}
	}
	b->next->hanshu (a , b->next , c); 
}
void player_skills3_5_add_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 2000 增伤 
	if (a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[3] >= 0) 
		c->add_damage += 0.5 + 0.1 * a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[6] ; // 增伤 + 反击的额外增伤 
	b->next->hanshu (a , b->next , c);
}
void player_skills3_5_treatment(struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 3_5 position = 500 受治疗提升 
	if(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[3] >= 0 && a->play[b->buff.shenfen].hp <= 0.5) c->magnification_ride += 0.5; // 血量低于50%时受治疗提升 
	b->next->hanshu (a , b->next , c);
}
void player_skills3_5_revive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_5 复活自爆 position = 4500 
	if (c->dead) 
	{
		if(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[3] >= 0)
		{
			c->dead = 0;
			player_skills3_5_zibao(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills]); // 触发自爆 
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void player_skills3_5_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_5展示 
	if (c->inti[3] < 0) print_all ("火种个数: @d  轮回次数: @d ", c->inti[1], c->inti[0]);
	else if(c->inti[3]) print_all ("回合剩余: @d  毁伤: @d ", c->inti[3], c->inti[2]);
	else print_all ("最后一回合  毁伤: @d ", c->inti[2]);
}
void playskills3_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills3_5_1;
	c->id = 3051; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 0; // 退出状态次数 
	c->inti[1] = 6; // 火种个数
	c->inti[2] = 0; // 毁伤个数
	c->inti[3] = -1; // 剩余额外回合个数  大于0时表示处于变身期间  可计算出经过回合数 
	c->inti[4] = 0; // 期间累计释放技能3次数  得出后续倍率加成和结束后的额外火种 
	c->inti[5] = 0; // 技能1的buff  为0时表示没有 
	c->inti[6] = 0; // 技能2的buff  为0时表示没有 
	c->inti[7] = 0; // 技能2的累计叠层 
	c->inti[8] = 0; // 是否持有反击 
	c->inti[9] = 0; // 记录选择技能 012 代表3个技能，若释放4毁伤的技能3时，c->inti[9]改为4 
	c->showskills = player_skills3_5_showskills ;
	
	add_buff_xitong(a, "检测被添加buff" , 0, -1, 5, // 非变身期间被添加可清楚正面叠加火种 
	"struct skills", *c, "position", 1000, //  变身期间不能被添加可清除buff 
	"hanshu_buff", player_skills3_5_beaddbuff, "check", 0, "assemble", "beaddbuff");
	
	add_buff_xitong(a, "受到直伤判断" , 0, -1, 5, // 非变身期间受到直伤叠加火种 
	"struct skills", *c, "position", 1000, // 变身期间且反击期间叠加技能2层数 
	"hanshu_buff", player_skills3_5_be, "check", 0, "assemble", "be");
	
	add_buff_xitong(a, "强制选择技能" , 0, -1, 5, 
	"struct skills", *c, "position", 999,
	"hanshu_buff", player_skills3_5_choose, "check", 0, "assemble", "chooseskills");
	
	add_buff_xitong(a, "反击时间段" , 0, -1, 5, // 兼具状态退出时间段判定 
	"struct skills", *c, "position", 5500, 
	"hanshu_buff", player_skills3_5_attribute_huihe, "check", 0, "assemble", "begin");
	
	add_buff_xitong(a, "变身期间死亡检测" , 0, -1, 6, 
	"struct skills", *c, "position", 4500, "zhengfu", 1, 
	"hanshu_buff", player_skills3_5_revive, "check", 0, "assemble", "be"); 
	
	add_buff_xitong(a, "变身期间攻击力提升" , 10, -1, 6, 
	"struct skills", *c, "qingchu", 0, "zhengfu", 1, "check", 0, "inti", 1, 0, 
	"hanshu_buff", player_skills3_5_parametersum);
	
	add_buff_xitong(a, "变身期间防御力提升" , 11, -1, 6, 
	"struct skills", *c, "qingchu", 0, "zhengfu", 1, "check", 0, "inti", 1, 1, 
	"hanshu_buff", player_skills3_5_parametersum);
	
	add_buff_xitong(a, "变身期间法抗提升" , 12, -1, 6, 
	"struct skills", *c, "qingchu", 0, "zhengfu", 1, "check", 0, "inti", 1, 2, 
	"hanshu_buff", player_skills3_5_parametersum);
	
	add_buff_xitong(a, "变身期间生命上限提升" , 13, -1, 6, 
	"struct skills", *c, "qingchu", 0, "zhengfu", 1, "check", 0, "inti", 1, 3, 
	"hanshu_buff", player_skills3_5_parametersum);
	
	add_buff_xitong(a, "变身期间增伤" , 14, -1, 4, 
	"struct skills", *c, "qingchu", 0, "check", 0, "hanshu_buff", player_skills3_5_add_damage);
	
	add_buff_xitong(a, "变身期间受治疗提升" , 21, -1, 5, 
	"struct skills", *c, "qingchu", 0, 
	"hanshu_buff", player_skills3_5_treatment, "check", 0, "assemble", "treatment");
}

static void player_skills3_6_cause (struct assemble *a , struct attribute *b , struct skills *c, float beilv, int goal, int direct) { // 3_6 造成伤害 简化代码  
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * beilv , 1 , direct , b->shenfen , goal, c->position , 2 , 0);
	if(c->inti[2] > 0) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * c->inti[2] * 0.05, 1 , 0 , b->shenfen , goal, c->position , 2 , 0);
}
static void player_skills3_6_zhuiji(struct assemble *a , struct attribute *b , struct skills *c){
	if(b->die) return;
	print_all ("彼岸葬送\n");
	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) player_skills3_6_cause(a , b , c, 2, j, 0);
	unit_hpmax_percentage(a, b->shenfen, 0.25); // 恢复25%最大生命值 
	if(b->hp >= 0.5)
	{
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * b->hp * 0.1 , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身当前10%血量 
		c->inti[2]++;
	}
}
void player_skills3_6_1 (struct assemble *a , struct attribute *b , struct skills *c){
	if(c->inti[1])
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * b->hp * 0.15 , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身当前15%血量 
		for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
		{ // 打三 
			int j = diffuse;  
			if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
			{
				player_skills3_6_cause (a , b , c , 0.75 + 0.75 * (j == b->goal) , j , 1); // 添加受损伤增加  150%攻击力  主目标2倍 
			} 
		}
		if(c->inti[3])
		{
//			print_all ("@s进入额外回合\n",b->name);
			print_all("以掌中之剑，送你一程。\n");	
			c->inti[3] = 0;
			b->additional.hanshu(a, &(b->additional)); // 进入额外回合
		}
	}
	else
	{
		if(rand() % 2) print_all("其势 已成!\n"); 
		else print_all("死兆 将至!\n");
		c->inti[1] = 4; 
		if ( b->hp > 0.26 ) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.25 , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身25%血量 
		else if ( b->hp > 0.01 ) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * ( b->hp - 0.01 ) , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; 
		print_all ("@s进入额外回合\n",b->name);	
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	}
}
void player_skills3_6_treatment(struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 3_6 position = 500 受治疗提升 
	if( a->play[b->buff.shenfen].hp <= 0.5 ) c->magnification_ride += 0.2; // 血量低于50%时受治疗提升 
	b->next->hanshu (a , b->next , c);
}
void player_skills3_6_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_6 检测 position = 1000
	b->next->hanshu (a , b->next , c);
	if(c->sum > 0 && !a->play[b->buff.shenfen].die) 
	{
		int *i = a->play[b->buff.shenfen].skills[b->buff.skills].inti;
		i[0] ++;
//print_all("@d 114514\n",i[0]);
		while(i[0] >= i[4])
		{
			if(kongzhipandaun (a , b->buff.shenfen) == -1) break;
			i[0] -= i[4];
			player_skills3_6_zhuiji(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills]);
		}
	}
}
void player_skills3_6_add_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 2000 增伤 
	if (a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1]) c->add_damage += 0.5; // 增伤
	b->next->hanshu (a , b->next , c);
}
void player_skills3_6_attribute_huihe (struct assemble *a , struct attribute_huihe *b) {  // 3_6 回合开始  position = 8000
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	if (i[1]) // 处于地狱变期间 
	{
		i[1] -- ; // 回合数减1 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void player_skills3_6_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 3_6 生命上限
	c->magnification_ride += a->play[b->buff.shenfen].skills[b->buff.skills].inti[2] * 0.1; // 生命上限 
	b->next->hanshu (a , b->next , c); 
}
void player_skills3_6_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_6展示 
	if(c->inti[1]) print_all ("地狱变: @d ", c->inti[1]);
	else print_all ("可消耗血量释放地狱变进入额外回合 ");
	print_all ("充能: (@d / @d) 生命上限层数: @d ", c->inti[0], c->inti[4], c->inti[2]);
	if (c->inti[1] && c->inti[3]) print_all ("下次使用技能获得额外回合 ", c->inti[3]);
}
void player_skills3_6_revive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_6 position = 5500 复活
	if (c->dead) 
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		if(i[2] >= 10)
		{
			print_all("可惜，还活着。\n");
			i[2] -= 10; 
			a->play[b->buff.shenfen].hp = 1;
			a->play[b->buff.shenfen].die = 0;
			c->dead = 0;
			if(i[4] == 4)
			{
				i[3] = 1;
				player_skills3_6_zhuiji(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills]);
			}
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void playskills3_6_1 (struct assemble *a , struct attribute *b , struct skills *c) {
	c->hanshu = player_skills3_6_1;
	c->id = 3061; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills3_6_showskills ;
	c->inti[0] = 0; // 被动层数 
	c->inti[1] = 0; // 增伤回合数 
	c->inti[2] = 10; // 生命上限叠加层数 
	c->inti[3] = 0; // 下次使用拥有额外回合记录 
	c->inti[4] = 5; // 被动层数上线  == 4 表示有3_7 
	for ( int i = 0 ; i < c->position ; i ++ )
	{
		if (b->skills[ i ].id == 3071)
		{
			c->inti[4] = 4;
			b->skills[i].inti[4] = 2;
			break;
		}
	}
	
	add_buff_xitong(a, "赐死剑气复活" , 0, -1, 6, 
	"position", 5500, "hanshu_buff", player_skills3_6_revive, "zhengfu", 1, 
	"struct skills", *c, "assemble", "be", "check", 0);
	
	add_buff_xitong(a, "血量低于50%时受治疗提升" , 21, -1, 5, 
	"struct skills", *c, "qingchu", 0, 
	"hanshu_buff", player_skills3_6_treatment, "check", 0, "assemble", "treatment"); 
	
	add_buff_xitong(a, "受到伤害判断" , 0, -1, 5, 
	"struct skills", *c, "position", 1000,
	"hanshu_buff", player_skills3_6_be, "check", 0, "assemble", "be");
	
	add_buff_xitong(a, "地狱变期间增伤" , 14, -1, 4, 
	"struct skills", *c, "qingchu", 0, "check", 0, "hanshu_buff", player_skills3_6_add_damage);
	
	add_buff_xitong(a, "地狱变结束时间段" , 0, -1, 5, 
	"struct skills", *c, "position", 8000, // position 和3_2 一样 
	"hanshu_buff", player_skills3_6_attribute_huihe, "check", 0, "assemble", "begin");
	
	add_buff_xitong(a, "生命上限提升" , 13, -1, 5, 
	"struct skills", *c, "qingchu", 0, "zhengfu", 1, "check", 0, 
	"hanshu_buff", player_skills3_6_parametersum);
}

static void player_skills3_7_cause (struct assemble *a , struct attribute *b , struct skills *c, float beilv, int goal, int direct) { // 3_7 造成伤害 简化代码  
	if(c->inti[2]) // 牛逼状态期间 
	{
		int success = 0, storey = 0;
		struct cause_damage *p2 = xunzhao_cause_damage(&b->cause, c->id, 2000, &success);
		if(success) beilv *= 1 + 0.05 * p2->buff.storey, storey = p2->buff.storey;
		if(live_enemy_number(a) == 1) beilv *= 1.5;
		add_buff_xitong(a, "", 3, 3, 2, "shenfen", goal, "laiyuan", b->shenfen); // 添加寒冷 
		success = 0;
		if(direct)
		{
			struct parametersum *p6 = xunzhao_parametersum (& (a->play[ goal ].parametersum[0]) , -21 , 900 , &success ); 
			if(success) beilv *= 2; // 目标有  冰冻的100%减攻
		}
		struct cause_damage_transfer e; 
		if ( add_cause_damage (a , & e , tiqucanshu (a , b->shenfen , 0) * beilv , 1 , direct , b->shenfen , goal , c->position , 1 , 0 ) ) // 物理伤害 
		{
			e.defense -= a->play[goal].value[1] * 0.1 * storey; // 无视目标基础防御力 
			a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
		}
		if(success)
		{
			struct control *p1 = xunzhao_control (& (a->play[ goal ].control) , -21 , 500 , &success); 
			if(!success) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * beilv , 1 , 1 , b->shenfen , goal, c->position , 3 , 0); // 额外真实直伤 
		}
	}
	else
	{
		add_buff_xitong(a, "", 3, 3, 3, "shenfen", goal, "laiyuan", b->shenfen, "storey", 2); // 添加寒冷 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * beilv , 1, direct , b->shenfen , goal, c->position , 1 , 0);
	}
}
void player_skills3_7_1 (struct assemble *a , struct attribute *b , struct skills *c){
	if(!c->inti[0] && c->inti[2]) // 层数归0，退出状态 
	{
		c->inti[2] = 0; //退出牛逼状态 
		if(c->inti[4] == 2)
		{
//			print_all ("@s进入额外回合\n",b->name);	
			print_all("剑下草芥!\n"); 
			b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
		}
	}
	if(c->inti[2])
	{
		if(rand() % 2) print_all ("你无处可逃!\n");
		else print_all ("准备受死···\n");
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		int qianghua = 0, cishu = 0;
		if(c->inti[1] >= 20) qianghua = 1, c->inti[1] -= 20, c->inti[3]++; // 累计大于20，获得强化，减伤层数，记录释放强化 
		c->inti[0]--; // 消耗一层被动 
		add_buff_xitong(a, "攻击力增加" , 10, 1, 2, "struct skills", *c, "floati", 1, float(2));
		
		for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
		{ // 打三 
			int j = diffuse;  
			if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) cishu++;
		}
		for(int i = 0; i < cishu + 1 + (c->inti[4] == 2); i++)
		{
			if ( b->hp > 0.05 ) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * 0.04 , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身4%血量 
			else if ( b->hp > 0.01 ) add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) * ( b->hp - 0.01 ) , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; 
		}
		for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) // 普通战机 
		{ // 打三 
			int j = diffuse;  
			if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
			{
				if(j == b->goal) for(int i = 0; i < 4; i++) player_skills3_7_cause (a , b , c , 1 , j , 0); // 主目标额外4段附伤 
				player_skills3_7_cause (a , b , c , 3 , j , 1);
			} 
		}
		if(qianghua) // 强化战技额外攻击 
		{
			print_all ("就让这一轮月华...\n");
			c->showskills(a, b, c); // 展示技能信息 
			open_new_line(-1);
			b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
			if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
			print_all ("照彻万川！\n");	
			for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
			{ // 打三 
				int j = diffuse;  
				if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
					player_skills3_7_cause (a , b , c , 5 + 5 * (j == b->goal) , j , 1);
			}
			if(c->inti[4] == 3) c->inti[0]++; // 没有3_6时，层数上限是3 
		}
		int success;
		struct cause_damage *p2 = xunzhao_cause_damage(&b->cause, c->id, 2000, &success);
		if(success) c->inti[1] += p2->buff.storey; // 每次释放战技后统计增伤层数 
		if(!c->inti[0]) // 层数归0，退出状态 
		{
			c->inti[2] = 0; //退出牛逼状态 
			if(c->inti[4] == 2)
			{
//				print_all ("@s进入额外回合\n",b->name);	
				print_all("剑下草芥!\n"); 
				b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
			}
		}
		if(c->inti[3] >= 2) // 累计释放两次强化战技时，进入额外回合 
		{
			c->inti[3] -= 2; 
//			print_all ("@s进入额外回合\n",b->name);	
			print_all("不值一哂。\n"); 
			b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
		}
	}
	else
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		player_skills3_7_cause(a, b, c, 3, b->goal, 1);
		c->inti[0]++;
		if(c->inti[0] >= 2)
		{
			print_all ("我以月色为剑\n");	
			c->inti[2] = 1; // 进入牛逼状态 
			c->inti[0] = c->inti[4];
			player_skills3_7_1(a , b , c);
		}
	}
//print_all ("   114514\n");
//getch();
}
void player_skills3_7_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_7展示 
	if(c->inti[2]) 
	{
		print_all("当前处于转魄中 ");
		print_all ("朔望: (@d / @d) 累计增伤层数: @d ", c->inti[0], c->inti[4], c->inti[1]);
	}
	else print_all ("朔望: @d 累计增伤层数: @d ", c->inti[0], c->inti[1]);
	if(c->inti[3]) print_all ("下次强化战技获得额外回合 ");
}
void player_skills3_7_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_5 检测 position = 1000
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if(c->sum > 0) 
	{
		add_buff_xitong(a, "增伤" , 14, 1, 5, // 受到直伤或流失叠加两层 
		"buff", b->buff, "qingchu", 0, "storeymax", -1, "storey", 1 + (c->type_direct_damage == 1 || c->type_damage == 4), "floati", 1, 0.1);
	}
}
void playskills3_7_1 (struct assemble *a , struct attribute *b , struct skills *c) {
	c->hanshu = player_skills3_7_1;
	c->id = 3071; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills3_7_showskills ;
	c->inti[0] = 1; // 朔望层数 可以大于上限 初始为1 
	c->inti[1] = 0; // 累计增伤 
	c->inti[2] = 0; // 是否进入牛逼状态 
	c->inti[3] = 0; // 是否能触发额外回合 
	c->inti[4] = 3; // 朔望层数上线  == 2 表示有3_6 
	for ( int i = 0 ; i < c->position ; i ++ )
	{
		if (b->skills[ i ].id == 3061)
		{
			c->inti[4] = 2;
			b->skills[i].inti[4] = 4;
			break;
		}
	}
	
	add_buff_xitong(a, "受到伤害判断" , 0, -1, 5, 
	"struct skills", *c, "position", 1000,
	"hanshu_buff", player_skills3_7_be, "check", 0, "assemble", "be");
}

static int player_skills3_8_causebedamage (struct assemble *a , struct attribute *b , struct skills *c, float value, int goal, int type) { // 3_8 造成损伤 简化代码  
	float beilv = 1;
	if(c->inti[0] > 10) beilv = 3;
	else beilv = 1 + 0.2 * c->inti[0];
	struct bedamage_transfer b1;
	add_bedamage ( a , goal , &b1 , value * beilv , type , 0 , 0); // 造成损伤 
	if ( type == 3 && b1.baofa ) // 造成撕裂损失爆发时 
	{
		// 添加真实易伤
		add_buff_xitong(a, "手音速刃的真伤易伤" , 15, -1, 5, 
		"struct skills", *c, "shenfen", goal, "qingchu", 0, 
		"inti2", 0x34, "floati0", 0.5);
		c->inti[0] ++; // 被动层数增加 
		return 1;
	}
	return 0;
}
static float player_skills3_8_cause (struct assemble *a , struct attribute *b , struct skills *c, float value, int goal, int direct) { // 3_8 造成伤害 简化代码  
	struct cause_damage_transfer e;
	if ( add_cause_damage (a , &e , value , 1 , direct , b->shenfen , goal , c->position , 3 , 0 ) ) // 真实伤害 
	{
		a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
		if(direct) // 造成直伤时 
		{
			c->inti[0] ++; 
			int success;
			xunzhao_list(& (a->play[ goal ].list) , -13 , 0 , &success); 
			if(success || player_skills3_8_causebedamage (a, b, c, e.sum, goal, 3)) // 不处于撕裂损伤冷却期间  附加伤害量的撕裂损伤 
				player_skills3_8_cause (a, b, c, e.sum, goal, 0); // 若目标处于撕裂损失爆发期  额外造成伤害量的真实附伤 
		}
	}
	c->inti[2] += e.dead;
	return e.sum;
}
void player_skills3_8_block (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_8 屏障
//print_all("123\n");
//getch();
	if (c->type_direct_damage && (c->type_damage == 1 || c->type_damage == 2) && b->buff.inti[c->type_damage - 1])
	{
		print_all("手音速刃反击\n"); 
		b->buff.inti[c->type_damage - 1] -- ;
		cause_damage_be_block ( c ) ;
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]++; // 增加被动层数 
		player_skills3_8_cause(a , &(a->play[b->buff.shenfen]), &(a->play[b->buff.shenfen].skills[b->buff.skills]), 
		tiqucanshu (a , b->buff.shenfen , 0) * 3, c->source_damage, 1);
	}
//	else print_all("@d  @d  @d  \n",c->type_direct_damage, c->type_damage, b->buff.inti[c->type_damage - 1]);
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
int player_skills3_8_time (struct assemble *a , struct buff *c){ // 屏障转增伤 
	c->time --;
	if(!c->time) 
	{
		int sum = 0;
		if(c->inti[0] > 0) sum += c->inti[0];
		if(c->inti[1] > 0) sum += c->inti[1];
		a->play[c->shenfen].skills[c->skills].inti[4] += sum; 
		return 1;
	}
	return 0;
}
void player_skills3_8_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_8展示 
	print_all ("损伤倍率提升层数: @d ", c->inti[0]);
	if(c->inti[1]) print_all ("进攻型持续回合: @d ",c->inti[1]);
	else print_all ("目前为防御型 ");
}
void player_skills3_8_1 (struct assemble *a , struct attribute *b , struct skills *c){
//	print_all("@s 清除自身所有负面效果\n" , b->name);
	clear_all_debuff ( a , b->shenfen , -1 ) ;
	if(!c->inti[1])
	{
		int success;
		struct cause_damage *p = xunzhao_mark_cause_damage(&b->be, c->id, 1, 1000, &success);
		if(success) p->buff.floati[0] = 0.6; // 将减伤减至40% 
		else cuowu(c->id);
	}
	c->inti[1] += 3; // 进攻型回合数 
	if(c->inti[1] > 9) c->inti[1] = 9;
	// 获得屏障 
	if (live_enemy_number(a))
	{
		int success;
		struct cause_damage *p = xunzhao_cause_damage( &b->be, c->id, 700, &success);
		if(success) 
		{
			p->buff.time = 2;
			p->buff.inti[0] += live_enemy_number(a);
			if(p->buff.inti[0] > 5) c->inti[4] += p->buff.inti[0] - 5, p->buff.inti[0] = 5;
			p->buff.inti[1] += live_enemy_number(a);
			if(p->buff.inti[1] > 5) c->inti[4] += p->buff.inti[1] - 5, p->buff.inti[1] = 5;
		}
		else
			add_buff_xitong(a, "手音速刃的屏障" , 23, 2, 5, 
			"struct skills", *c, "hanshu_time", player_skills3_8_time, "inti", 2, live_enemy_number(a), live_enemy_number(a), 
			"hanshu_buff", player_skills3_8_block, "qingchu", 0);
	}
//		将伤害屏障护盾等增加伤害判断 系统函数和 

	if(c->inti[0] > 0) // 根据被动层数获得攻击力和增伤 
	{
		int success;
		struct parametersum *p = xunzhao_parametersum( &b->parametersum[0], c->id, 500, &success);
		if(!(success && (p->buff.storey == 10 || p->buff.storey >= c->inti[4]))) // !(如果有并且层数大于当前的)
		{
			add_buff_xitong(a, "攻击力增加" , 10, 1, 3, 
			"struct skills", *c, "floati", 1, 0.2, "storey", (c->inti[0] > 10) ? 10 : c->inti[0]);
		}
		if(c->inti[0] >= 10) add_buff_xitong(a, "手音速刃增伤" , 14, 1, 3, "struct skills", *c, "floati", 1, 0.5, "mark", 1);
	}
	if(c->inti[4] > 0) // 屏障转增伤 
	{
		int success;
		struct cause_damage *p = xunzhao_mark_cause_damage( &b->cause, c->id, 2, 2000, &success);
		if(!(success && (p->buff.storey >= c->inti[4]))) // !(如果有并且层数大于当前的)
		{
			add_buff_xitong(a, "手音速刃增伤" , 14, 1, 4, "struct skills", *c, "floati", 1, 0.1, "mark", 2, "storey", c->inti[4]);
			c->inti[4] = 0;
		}
	}
	
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	if(c->inti[5])  // 再动额外打印技能信息 
	{
		player_skills3_8_showskills(a, b, c);
		open_new_line(-1);
	}
	if(live_enemy_number(a) == 1) 
	{
		c->inti[0]++;
		player_skills3_8_cause (a , b , c , player_skills3_8_cause (a , b , c , tiqucanshu (a , b->shenfen , 0) * 6 , b->goal , 1) , b->goal , 1);
	}
	else
	{
		for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) // 普通战机 
		{ // 打三 
			int j = diffuse;  
			if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
				player_skills3_8_cause (a , b , c , tiqucanshu (a , b->shenfen , 0) * (3 + 3 * (j == b->goal)) , j , 1);
		}
	}
	
	if(c->inti[2] || c->inti[0] >= 20) 
	{
		c->inti[5]++;
		if(c->inti[0] >= 20) c->inti[0] = 10; // 被动层数充足再动
		else c->inti[2] = 0; // 击杀再动 
		player_skills3_8_1 (a , b , c);
		c->inti[5]--;
	}
}
void player_skills3_8_begin (struct assemble *a , struct attribute_huihe *b) { // 3_8 回合内判定 	//position 750
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if(i[1] > 0)
	{
		i[1]--;
		if(!i[1]) // p 转入防御状态
		{
			// 将减伤提升至60% 
			int success;
			struct cause_damage *p = xunzhao_mark_cause_damage( &a->play[ b->buff.laiyuan ].be, b->buff.id, 1, 1000, &success);
			if(success) p->buff.floati[0] = 0.4;
			else cuowu(b->buff.id);
			clear_all_debuff ( a , b->buff.shenfen , -1 ); // 清除所有负面效果 
		}
	}
	b->next->hanshu (a , b->next);
}
void player_skills3_8_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 格挡 position = 1000  mark = 2
	if(c->type_direct_damage == 1) // 受到直伤 
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		if(i[1]) // 进攻型 
		{
			if(i[3])
			{
				print_all("手音速刃进攻型反击\n");
				c->magnification *= 0.01;
				i[0] += 2;
				player_skills3_8_causebedamage(a , &(a->play[b->buff.shenfen]), &(a->play[b->buff.shenfen].skills[b->buff.skills]), 
				tiqucanshu (a , b->buff.shenfen , 0), c->source_damage, 3);
				player_skills3_8_cause(a , &(a->play[b->buff.shenfen]), &(a->play[b->buff.shenfen].skills[b->buff.skills]),  
				tiqucanshu (a , b->buff.shenfen , 0) * 3, c->source_damage, 0);
			}
		}
		else if(!i[3] && rand() % 2) // 防御型 
		{
			print_all("手音速刃防御型反击\n");
			c->magnification *= 0.5;
			i[0]++;
			player_skills3_8_causebedamage(a , &(a->play[b->buff.shenfen]), &(a->play[b->buff.shenfen].skills[b->buff.skills]),  
			tiqucanshu (a , b->buff.shenfen , 0), c->source_damage, 4);
		}
	}
	b->next->hanshu (a , b->next , c);
}
void player_skills3_8_cause_3 (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 转真伤兼倍率 position = 500
	a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[3] ++;
	if(c->type_damage == 1 || c->type_damage == 2) c->type_damage = 3; // 转真伤
	else if(c->type_damage == 3 && a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1]) c->magnification *= 1.5; // 倍率
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[3] --;
}
void playskills3_8_1 (struct assemble *a , struct attribute *b , struct skills *c) {
	c->hanshu = player_skills3_8_1;
	c->id = 3081; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills3_8_showskills;
	c->inti[0] = 0; // 损伤倍率提升层数
	c->inti[1] = 0; // 进攻型持续时间 
	c->inti[2] = 0; // 击杀存储 
	c->inti[3] = 0; // 是否处于造成伤害时间段 
	c->inti[4] = 0; // 屏障转增伤 
	c->inti[5] = 1; // 是否处于再动，判断是否额外打印技能信息 
	
	add_buff_xitong(a, "手音速刃减伤" , 16, -1, 5,  // 将乘算层数叠加机制修改为加算而不是多次乘算 
	"struct skills", *c, "mark", 1, "check", 0, "floati0", 0.4, "qingchu", 0);
	
	//修改伤害类型  // position = 500
	add_buff_xitong(a, "造成物理法术的伤害改为真伤" , 0, -1, 6, 
	"struct skills", *c, "zhengfu", 1, "position", 500, "check", 0, 
	"hanshu_buff", player_skills3_8_cause_3, "assemble", "cause");
	
	//回合开始结算进攻型持续时间
	add_buff_xitong(a, "手音速刃状态转化判定" , 0, -1, 5, 
	"struct skills", *c, "position", 750,
	"hanshu_buff", player_skills3_8_begin, "check", 0, "assemble", "begin"); // 回合内判定
	
	//格挡  其实约等效是一个减伤  position = 1000 
	add_buff_xitong(a, "手音速刃格挡" , 0, -1, 7, 
	"struct skills", *c, "position", 1000, "mark", 2, "zhengfu", 1, 
	"hanshu_buff", player_skills3_8_be, "check", 0, "assemble", "be");
}

static void player_skills3_9_choosegoal (struct assemble *a , struct attribute *b , struct skills *c) { // 3_9返回选择目标 
	int now = 0;
	if ( b->goal > 0 && b->goal < 6 && ! a->play[ b->goal ].die ) now = b->goal ;
	else for ( int i = 1 ; i < 6 ; i ++ ) if ( !a->play[i].die ) 
	{
		now = i ;
		break ;
	} 
	if ( !now ) 
	{
		print_all("没有可选择目标，跳过选择\n");
		a->play[ b->shenfen ].goal = -1 ;
		return ; 
	}
	while ( 1 )
	{
		open_new_line ( -1 ) ; // 下面的6均表示为玩家加最多5个敌人=6，虽然玩家不出现数值有效只有5个 
		int i_length[6] = { 0 } , i_width[6] = { 0 } , weiji = -2 ;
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
			for ( int j = 1 ; j < 6 ; j ++ ) 
			{
				i_length[ j ] = length_now ;
				i_width[ j ] = width_now ;
				if ( a->play[j].die ) 
				{
					print_all("    第@d个位置\n" , j);
				}
				else
				{
					print_all("    ");  // 给箭头留空间 
					a->showenemy.next->hanshu (a , a->showenemy.next , j);
				}
				if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
				{
					produce_big_broder_1 ();
					shibai = 1 ;
					break ;
				}
			}
			if ( shibai ) continue ;
			print_all("输入选择的目标(通过ws上下移动)，输入换行进行确定\n");
			if ( length_now < i1 ) // 检测到下一页 
			{
				produce_big_broder_1 ();
			}
			else break ;
		}
		char charp1 ;
		while (1) 
		{
			charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
			if ( charp1 == 'w' ) // 往上 
			{
				for ( int i = now - 1 + 6 ; i > now - 1 ; i -- )
				{
					now = i % 6 ;
					break ;
				} 
			}
			else if ( charp1 == 's' ) // 往下 
			{
				for ( int i = now + 1 ; i < now + 1 + 6 ; i ++ )
				{
					now = i % 6 ;
					break ;
				} 
			}
			else if ( charp1 == 13 ) break ;// 换行 
			else if ( charp1 == 't' ) // 进入菜单 
			{ 
				// 进入菜单
				menu_from_fight ( a ) ; 
				break ;
			}
		}
		if ( charp1 == 13 ) break ;
	}
	a->play[ b->shenfen ].goal = now ;
	open_new_line ( 0 ) ;
	gotoxy ( width_begin , length_now ) ;
}
static void player_skills3_9_cause (struct assemble *a , struct attribute *b , struct skills *c, float beilv, int goal, int direct) { // 3_9 造成伤害 简化代码 
	if(a->play[goal].id == -110 && direct)  // 选择战术装备时造成直伤
	{
		while(!a->play[goal].die && a->play[goal].id == -110)
			add_cause_damage_max(a, tiqucanshu(a, goal, 3), 1, 0, -1, goal, -1, 4, 0); // 造成血上限的流失 
		return;
	}
	if(direct && !c->inti[1]) // 造成直伤时 且为1阶段 
	{
		struct control_transfer p;
		a->play[goal].control.hanshu(a, &(a->play[goal].control), &p); // 寻找眩晕 
		if(p.vertigo) add_cause_damage_max(a, tiqucanshu(a, goal, 3), 1, 0, b->shenfen, goal, c->position, 3, 0); // 找到时 造成血上限的真伤 
	}
	struct cause_damage_transfer e;
	if ( add_cause_damage (a , &e , tiqucanshu (a , b->shenfen , 0) * beilv, 1, direct, b->shenfen, goal, c->position, 1, 0)) 
	{
		e.defense -= a->play[goal].value[1]; // 无视100%基础防御 
		a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , &e);
	}
}
static void player_skills3_9_throw (struct assemble *a , struct attribute *b , struct skills *c){ // 投掷 
	int diffuse[3] = {b->goal, diffuse_tiqu_mubiao(a, b->goal, 1), diffuse_tiqu_mubiao(a, b->goal, -1)}; // 提取三个目标 
	for(int i = 0; i < 3; i ++) // 造成三次伤害 
	for (int x = 0; x < 3; x ++) if(diffuse[x] && !a->play[diffuse[x]].die) // 检测目标
	{ 
		player_skills3_9_cause(a, b, c, 5 * (1 + !i), diffuse[x], !i); // 首段为直伤且倍率翻倍 
		if(i == 2 && !a->play[diffuse[x]].die) 
			add_buff_xitong(a, "眩晕" , 1, 1, 2, "struct skills", *c, "shenfen", diffuse[x]); // 最后一段伤害造成后，添加一回合眩晕 
	}
}
void player_skills3_9_1 (struct assemble *a , struct attribute *b , struct skills *c){
	if(c->inti[1])
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		add_buff_xitong(a, "100%加攻" , 10, 2, 3, "struct skills", *c, "storeymax", 2, "floati", 1, float(1));
		add_buff_xitong(a, "眩晕" , 1, 2, 2, "struct skills", *c, "shenfen", b->goal);
		player_skills3_9_cause(a, b, c, 15, b->goal, 1); // 1500% 物理直伤 
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 5 , 1 , 0 , b->shenfen , j , c->position , 2 , 0);
	}
	else
	{
		if(!c->inti[0]) // 有投射 
		{
			c->inti[0] = 3; // 投射冷却 
			player_skills3_9_choosegoal(a, b, c); // 特殊提取目标 
			if (b->goal == -1) return; // 检测选择目标是否正确
			if(a->play[b->goal].die) // 选择为空 
			{
				player_skills3_9_throw(a, b, c);
				if(a->play[b->goal].die) // 生成战术装备
				{
					clear_attribute (&a->play[b->goal]); // 清除使用过的链表 
					cope_attribute (&a->play[b->goal], b->goal); // 生成链表 
					create_enemy(-110, a, b->goal);
//					enemyadd_1_10 (a ,&a->play[b->goal]); // 赋值 
					a->play[b->goal].skills[0].inti[0] = c->position; // 向战术装备存储此技能位置 
					print_all("@s: 在@d生成\n",a->play[b->goal].name, b->goal); 
					return;
				}
			}
			else player_skills3_9_throw(a, b, c);// 选择不为空的  // 造成两次攻击 
		}
		else // 没有投射 
		{
			b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
			if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		}
		player_skills3_9_throw(a, b, c);
	}
}
void player_skills3_9_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 1000 反伤 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->type_direct_damage)
		add_cause_damage_max (a , tiqucanshu(a, b->buff.shenfen, 0), 1, 0, b->buff.shenfen, c->source_damage, b->buff.skills, 3, 0);
}
void player_skills3_9_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 玩家回合开始
	int *i = a->play[b->buff.shenfen].skills[b->buff.skills].inti;
	if(!i[1]) // 初始阶段 
	{
		if(i[0]) // 投射处于冷却 
		{
			i[0]--; // 减少投射cd 
			if(!i[0])
			for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1 && a->play[ j ].id == -110)
			{
				player_skills3_9_cause(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills], 1, j, 1);
				break;
			}
		}
	}
	else // 二阶段 
	{
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)	//	全体真实直伤 
			add_cause_damage_max(a, tiqucanshu(a, b->buff.shenfen, 0) * 2, 1, 1, b->buff.shenfen, j, b->buff.skills, 3, 0); 
		add_buff_xitong(a, "生命上限最终降低", 13, -1, 7, 
		"buff", b->buff, "zhengfu", -1, "qingchu", 0, "position", 900, "floati0", 0.06, "storeymax", 15, 
		"hanshu_buff", parametersum_beilv_hanshu_xitong);
		int success;
		struct parametersum *p = xunzhao_parametersum(&a->play[b->buff.shenfen].parametersum[3], b->buff.id, 900, &success);
		if(success && p->buff.storey == 15) // 若减血上限达到15层 
		{
			struct cause_damage *p1 = xunzhao_mark_cause_damage(&a->play[b->buff.shenfen].be, b->buff.id, 2, 1000, &success);
			if(success) clear_cause_damage(p1); // 清除90%减伤 
			else cuowu(b->buff.id);
		}
	}
	b->next->hanshu (a , b->next);
}
void player_skills3_9_revive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 3_9 position = 6500 复活
	if ( c->dead && b->buff.inti[0]) 
	{
		b->buff.inti[0] = 0;
		print_all ("开启思维崩坏阶段\n"); 
		a->play[b->buff.shenfen].hp = 1;
		a->play[b->buff.shenfen].die = 0;
		c->dead = 0;
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1] = 1;
		// 反伤 
		add_buff_xitong(a, "反伤" , 0, -1, 7, 
		"buff", b->buff, "check", 0, "mark", 1, "zhengfu", 1, "position", 1000, 
		"hanshu_buff", player_skills3_9_be, "assemble", "be");
		// 清除战术装备 
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1 && a->play[ j ].id == -110)
		{
			player_skills3_9_cause(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills], 1, j, 1);
			break;
		}
		// 获得90%减伤
		add_buff_xitong(a, "90%减伤" , 16, -1, 5, 
		"buff", b->buff, "check", 0, "floati0", 0.1, "mark", 2, "qingchu", 0);
		// 90%最终减疗 
		add_buff_xitong(a, "90%最终减疗", 21, -1, 7, 
		"buff", b->buff, "zhengfu", -1, "qingchu", 0, "position", 1500, "floati0", 0.9, "check", 0, 
		"hanshu_buff", treatment_beilv_hanshu_xitong);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void player_skills3_9_cause_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 受伤转移 position = 2700
	if (( c->type_damage == 1 || c->type_damage == 2 ) && c->sum > 0 ) // 物法伤害 
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1 && a->play[ j ].id == -110) 
		{ // 寻找战术装备 
			float p = c->sum * 0.6; 
			c->sum *= 0.4;
			add_cause_damage_max(a, p, 1, 0, -1, j, -1, 4, 0); // 等效血量转流失给战术装备
			break; 
		}
	} 
	b->next->hanshu (a , b->next , c);
}
void player_skills3_9_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_9展示 
	if(c->inti[1])
	{
		print_all ("生命上限减少: @d% ", c->inti[2] * 6);
	}
	else
	{
		if(c->inti[0]) print_all ("投射冷却: @d ", c->inti[0]);
		else print_all("投射准备完毕 ");
	}
}
void playskills3_9_1 (struct assemble *a , struct attribute *b , struct skills *c) {
	c->hanshu = player_skills3_9_1;
	c->id = 3091; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills3_9_showskills;
	c->inti[0] = 0; // 投射冷却 
	c->inti[1] = 0; // 是否进入崩坏阶段 
	c->inti[2] = 0; // 减少生命上限层数 
	
	add_buff_xitong(a, "第二阶段" , 0, -1, 7, 
	"struct skills", *c, "position", 6500, "zhengfu", 1, "inti0", 1, // inti[0] = 1; // 复活一次 
	"hanshu_buff", player_skills3_9_revive, "check", 0, "assemble", "be"); 
	
	add_buff_xitong(a, "回合开始" , 0, -1, 5, 
	"struct skills", *c, "position", 100, "check", 0, 
	"hanshu_buff", player_skills3_9_attribute_huihe, "assemble", "begin");
	
	add_buff_xitong(a, "迷迭香减伤" , 16, -1, 5, 
	"struct skills", *c, "check", 0, "qingchu", 0, "position", 2700, 
	"hanshu_buff", player_skills3_9_cause_be); // 受到的一部分伤害转移给战术装备 
}

static void player_skills3_10_1_use (struct assemble *a , struct attribute *b , struct skills *c, int mark, int sk);
static void player_skills3_10_showskills (struct assemble *a , struct attribute *b , struct skills *c);  // 技能 3_10展示 
static float player_skills3_10_1_add(struct assemble *a , struct attribute *b , struct skills *c, float i){ // 增加灵力
	i *= 1 + 0.03 * c->inti[7];
	c->floati[1] += i;
	if(c->floati[1] > 10000) c->floati[1] = 10000;
}
static void player_skills3_10_1_tired (struct assemble *a , struct attribute *b , struct skills *c, int i){ // 灵力损耗 不在这里减灵力 
//	float i1 = c->floati[0];
	if(c->inti[7] > 0) 
	{
		c->inti[7]--; // 7的飞行 
		c->floati[0] *= (i + 1) * 0.5;
	}
	else c->floati[0] *= i + 1;
	if(c->inti[5] & (0x01 << 3)) // 9的
	{
		c->inti[5] &= ~(0x01 << 3); // 置0 
//		i1 *= 0.1;
	}
//	c->floati[1] -= i1;
	if(c->inti[1] & (0x01 << 9)) c->inti[6] += i; // 强化10累计序号灵力 
}
//void playskills3_10_1 (struct assemble *a , struct attribute *b , struct skills *c) // 消耗灵力
// 使用序号
// 选择天使，同时具备计算所需灵力的能力，用于服务7 
static int player_skills3_10_1_choose (struct assemble *a , struct attribute *b , struct skills *c, int mode){
//	mode 模式，只有0 6 7。
//	0 选择天使，需要消耗灵力，受cd，灵力限制 
//	6 选择天使，也需要消耗灵力，受灵力限制，不受cd限制 
//	7 可选择天使，其他技能，攻击，灵力消耗根据实际情况有所不同，有时受灵力限制，不受cd限制
 
	char skillsname[][21] = { // 名字截取至萌娘百科， 好中二啊 
	"Metatron", "Ratziel", "Zaphkiel", "Zadkiel", "Camael", "Michael", "Haniel", "Raphael", "Gabriel", "Sandalphon"}; 
//		15白色       8灰色      12黑色        9蓝色      4红色     14黄色    10绿色     6橙色      1紫色     5橙黄色 
//		0黑色|1深蓝色|2深绿色|3深蓝绿色|4深红色|5紫色|6暗黄色|7白色|8灰色|9亮蓝色|10亮绿色|11亮蓝绿色|12红色|13粉色|14黄色|15亮白色 
	int cd[10] = {0};	//	2345679 cd 4 3 2 2 2 4 2  |  0 4 7 9 11 13 17
	cd[1] = c->inti[2] & 0x0f;
	cd[2] = (c->inti[2] & (0x07 << 4)) >> 4; // 需要右移回来哦 
	cd[3] = (c->inti[2] & (0x03 << 7)) >> 7;
	cd[4] = (c->inti[2] & (0x03 << 9)) >> 9;
	cd[5] = (c->inti[2] & (0x03 << 11)) >> 11;
	cd[6] = (c->inti[2] & (0x0f << 13)) >> 13;
	cd[8] = (c->inti[2] & (0x03 << 17)) >> 17;
	int color_sk10[10] = {15, 8, 12, 9, 4, 14, 10, 6, 1, 5};
	float lingli[16] = {0, 1000, 3333, 0, 0, 1000, 0, 0, 0, 0}; // 所需消耗灵力 
	if(mode == 6) // 6的选择 
	{
		for(int i = 0; i < 10; i++)
		{
			if(c->inti[1] & (0x01 << 5)) // 选择非强化的技能不消化灵力 
			{
				lingli[i] = bool(c->inti[1] & (0x01 << i)) * 1000; // 选择非强化的技能不需要再消耗1000灵力 
			}
			else lingli[i] = 1000;
		}
	}
	else // 非6的选择 
	{
		float tired = c->floati[0] * (1 - 0.5 * (c->inti[7] > 0)) * (1 - 0.99 * (c->inti[5] & (0x01 << 3)));
		if(c->inti[1] & (0x01 << 5)) lingli[5] = 0;
		if(c->inti[7] > 0) lingli[8] = 100 * c->inti[7];
		if(lingli[8] > 400) lingli[8] = 400;
		for(int i = 0; i < 10; i++) lingli[i] += tired * (i + 1); // 使用对应技能所需消耗最少灵力 
	}
	
	while(1)
	{
		open_new_page_fight (); //	开启新界面 
//		print_all("灵力: @f  灵力疲倦: @f\n", c->floati[1], c->floati[0]);
		player_skills3_10_showskills(a, b, c);
		open_new_line(-1);
		int max = 10;
		if(mode == 6 && (c->inti[1] & (0x01 << 5))) max += b->skillsmax + 1; // 强化6的可选择其他技能和攻击 
		char charp1;
		int i_length[ max ] = { 0 } , i_width[ max ] = { 0 } , i_succes[ max ] = { 0 } , weiji = -2 ;
		while( 1 ) // 依旧打印选择界面 
		{
			int shibai = 0 ;
			weiji ++ ; // 最多循环两次 
			if ( weiji > 0 ) 
			{
				print_all ("警告，屏幕长度不够！");
				cuowu(c->id);
			}
			int i1 = length_now , i2 = width_now; // 记录数据 
			open_new_line(-1);
			for ( int j = 0 ; j < 10 ; j ++ ) 
			{
				if(mode == 6) 
				{
					if((c->inti[1] & (0x01 << 5)) && j == 5)
					{
						i_succes[j] = 0;
						continue;
					}
				}
				else if(mode == 7)
				{
					if(j == 6)
					{
						i_succes[j] = 0;
						continue;
					}
				}
				color(color_sk10[j]);
				i_length[ j ] = length_now ;
				i_width[ j ] = width_now ;
				i_succes[j] = 1;
				print_all("    @d. @s:",j + 1, skillsname[j]);
				color(color_now);
				if(c->inti[1] & (0x01 << j)) print_all(" (已强化)");
				print_all(" 需要消耗: @f", lingli[j]); 
				if(lingli[j] > c->floati[1]) 
				{
					print_all(" 灵力不足");
					i_succes[j] = 0;
				}
				if(cd[j]) 
				{
					print_all(" 冷却中: @d", cd[j]);
					if(!mode) i_succes[j] = 0; // 6 7 不因冷却而选择不了 
				}
				if(mode != 7)
				{
					if(j == 9) // 强化10的额外打印 
					{
						if(c->inti[1] & (0x01 << 9))
							print_all(" 充能: @d", c->inti[6]);
					}
					else if(j == 0) // 1
					{
						if(c->inti[4] > 0)
							print_all(" 层数: @d", c->inti[4]);
					}
					else if(j == 2) // 3
					{
						if(c->inti[5] & 0x01)
						{
							if(mode != 6) i_succes[2] = 0;
							print_all(" 已回溯");
						}
					}
				}
				open_new_line(-1);
				if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
				{
					shibai = 1 ;
					produce_big_broder_1 ();
					break ;
				}
			}
			
			if(mode == 6 && (c->inti[1] & (0x01 << 5))) // 强化6的额外打印 
			{
				if(1000 > c->floati[1]) 
				{
					print_all("灵力不足，无法选择技能");
					for ( int j = 0 ; j < a->play[ b->shenfen ].skillsmax ; j ++ ) i_succes[j + 10] = 0;
				}
				else
				{
					for ( int j = 0 ; j < a->play[ b->shenfen ].skillsmax ; j ++ ) 
					if(j != c->position) 
					{
						i_length[ j + 10 ] = length_now ;
						i_width[ j + 10 ] = width_now ;
						i_succes[j + 10] = 1;
						lingli[j + 10] = 1000;
						print_all("    @s", a->play[ b->shenfen ].skills[ j ].skillsname);
						if ( a->play[ b->shenfen ].skills[ j ].cd > 0 ) // cd中 
						{
							print_all(" (冷却中 @d)", a->play[ b->shenfen ].skills[ j ].cd);
						}
						open_new_line(-1);
						if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
						{
							produce_big_broder_1 ();
							shibai = 1 ;
							break ;
						}
					}
					else i_succes[j + 10] = 0;// 不能选择本技能 
				}
				i_length[max - 1] = length_now ;
				i_width[max - 1] = width_now ;
				i_succes[max - 1] = 1;
				print_all("    执行攻击敌人\n");
			}
			
			if ( shibai ) continue ;
			if(mode == 6) // 6的选择 
			{
				if(c->inti[1] & (0x01 << 5)) // 有强化 
				{
					print_all("选择天使,技能或攻击(通过ws上下移动)，输入换行进行确定\n");
				}
				else print_all("选择天使强化(通过ws上下移动)，输入换行进行确定\n");
			}
			else if(mode == 7) print_all("选择要复制的天使(通过ws上下移动)，输入换行进行确定\n");
			else print_all("选择天使(通过ws上下移动)，输入换行进行确定\n");
			if ( length_now < i1 ) // 检测到下一页 
			{
				produce_big_broder_1 ();
			}
			else break;
		}
		
		for(int i = 0; i < max; i++) 
			if(i_succes[i]) break;
			else if(i == max - 1)
			{
				print_all("灵力不足\n");
				wait_to_touch();
				return -1;
			}
		
		int now = c->inti[0];
		if(!i_succes[now]) now = 0;
		while (1) 
		{
			charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
			if(!keyboard_move_success_sw(charp1, &now, max, i_succes));
			else if ( charp1 == 't' ) // 进入菜单 
			{
				// 进入菜单
				menu_from_fight ( a ) ; 
				break ;
			}
			else if ( charp1 == 13 ) break ;// 换行 
		}
		if ( charp1 == 13 ) // 换行
		{
			gotoxy ( width_begin , length_now ) ;
			if(!i_succes[now])
			{
				if(c->floati[1] <= lingli[now]) print_all("灵力不足\n");
				continue;
			}
			else c->floati[1] -= lingli[now]; // 无论哪种模式，选择成功后都需要消耗灵力 
			if(mode != 6)
			{
				player_skills3_10_1_tired(a, b, c, now); // 触发消耗灵力序号效果 
			}
			return now ;
		}
	}
}
static int player_skills3_10_2_chooseskills (struct assemble *a , struct attribute *b , struct skills *c) { // 技能选择
	while(1)
	{
		int max = 3;
		if(c->inti[1] & (0x01 << 1)) max++;
		char charp1;
		int i_length[ max ] = { 0 } , i_width[ max ] = { 0 } , i_succes[ max ] = { 0 } , weiji = -2 ;
		char skillsname[][30] = {"恢复所有灵力", "使所有天使和技能cd减至1", "降低所有敌人血量", "进入两个额外回合"}; 
		while  ( 1 )
		{
			int shibai = 0 ;
			weiji ++ ; // 最多循环两次 
			if ( weiji > 0 ) 
			{
				print_all ("警告，屏幕长度不够！");
				cuowu(c->id);
			}
			int i1 = length_now , i2 = width_now ; // 记录数据 
			a->showenemy.hanshu (a , & (a->showenemy) , 1); // 打印敌人数据 
			player_skills3_10_showskills(a, b, c);
			open_new_line(-1);
			for ( int j = 0 ; j < max ; j ++ ) 
			{
				i_length[ j ] = length_now ;
				i_width[ j ] = width_now ;
				i_succes[j] = 1;
				print_all("    @d: @s\n", j + 1 , skillsname[j]);
				if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
				{
					shibai = 1 ;
					produce_big_broder_1 ();
					break ;
				}
			}
			if ( shibai ) continue ;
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
			charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
			if(!keyboard_move_success_sw(charp1, &now, 3, i_succes));
			else if ( charp1 == 't' ) // 进入菜单 
			{ 
				// 进入菜单
				menu_from_fight ( a ) ; 
				break ;
			}
			else if ( charp1 == 13 ) break ;// 换行 
		}
		if ( charp1 == 13 ) // 换行
		{
			gotoxy ( width_begin , length_now ) ;
			return now ;
		}
	}
}
void player_skills3_10_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 玩家回合开始 position = 500
	if(!a->play[b->buff.shenfen].die)
	{
		int *i = a->play[b->buff.shenfen].skills[b->buff.skills].inti;
		float *f = a->play[b->buff.shenfen].skills[b->buff.skills].floati;
		
		if(i[5] == 4) // 上一次使用5 
		{
			player_skills3_10_1_add(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills], 0.25 * (10000 - f[1])); // 恢复25%已损失灵力 
		}
		
		unit_hpmax_percentage (a , b->buff.shenfen , 0.1); // 10%血量 
		
		player_skills3_10_1_add(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills], 1000); // 自然恢复1000灵力 
		
		if(i[7]) // 飞行 
		{
			if(i[5] & (0x01 << 2)) f[1] -= 200;// 上回合有使用8 
			else player_skills3_10_1_add(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[b->buff.skills], 1000); // 恢复1000灵力 
			i[7]--;
		}
		i[5] &= ~(0x01 << 2);
		
		
		for(int i = 0; i < a->play[b->buff.shenfen].skillsmax; i++) 
			b->buff.inti[i] = a->play[b->buff.shenfen].skills[i].cd; // 在这个buff记录3的技能cd 
		i[3] = i[2];
		f[2] = f[1];
		f[3] = a->play[b->buff.shenfen].hp;
	}
	
	b->next->hanshu (a , b->next);
}
static void player_skills3_10_1_1 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	int storey = c->inti[5];
	if(storey > 16) storey = 16;
	float beilv = 1 + 0.05 * storey;
	if((c->inti[1] & (0x01 << 8)) && c->inti[5] > 16) // 溢出层数转增伤 
	{
		add_buff_xitong(a, "Metatron的增伤" , 14, 2, 5, 
		"struct skills", *c, "floati0", 0.1, "storeymax", -1, "storey", c->inti[5] - 16, "mark", mark);
		c->inti[5] = 16;
	}
	if(c->inti[5] >= 8) // 有8层时全体易伤 
	{
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
		{
			add_buff_xitong(a, "Metatron的易伤" , 15, 1, 4, // 所有敌人加易伤
			"struct skills", *c, "shenfen" ,j , "floati0", 0.5, "mark", mark);
		}
	}
	
	int success = 0;
	if(storey == 16)
	{
		struct list *p = xunzhao_mark_list(&a->play[b->goal].list, c->id, 1, 0, &success);
		if(success) success = p->buff.storey, p->buff.storey = 0;
	}
	beilv *= 2 + (storey + success) * 0.5; // 伤害倍率 
	if(storey == 16) print_all("Metatron Artelif\n");
	add_cause_damage_max (a , tiqucanshu(a, b->shenfen, 0) * beilv , 1 , 0 , b->shenfen , b->goal , c->position , 3 , 0);
	if(storey >= 8)
	{
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1) // 全体伤害 
			add_cause_damage_max (a , tiqucanshu(a, b->shenfen, 0) * beilv / 2 , 1 , 0 , b->shenfen , j , c->position , 3 , 0);
		if(storey == 16) add_cause_damage_max (a , tiqucanshu(a, b->shenfen, 0) * beilv , 1 , 0 , b->shenfen , b->goal , c->position , 3 , 0);
	}
}
static void player_skills3_10_1_2 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	if(mark >= 77) c->inti[2] |= 10 << 13; // cd记录 
	else c->inti[2] |= 10 << 0; // cd记录 
	open_new_page_fight (); //	开启新界面 
	int choose = player_skills3_10_2_chooseskills(a, b, c);
	if(choose == 0)
	{
		c->floati[1] = 10000;
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional));
	}
	else if(choose == 1)
	{
		for(int i = 0; i < b->skillsmax; i ++) if(b->skills[i].cd > 0) b->skills[i].cd = 0;
		int i1[10] = {0, 0, 4, 7, 9, 11, 13, 0, 17}, i2[10] = {0, 15, 7, 3, 3, 3, 15, 0, 3, 0};
		for(int j = 0; j < 10; j++) if(i2[j])
		{
			int cd = (c->inti[2] & (i2[j] << i1[j])) >> i1[j];
			if(cd) // 有cd 
			{
				c->inti[2] &= ~(i2[j] << i1[j]); // 先把位置置0
				c->inti[2] |= 1 << i1[j];
			}
		}
	}
	else if(choose == 2)
	{
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)
		{
			add_buff_xitong(a, "Ratziel的生命上限降低", 13, -1, 4, 
			"struct skills", *c, "floati0", -0.75, "mark", 1, "shenfen", j);
		}
	}
	else if(choose == 3)
	{
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional));
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional));
	}
}
static void player_skills3_10_1_3 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	if(!(c->inti[5] & 0x01)) // 检测本回合是否使用 
	{
		print_all("Zadkiel Dalet\n");
		c->inti[5] |= 0x01;
		int success = 0;
		struct attribute_huihe *p2 = xunzhao_attribute_huihe (& (b->begin) , c->id , 500 , & success ); 
		if(success) 
		{
			for(int i = 0; i < b->skillsmax; i++)  b->skills[i].cd = p2->buff.inti[i]; // cd回溯 
		}
		else cuowu(c->id);
		c->inti[2] = c->inti[3]; // 天使cd回溯 
		c->floati[1] = c->floati[2]; // 灵力回溯 
		b->hp = c->floati[3]; // 血量回溯 
		
		if(mark >= 77) c->inti[2] |= 5 << 13; // cd记录 
		else c->inti[2] |= 5 << 4; // cd记录 
		
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	}
}
static void player_skills3_10_1_4 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	if(mark >= 77) c->inti[2] |= 3 << 13; // cd记录 
	else c->inti[2] |= 3 << 7; // cd记录 
	print_all("Zadkiel\n");
	if(c->inti[1] & (0x01 << 3)) player_skills3_10_1_add(a, b, c, 1000); // 增加1000灵力 
	
	int success = 0 ;
	struct cause_damage *p2 = xunzhao_cause_damage (& (b->be) , c->id , 3000 , &success); 
	if(success) 
	{
		p2->buff.floati[0] += 0.5 + c->floati[1] / 10000;
		if(p2->buff.floati[0] > 1.5) p2->buff.floati[0] = 1.5;
	}
	else
	{
		add_buff_xitong(a, "Zadkiel的护盾" , 22, 3, 5, 
		"struct skills", *c, "qingchu", 0, "floati0", 0.5 + c->floati[1] / 10000, "position", 3000, "mark", mark);
	}
	
	int time = 1;
	if(c->inti[1] & (0x01 << 3)) time = 3;
	add_buff_xitong(a, "Zadkiel的防御力增加" , 11, time, 3, 
	"struct skills", *c, "floati0", float(1), "mark", mark);
	add_buff_xitong(a, "Zadkiel的法抗增加" , 12, time, 3, 
	"struct skills", *c, "floati0", float(1), "mark", mark);
	
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
}
static void player_skills3_10_1_5 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	
	float beilv = 1;
	int fakang = 0;
	if(c->floati[1] >= 8000) 
	{
		print_all("Camael Megiddo\n");
		beilv += c->floati[1] * 0.0003;
		fakang = c->floati[1] / 2 / 50;
		c->floati[1] /= 2;
		if(mark >= 77) c->inti[2] |= 3 << 13; // cd记录 
		else c->inti[2] |= 3 << 9; // cd记录 
	}
	else player_skills3_10_1_add(a, b, c, 0.25 * (10000 - c->floati[1])); // 恢复25%已损失灵力 
	
	for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
	{ // 打三 
		int j = diffuse;  
		if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
		{
			struct bedamage_transfer p;
			add_bedamage ( a , j , &p , tiqucanshu(a, b->shenfen, 0) * 4 * beilv , 2 , 0 , 0); // 造成灼燃损伤 
			float value = p.yichu;
			if(p.baofa) value *= 2;
			
			struct cause_damage_transfer e;  
			if ( add_cause_damage (a , &e , (tiqucanshu(a, b->shenfen, 0) * 4 + value) * beilv  , 1 , 1 , b->shenfen , j , c->position , 2 , 0 ) ) // 法术直伤  
			{ 
				e.fakang -= fakang ;
				a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
			}
		}
	}
}
static void player_skills3_10_1_6 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	int choose = player_skills3_10_1_choose(a, b, c, 6);
	if(choose == -1) return;
	if(c->inti[1] & (0x01 << 5)) // 有强化 
	{
		if(choose < 10) // 选择天使 
		{
			int beilv = 2, i1[10] = {0, 0, 4, 7, 9, 11, 13, 0, 17}, i2[10] = {0, 15, 7, 3, 3, 3, 15, 0, 3, 0};
			if(c->inti[1] & (0x01 << choose)) // 选择已强化的 
			{
				print_all("Michael Shifururu\n"); // 放 
				beilv = 4;
			}
			else 
			{
				print_all("Michael Rataibu\n"); // 开 
				c->inti[1] |= 0x01 << choose;
			}
			// 2345679 cd 4 3 2 2 2 4 2 int有30位 足够存储 0 4 7 9 11 13 17
			if(i2[choose])
			{
				int cd = (c->inti[2] & (i2[choose] << i1[choose])) >> i1[choose];
				if(cd) // 有cd 
				{
					c->inti[2] &= ~(i2[choose] << i1[choose]); // 先把位置置0
					c->inti[2] |= (cd / 4) << i1[choose];
				}
			}
			
			if(mark >= 77) c->inti[2] |= 1 << 13; // cd记录 
			else c->inti[2] |= 1 << 11; // cd记录 
			print_all ("@s进入额外回合\n",b->name);
			b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
		}
		else if(choose - 10 < b->skillsmax) // 选择技能 
		{
			print_all("Michael Rataibu\n"); // 开 
			if(mark >= 77) c->inti[2] |= 3 << 13; // cd记录 
			else c->inti[2] |= 3 << 11; // cd记录 
			if(b->skills[choose - 10].cd > 0)
			{
				if(b->skills[choose - 10].cd == 2) b->skills[choose - 10].cd = 0;
				else b->skills[choose - 10].cd /= 2; // 最少减少2cd 
			}
			print_all ("@s进入额外回合\n",b->name);
			b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
		}
		else
		{
			b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
			if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
			if(a->play[b->goal].type != 2)
			{
				print_all("Michael Seguva\n"); // 闭  
				for(int i = 0; i < a->play[b->goal].skillsmax; i++)
				{
					if(a->play[b->goal].skills[i].cd < 10)
					{
						a->play[b->goal].skills[i].cd *= 2;
						if(a->play[b->goal].skills[i].cd > 10) a->play[b->goal].skills[i].cd = 10;
					}
				}
			}
			else print_all("Michael Helles\n"); // 解
			add_bedamage(a, b->goal, NULL, 1000, 3, 0, 0);
			float value = 0;
			for(int i = 0; i < 10; i++) if(c->inti[1] & (0x01 << i)) value += 1; // 每拥有一个强化的天使 
			value *= tiqucanshu(a, b->shenfen, 0) * 1.5; // 造成攻击力真伤 
			value += a->play[b->goal].value[3] * 0.15; // 额外造成目标基础15%基础血量 
			add_cause_damage_max (a , value , 1 , 0 , b->shenfen , b->goal , c->position , 3 , 0);
		}
	}
	else
	{
		print_all("Michael Shifururu\n"); // 放 
		c->inti[1] |= 0x01 << choose;
//if(choose == 5)
//{
//	print_all("@d  123\n", c->inti[1] & (0x01 << choose));
//	getch();
//}
		if(mark == 7) c->inti[2] |= 2 << 13; // cd记录 
		else c->inti[2] |= 2 << 11; // cd记录 
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	}
}
static void player_skills3_10_1_7 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	int choose = player_skills3_10_1_choose(a, b, c, 7);
	if(choose == -1) return;
	c->inti[0] = choose;
	print_all("Haniel Kaleidoscope\n");
	player_skills3_10_1_use(a, b, c, c->inti[0] + 77, c->inti[0]);
	if((c->inti[1] & (0x01 << 6)) && (c->floati[1] > 1000)) // 有强化 
	{
		c->floati[1] -= 1000;
		if(!(c->inti[2] & 15 << 13)) player_skills3_10_1_use(a, b, c, choose + 77, choose); // 使用技能后无cd 修改mark，防止buff不能重复添加 
	}
	if(!(c->inti[2] & (15 << 13))) c->inti[2] |= 3 << 13; // 使用技能后无cd  cd记录 
}
static void player_skills3_10_1_8 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{
		add_buff_xitong(a, "Raphael的易伤" , 15, 5, 4, // 所有敌人加易伤
		"struct skills", *c, "shenfen" ,j , "floati0", 0.5, "mark", mark);
	}
	
	if(c->inti[7] > 0)
	{
		int cishu = c->inti[7];
		if(cishu > 4) cishu = 4;
		if(c->floati[1] < 100 * cishu) cishu = c->floati[1] / 100;
		c->floati[1] -= 100 * cishu; // 消耗灵力 
		if(cishu)
		{
			add_buff_xitong(a, "Raphael的增伤" , 14, 1, 4, 
			"struct skills", *c, "floati0", 0.2, "mark", mark, "storey", cishu);
			add_buff_xitong(a, "Raphael的加攻" , 10, 1, 4, 
			"struct skills", *c, "floati0", 0.2, "mark", mark, "storey", cishu);
			if(cishu == 4) print_all("Raphael   El Kanaf\n");
		}
		cishu++;
		for(int i = 0; i < cishu; i++)
		{
			int goal = rand_tiqu_mubiao (a);
			if(goal)
			{
				struct cause_damage_transfer e; 
				if(c->inti[1] & (0x01 << 7))
				{
					if ( add_cause_damage (a , &e , tiqucanshu (a , b->shenfen , 0) * 5 , 1 , 1 , b->shenfen , goal , c->position , 1 , 0 ) ) // 直伤
					{
						if(e.type_damage == 1)
						{
							if(e.defense > 0) e.defense = 0;
						}
						else if(e.type_damage == 2)
						{
							if(e.fakang > 0) e.fakang = 0;
						}
						a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
					}
					if ( add_cause_damage (a , &e , tiqucanshu (a , b->shenfen , 0) * 5 , 1 , 1 , b->shenfen , goal , c->position , 2 , 0 ) ) // 直伤
					{
						if(e.type_damage == 1)
						{
							if(e.defense > 0) e.defense = 0;
						}
						else if(e.type_damage == 2)
						{
							if(e.fakang > 0) e.fakang = 0;
						}
						a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
					}
				}
				else
				{
					if ( add_cause_damage (a , &e , tiqucanshu (a , b->shenfen , 0) * 5 , 1 , 1 , b->shenfen , goal , c->position , rand() % 2 , 0 ) ) // 直伤
					{
						if(e.type_damage == 1)
						{
							if(e.defense > 0) e.defense = 0;
						}
						else if(e.type_damage == 2)
						{
							if(e.fakang > 0) e.fakang = 0;
						}
						a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
					}
				}
			}
			else break;
		}
		c->inti[7] += 4;
		if(c->inti[7] > 10) c->inti[7] = 10;
	}
	else
	{
		c->inti[7] = 5;
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	}
	
}
static void player_skills3_10_1_9 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	if(mark >= 77) c->inti[2] |= 3 << 13; // cd记录 
	else c->inti[2] |= 3 << 17; // cd记录 
	print_all("Gabriel March\n");
	if(c->inti[1] & (0x01 << 8)) // 有强化 
	{
		print_all("@s 清除自身所有负面效果\n" , b->name);
		clear_all_debuff ( a , b->shenfen , -1 ) ;
	}
	add_buff_xitong(a, "50%增伤" , 14, 3, 3, "struct skills", *c, "floati0", 0.5, "mark", mark);
	add_buff_xitong(a, "50%加攻" , 10, 3, 3, "struct skills", *c, "floati0", 0.5, "mark", mark);
	if(c->inti[1] & (0x01 << 8)) // 有强化 
	{
		for ( int i = 0 ; i < 5 ; i ++ ) if ( b->bedamage_parametersum[ i ]) b->bedamage_parametersum[ i ] = 0 ; // 清除损伤 
		if(b->hp < 1) unit_hpmax_percentage (a , b->shenfen , (1 - b->hp) * 0.25); // 25%已损失血量 
		c->inti[5] |= 0x01 << 3; // 灵力减损耗 置1 
	}
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
}
static void player_skills3_10_1_10 (struct assemble *a , struct attribute *b , struct skills *c, int mark){
	if(c->inti[1] & (0x01 << 9))
	{
		if(c->inti[6] >= 100)
		{
			print_all("Sandalphon  Halvanhelev\n");
			c->inti[1] &= ~(0x01 << 9); // 强化置0 
			int cishu = c->inti[6] + c->floati[1] / 500;
			float beilv = 10 + 0.1 * cishu;
			for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			{
				add_cause_damage_max (a , tiqucanshu(a, b->shenfen, 0) * beilv , 1 , 0 , b->shenfen , j , c->position , 1 , 0);
			}
			for(int i = 0; i < cishu / 25; i++)
			{
				int goal = rand_tiqu_mubiao (a);
				if(goal)
				{
					add_cause_damage_max (a , tiqucanshu(a, b->shenfen, 0) * beilv / 4 , 1 , 0 , b->shenfen , goal , c->position , 1 , 0);
				}
				else break;
			}
			c->cd = cishu / 20;
		}
		else
		{
			c->inti[6] += 10;
			if(c->floati[1] >= 1000) 
			{
				c->floati[1] -= 1000; // 消耗灵力 
				c->inti[6] += 10;
			}
		}
	}
	else
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		diffuse_cause_damage_3 (a , b->shenfen , c->position , 6 , 3 , 0 , b->goal , 1);
	}
}
static void player_skills3_10_1_use (struct assemble *a , struct attribute *b , struct skills *c, int mark, int sk){ // 使用对应技能 
//	p玩家使用天使 
	if(c->inti[0] != 4) c->inti[5] |= (0x01 << 4); // 使用其他技能时，刷新5的复活  置1 
	if(c->inti[0] == 0) // 使用1时的叠层 
	{
		c->inti[4]++; // 1的累计叠层 
		if(c->inti[1] & (0x01 << 0)) c->inti[4]++; // 强化额外叠加一层 
	}
	if(c->inti[4] > 0)
	{
		int i0 = c->inti[4];
		if(i0 > 16) i0 = 16;
		for(int j = 0; j < int((i0 - 1) / 2) + 1; j++)
		{
			int goal = rand_tiqu_mubiao(a);
			if(!goal) break;
			add_buff_xitong(a, "Metatron的叠层" , 0, -1, 6, 
			"struct skills", *c, "shenfen", goal, "assemble", "list", "storeymax", -1, "storey", 2, "mark", 1);
			add_buff_xitong(a, "Metatron的造成伤害降低" , 14, 1, 5,
			"struct skills", *c, "shenfen" ,goal , "floati0", -0.25, "mark", 0, "qingchu", 0);
			add_buff_xitong(a, "Metatron的攻击力降低" , 10, 1, 5, 
			"struct skills", *c, "shenfen" ,goal , "floati0", -0.25, "mark", 0, "qingchu", 0);
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * (1 + 0.05 * i0) , 1 , 0 , b->shenfen , goal , c->position , 3 , 0);
		}
	}
	switch(sk)
	{
		case 0: player_skills3_10_1_1(a, b, c, mark);break;
		case 1: player_skills3_10_1_2(a, b, c, mark);break;
		case 2: player_skills3_10_1_3(a, b, c, mark);break;
		case 3: player_skills3_10_1_4(a, b, c, mark);break;
		case 4: player_skills3_10_1_5(a, b, c, mark);break;
		case 5: player_skills3_10_1_6(a, b, c, mark);break;
		case 6: player_skills3_10_1_7(a, b, c, mark);break;
		case 7: player_skills3_10_1_8(a, b, c, mark);break;
		case 8: player_skills3_10_1_9(a, b, c, mark);break;
		case 9: player_skills3_10_1_10(a, b, c, mark);break;
	}
}
void player_skills3_10_1 (struct assemble *a , struct attribute *b , struct skills *c){
	if(c->floati[1] <= 0) return; // 灵力为0释放不了技能 
	int choose = player_skills3_10_1_choose(a, b, c, 0);
	if(choose == -1) return;
	c->inti[0] = choose;
	player_skills3_10_1_use(a, b, c, 0, c->inti[0]);
}
void playskills3_10_1_5_be_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 减伤 position = 1000
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] == 4) c->reduce_damage *= 0.5 ; // 50%减伤
	b->next->hanshu (a , b->next , c);
}
void playskills3_10_1_5_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 900
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if ( !dead_jiance ( a , b->buff.shenfen ) ) unit_hp_recover(a, b->buff.shenfen, c->sum / 4);
}
void playskills3_10_1_5_addhp (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position = 1750 
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->sum > 0 && !a->play[ b->buff.shenfen ].die)
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		if((i[1] & (0x01 << 4)) && (i[2] & (0x02 << 7))) // 强化且天使处于cd 
		player_skills3_10_1_add(a , &(a->play[ b->buff.shenfen ]) , &(a->play[ b->buff.shenfen ].skills[ b->buff.skills ]), 
		1000 * c->sum / a->play[b->buff.shenfen].value[3]);
	}
}
void playskills3_10_1_5_revive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 5000 复活
	if (c->dead) 
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		if((i[1] & (0x01 << 4)) && (i[0] == 4) && (i[5] & (0x01 << 4)))
		{
			print_all("Camael\n");
			i[5] &= ~(0x01 << 4); // 置0
			a->play[b->buff.shenfen].hp = 1;
			a->play[b->buff.shenfen].die = 0;
			c->dead = 0;
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void playskills3_10_1_8_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 1000
	if (a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[7] && c->type_direct_damage 
	&& (a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] & (0x01 << 7))) c->reduce_damage *= 0.5 ; // 50%减伤
	b->next->hanshu (a , b->next , c);
}
void playskills3_10_1_3_revive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 6000 复活
	if (c->dead) 
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		float *f = a->play[b->buff.shenfen].skills[b->buff.skills].floati;
		if((i[1] & (0x01 << 2)) && (i[5] & (0x01 << 1)))
		{
			print_all("Zadkiel Dalet\n");
			i[5] &= ~(0x01 << 1); // 置0
			a->play[b->buff.shenfen].die = 0;
			c->dead = 0;
			int success = 0;
			struct attribute_huihe *p2 = xunzhao_attribute_huihe (& (a->play[b->buff.shenfen].begin) , b->buff.id , 500 , &success); 
			if(success) 
			{
				for(int i = 0; i < a->play[b->buff.shenfen].skillsmax; i++) 
					a->play[b->buff.shenfen].skills[i].cd = p2->buff.inti[i]; // cd回溯 
			}
			else cuowu(b->buff.id);
			i[2] = i[3];
			f[1] = f[2];
			a->play[b->buff.shenfen].hp = f[3];
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
static void player_skills3_10_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 3_10展示 
	print_all("灵力: @f  灵力疲倦: @f", c->floati[1], c->floati[0]);
	if(c->inti[4] > 0) print_all(" Metatron 层数: @d", c->inti[4]);
	if(c->inti[0] == 4) print_all(" 处于恢复状态中");
	if(c->inti[7] > 0) print_all(" 飞行: @d", c->inti[7]);
	if(c->inti[1] & (0x01 << 9)) print_all(" Sandalphon 累计灵力: @d", c->inti[6]);
	if(!(c->inti[5] & 0x02)) print_all(" 已使用最后的回溯");
	// 1,10的层数 
}
void playskills3_10_1_huihe_end (struct assemble *a , struct attribute_huihe *b) { // 
	if(!a->play[b->buff.shenfen].die)
	{
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati[0] = 1;
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		i[5] &= ~(0x01); // 将3的本回合已使用置0 
		int i1[10] = {0, 0, 4, 7, 9, 11, 13, 0, 17}, i2[10] = {0, 15, 7, 3, 3, 3, 15, 0, 3, 0};
		for(int j = 0; j < 10; j++) if(i2[j])
		{
			int cd = (i[2] & (i2[j] << i1[j])) >> i1[j];
			if(cd) // 有cd 
			{
				i[2] &= ~(i2[j] << i1[j]); // 先把位置置0
				i[2] |= (cd - 1) << i1[j];
			}
		}
//open_new_line(-1);
//getch();
	}
	b->next->hanshu (a , b->next);
}
void playskills3_10_1 (struct assemble *a , struct attribute *b , struct skills *c) {
	c->hanshu = player_skills3_10_1;  //精灵的英语形式参考立华奏的技能使用英语所以也使用了英语 
	c->id = 3101; // 也是刚好第十个呢 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills3_10_showskills;
//	c->showskills = player_skills3_10_showskills;
	c->floati[0] = 1;  // 灵力疲倦
	c->floati[1] = 6000; // 当前灵力 
	c->floati[2] = 6000; // 3的灵力记录回溯 
	c->floati[3] = 1; // 3的血量记录回溯 
	c->inti[0] = 0;  // 记录上一次使用哪个技能 用于5 
	c->inti[1] = 0;  // 0~9是否强化
	c->inti[2] = 0;  // 2345679 cd 4 3 2 2 2 4 2 int有30位 足够存储 0 4 7 9 11 13 17
	c->inti[3] = 0;  // 3的天使记录回溯 19位 
	c->inti[4] = 0;  // 1的累计叠层 
	c->inti[5] = 0x02;  //0. 本回合是否使用过3//1. 3的复活//2. 是否有使用8，用于飞行Buff //3. 9的灵力减损耗 //4. 5的复活 
	c->inti[6] = 0;  // 10的序号灵力累计 
	c->inti[7] = 0;  // 8的飞行持续回合
//	"Metatron", "Ratziel", "Zaphkiel", "Zadkiel", "Camael", "Michael", "Haniel", "Raphael", "Gabriel", "Sandalphon"}; 
	
	add_buff_xitong(a, "回合开始" , 0, -1, 6, 
	"struct skills", *c, "position", 500, "check", 0, "inti", 5, 0, 0, 0, 0, 0, //	回合开始回血回灵力 position = 500 
	"hanshu_buff", player_skills3_10_attribute_huihe, "assemble", "begin");
	
	add_buff_xitong(a, "Camael减伤" , 16, -1, 5, 
	"struct skills", *c, "qingchu", 0, "check", 0, "mark", 5, 
	"hanshu_buff", playskills3_10_1_5_be_cause);
	
	add_buff_xitong(a, "Camael受伤后回血" , 0, -1, 7,  
	"struct skills", *c, "position", 900, "zhengfu", 1, "mark", 5, 
	"hanshu_buff", playskills3_10_1_5_be, "check", 0, "assemble", "be");
	
	add_buff_xitong(a, "Camael恢复灵力" , 0, -1, 6, 
	"struct skills", *c, "position", 1750, "zhengfu", 1, 
	"hanshu_buff", playskills3_10_1_5_addhp, "check", 0, "assemble", "treatment");
	
	add_buff_xitong(a, "Camael复活" , 0, -1, 7, 
	"struct skills", *c, "position", 5000, "zhengfu", 1, "mark", 5,  
	"hanshu_buff", playskills3_10_1_5_revive, "check", 0, "assemble", "be"); 
	
	add_buff_xitong(a, "Raphael的直伤减伤" , 16, -1, 5, 
	"struct skills", *c, "qingchu", 0, "check", 0, "mark", 8,  
	"hanshu_buff", playskills3_10_1_8_be);
	
	add_buff_xitong(a, "Zaphkiel的回溯" , 0, -1, 7, 
	"struct skills", *c, "position", 6000, "zhengfu", 1, "mark", 3,  
	"hanshu_buff", playskills3_10_1_3_revive, "check", 0, "assemble", "be");
	
	add_buff_xitong(a, "天使cd结算", 0, -1, 5,
	"struct skills", *c, "hanshu_buff", playskills3_10_1_huihe_end, "storey", -1,  // 技能与回合数比较 的技能结束判定 
	"position", 4800, "assemble", "end");
}
















void exchange_skill_3(int choose_ch, int p_lv, int now){
	void (* p_playskills) (struct assemble *a , struct attribute *b , struct skills *c);
	switch ( choose_ch )
		{
			case 1: 
					p_playskills = playskills3_1_1; 
					break;
			case 2: 
					p_playskills = playskills3_2_1; 
					break;
			case 3: 
					p_playskills = playskills3_3_1; 
					break;
			case 4: 
					p_playskills = playskills3_4_1; 
					break;
			case 5: 
					p_playskills = playskills3_5_1; 
					break;
			case 6: 
					p_playskills = playskills3_6_1; 
					break;
			case 7: 
					p_playskills = playskills3_7_1; 
					break;
			case 8: 
					p_playskills = playskills3_8_1; 
					break;
			case 9: 
					p_playskills = playskills3_9_1; 
					break;
			case 10: 
					p_playskills = playskills3_10_1; 
					break;
					
		}
	playskills[ now ] = p_playskills ;
}

