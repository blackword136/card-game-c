// 这里的函数除了add之外，都可以用静态修饰呢 
void enemy_skills1_1_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_1第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
//	print_all("第@d个敌人：@s 进行攻击\n" , b->shenfen , b->name );
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 100%攻击力物理直伤
}
void enemy_skills1_1_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_2_第2个技能 
	c->inti[0] ++ ;
	if ( c->inti[0] >= 3 ) 
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确 
		print_all ("自爆层数已得加到3层\n");
//		print_all("第@d个敌人：@s 进行攻击\n" , b->shenfen , b->name );
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 3 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 300%攻击力物理直伤
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 3) , 1 , 0 , -1 , b->shenfen , -1 , 4 , 0) ; // 流失自身100%血量 
	}
	else print_all ("自爆层数已得加到@d层\n" , c->inti[0]); 
}
void enemy_skills1_1_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 1_1的选择技能 position = 1000 
//	a->play[ b->buff.shenfen ].choose = rand() % a->play[ b->buff.shenfen ].skillsmax ;
//	if(b->next != NULL) b->next->hanshu (a , b->next);
	if ( a->play[ b->buff.shenfen ].hp <= 0.5 ) a->play[ b->buff.shenfen ].choose = 1 ;
	else a->play[ b->buff.shenfen ].choose = 0 ;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemyadd_1_1 (struct assemble *a , struct attribute *b ) { // 添加敌人1-1 
	strcpy (b->name , "自爆机兵");
	b->id = -101 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 2 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills1_1_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "攻击");
	sk->hanshu = enemy_skills1_1_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "自爆");
	sk->hanshu = enemy_skills1_1_2 ;
	sk->inti[0] = 0 ; // 自爆计时 
	enemy_skills_load_xitong(b, sk, 1); 
}

void enemy_skills1_2_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 血量减少检测 position = 500
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->sum > 0 && b->buff.inti[0] && kongzhipandaun ( a , b->buff.shenfen ) != -1 )
	{
		b->buff.inti[0] = 0 ; // 只能触发一次 
		b->buff.time = 1 ; // 该buff没用了，清除掉 
		print_all ("@s受到伤害，触发警报，给予所有敌人攻击力和防御力buff\n",a->play[ b->buff.shenfen ].name);
		for ( int j = 1; j <= 5 ; j ++ ) if (a->play[ j ].die != 1) 
		{
			struct buff p5; 
			int success = 0 ;
			if ( a->play[ j ].id == -103 && ( ! a->play[ j ].skills[1].inti[0]) ) // 若目标羊癫疯 且还未被激活
			{
				print_all ("@s被激活\n" , a->play[ j ].name);
				a->play[ j ].skills[1].inti[0] = 1 ; // 激活 
				struct cause_damage *p2 = xunzhao_cause_damage (& (a->play[ j ].be) , -103 , 500 , &success) ;
				if ( success )
				{
					p2->buff.inti[0] = 0 ; // 只能触发一次 
					p2->buff.time = 1 ; // 该buff没用了，清除掉 
				}
			}
			
			add_buff_xitong(a, "警报的30%加攻" , 10, -1, 4, "struct skills", *c, "floati0", 0.3, "shenfen", j, "storey", -1);
			add_buff_xitong(a, "警报的30%加防" , 11, -1, 4, "struct skills", *c, "floati0", 0.3, "shenfen", j, "storey", -1);
		}
	}
}
void enemyadd_1_2 (struct assemble *a , struct attribute *b ) { // 添加敌人1-2 
	strcpy (b->name , "哨兵");
	b->id = -102 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量 
	int success = 0 ; 
	
	struct cause_damage *p13 = (struct cause_damage *) malloc (sizeof (struct cause_damage)); 
	add_buff (& (p13->buff) , -1 , b->shenfen , 0 , 0 , b->shenfen , b->id , 500 , -1);
	p13->buff.inti[0] = 1 ; // 可激活 
	p13->hanshu = enemy_skills1_2_be; 
	hanshu_cause_damage (xunzhao_cause_damage (& (b->be) , b->id , p13->buff.position , &success) , p13); // 血量减少检测
	strcpy (p13->buff.name , "警报");
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "无技能");
	sk->hanshu = playskills_NULL ;
	enemy_skills_load_xitong(b, sk, 0); 
	 
}

void enemy_skills1_3_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 血量减少检测 position = 500
	b->next->hanshu (a , b->next , c);
	if (c->sum > 0 && b->buff.inti[0]&& kongzhipandaun ( a , b->buff.shenfen ) != -1 )
	{
		b->buff.inti[0] = 0 ; // 只能触发一次 
		b->buff.time = 1 ; // 该buff没用了，清除掉 
		a->play[ b->buff.shenfen ].skills[1].inti[0] = 1 ;
		print_all ("@s受到伤害，已被激活\n" , a->play[ b->buff.shenfen ].name);
	}
}
void enemy_skills1_3_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_3第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
//	print_all("第@d个敌人：@s 进行攻击\n" , b->shenfen , b->name );
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 2 , 1 , 1 , b->shenfen , b->goal , c->position , 2 , 0); // 200%攻击力法术直伤
}
void enemy_skills1_3_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 1_3的选择技能 position = 1000 
	if ( a->play[ b->buff.shenfen ].skills[1].inti[0]) a->play[ b->buff.shenfen ].choose = 1 ; // 被激活使用第二个技能 
	else a->play[ b->buff.shenfen ].choose = 0 ;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemyadd_1_3 (struct assemble *a , struct attribute *b ) { // 添加敌人1-3 
	strcpy (b->name , "羊癫疯");
	b->id = -103 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 2 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills1_3_chooseskills ;
	else cuowu(10009);
	
	struct cause_damage *p13 = (struct cause_damage *) malloc (sizeof (struct cause_damage)); 
	add_buff (& (p13->buff) , -1 , b->shenfen , 0 , 0 , b->shenfen , b->id , 500 , -1);
	p13->buff.inti[0] = 1 ; // 可激活 
	p13->hanshu = enemy_skills1_3_be; 
	hanshu_cause_damage (xunzhao_cause_damage (& (b->be) , b->id , p13->buff.position , &success) , p13); //  血量减少检测
	strcpy (p13->buff.name , "警报");
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "无技能");
	sk->hanshu = playskills_NULL ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "攻击");
	sk->hanshu = enemy_skills1_3_1 ;
	sk->inti[0] = 0 ; // 是否被激活 
	enemy_skills_load_xitong(b, sk, 1); 
}

void enemy_skills1_4_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_4第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "酸液20点减防" , 11, -1, 5, 
	"shenfen", b->goal, "struct skills", *c, "storeymax", -1, "floati0", float(-20), "inti0", 0);
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 100%攻击力物理直伤
}
void enemyadd_1_4 (struct assemble *a , struct attribute *b ) { // 添加敌人1-4 
	strcpy (b->name , "酸液源石虫");
	b->id = -104 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "酸液攻击");
	sk->hanshu = enemy_skills1_4_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills1_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_5第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_bedamage ( a , b->goal , NULL , tiqucanshu (a , b->shenfen , 0) , 2 , 0 , 0); // 造成灼燃损伤 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 1 , 1 , b->shenfen , b->goal , c->position , 2 , 0); // 100%法术直伤
}
void enemyadd_1_5 (struct assemble *a , struct attribute *b ) { // 添加敌人1-5 
	strcpy (b->name , "炽热源石虫");
	b->id = -105 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "炽热攻击");
	sk->hanshu = enemy_skills1_5_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills1_6_2_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 造成伤害 兼半血增伤 
	if (c->type_direct_damage == 1) 
	{
		print_all ("@s触发追加攻击\n" , a->play[ b->buff.laiyuan ].name); 
		add_cause_damage_max (a , tiqucanshu (a , b->buff.laiyuan , 0) , 1 , 0 , b->buff.laiyuan , c->target_damage , b->buff.skills , 1 , 0); // 100%攻击力物理附伤
	}
	b->next->hanshu (a , b->next , c);
}
void enemy_skills1_6_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_6_第2个技能 
	int i1 = -1 , max = -1; 
	float maxi; 
	for (int i = 1; i < 6; i ++) 
		if (a->play[ i ].die == 0 && a->play[ i ].hp > 0 && i != b->shenfen ) // 目标没死且血量大于0 
			if ( a->play[ i ].type > i1) max = i , i1 = a->play[ i ].type , maxi = a->play[ i ].hp; // 最大等级及其位置 
			    else if (a->play[ i ].type == i1 && maxi < a->play[ i ].hp) max = i , maxi = a->play[ i ].hp; // 赋值可判断 
	if ( max == -1 ) max = b->shenfen ; 
	print_all ("选择了@s\n" , a->play[ max ].name ); 
	c->inti[0] = max;
	
	add_buff_xitong(a, "支援掩护" , 0, 3, 6, 
	"struct skills", *c, "position", 2000, "mark", c->id * 10 - b->shenfen, "shenfen", max, 
	"hanshu_buff", enemy_skills1_6_2_cause_damage, "assemble", "cause");
	c->cd = 3 ;
}
void enemy_skills1_6_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 1_6的选择技能 position = 1000 
	if ( !a->play[ b->buff.shenfen ].skills[1].cd ) a->play[ b->buff.shenfen ].choose = 1 ;
	else a->play[ b->buff.shenfen ].choose = 0 ;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills1_6_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 1_6_死亡时清除支援掩护 position = 7000
	if( a->play[b->buff.shenfen].die && b->buff.inti[0])
	{
		b->buff.inti[0] = 0 ;
//		int max = a->play[b->buff.laiyuan].skills[b->buff.skills].inti[0];
		int success = 0 ;
		struct cause_damage *p2 = xunzhao_mark_cause_damage (&(a->play[ a->play[b->buff.laiyuan].skills[b->buff.skills].inti[0] ].cause), 
		b->buff.id, b->buff.id * 10 - b->buff.laiyuan, 2000, &success); 
		if(success) clear_cause_damage(p2);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemyadd_1_6 (struct assemble *a , struct attribute *b ) { // 添加敌人1-6 
	strcpy (b->name , "炮手");
	b->id = -106 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 2 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills1_6_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "攻击");
	sk->hanshu = enemy_skills1_1_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "支援掩护");
	sk->hanshu = enemy_skills1_6_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	add_buff_xitong(a, "死亡时清除支援掩护" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 7000, "hanshu_buff", enemy_skills1_6_be, 
	"struct skills", *sk, "inti0", 1, "assemble", "be", "check", 0);
}

void enemy_skills1_7_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_7_第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_bedamage ( a , b->goal , NULL , tiqucanshu (a , b->shenfen , 0) , 1 , 0 , 0); // 造成侵蚀损伤 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 100%物理直伤
}
void enemy_skills1_7_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 1_7_被动 position = 7000
	if( a->play[b->buff.shenfen].die && b->buff.inti[0])
	{
		b->buff.inti[0] = 0 ;
		for ( int i = 1 ; i < 6 ; i ++ ) if ( i != b->buff.shenfen ) if (a->play[ i ].die != 1)
		{
			add_bedamage ( a , i , NULL , 500 , 1 , 0 , 0); // 造成侵蚀损伤 
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemyadd_1_7 (struct assemble *a , struct attribute *b ) { // 添加敌人1-7 
	strcpy (b->name , "自爆鱼");
	b->id = -107 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "自爆鱼攻击");
	sk->hanshu = enemy_skills1_7_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	add_buff_xitong(a, "自爆鱼自爆" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 7000, "hanshu_buff", enemy_skills1_7_passive, 
	"struct skills", *sk, "inti0", 1, "assemble", "be", "check", 0);
}

void enemy_skills1_8_change ( struct assemble *a , struct attribute *b , struct skills *c ) { // 转换频道 
	c->inti[0] = !c->inti[0];
	print_all("第@d个敌人：@s 频道变为" , b->shenfen , b->name );
	if ( c->inti[0]) print_all("惊喜频道\n");
	else print_all("惊吓频道\n");
}
void enemy_skills1_8_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_8_第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_bedamage ( a , b->goal , NULL , tiqucanshu (a , b->shenfen , 0) , 0 , 0 , 0); // 造成神经损伤 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 2 , 1 , 1 , b->shenfen , b->goal , c->position , 2 , 0); // 200%法术直伤
	if ( rand() % 2 ) enemy_skills1_8_change ( a , b , c ) ;
}
void enemy_skills1_8_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_8_第2个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	struct parametersum_transfer addhp; 
	addhp.value = tiqucanshu (a , b->goal , 3) * 0.2; 
	a->play[ b->goal ].treatment.hanshu (a , & (a->play[ b->goal ].treatment) , & addhp); 
	enemy_skills1_8_change ( a , b , &( b->skills[0]) ) ;
}
void enemy_skills1_8_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 1_8的选择技能 position = 1000 
	if ( a->play[ b->buff.shenfen ].skills[0].inti[0]) a->play[ b->buff.shenfen ].choose = 1 ;
	else a->play[ b->buff.shenfen ].choose = 0 ;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills1_8_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 受击 
	if (c->type_direct_damage && b->buff.inti[0] != a->huihe)
	{
		b->buff.inti[0] = a->huihe ; // 标记每回合只能触发一次转换 
		enemy_skills1_8_change ( a , &( a->play[ b->buff.shenfen ]) , &( a->play[ b->buff.shenfen ].skills[0]) ); // 转换频道 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemy_skills1_8_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示 
	if ( b->buff.inti[i - 1]) 
	{
		if(a->play[i].id == -108) // 如果目标对象是电视机 
		{
			if ( a->play[i].skills[0].inti[0]) print_13("惊喜频道 " );
			else print_13("惊吓频道 " );	
		}
		else
		{
			b->buff.inti[i - 1] = 0;
			b->buff.storey -- ; 
			if(!b->buff.storey) b->buff.time = 1; // 没有 
		}
	}
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , i);
}
void enemyadd_1_8 (struct assemble *a , struct attribute *b ) { // 添加敌人1-8 
	strcpy (b->name , "破损电视机");
	b->id = -108 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 2 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills1_8_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "惊吓播报");
	sk->hanshu = enemy_skills1_8_1 ;
	sk->inti[0] = rand()%2 ; // 设置状态 
	enemy_skills_load_xitong(b, sk, 0); 
//	频道转换 
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "惊喜综艺");
	sk->hanshu = enemy_skills1_8_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	struct showenemy *p4 = xunzhao_showenemy (& (a->showenemy) , b->id , 1000 , &success) ;
	if ( success )
	{
		p4->buff.inti[ b->shenfen - 1 ] = 1 ;
		p4->buff.storey ++ ;
		if ( p4->buff.time >= 0 ) p4->buff.time = -1;
	}
	else 
	{
		add_buff_xitong(a, "破损电视机状态展示" , 0, -1, 6, "inti", 5, 0, 0, 0, 0, 0,  
		"struct skills", *sk, "position", 1000, "hanshu_buff", enemy_skills1_8_showenemy, "check", 0, "assemble", "showenemy");
		p4 = xunzhao_showenemy (& (a->showenemy) , sk->id , 1000 , &success) ;
		if ( success ) p4->buff.inti[ b->shenfen - 1 ] = 1 ;
		else cuowu(b->id);
	}
	
	add_buff_xitong(a, "受到直伤时转换状态" , 0, -1, 7, 
	"struct skills", *sk, "position", 500, "shenfen", b->shenfen, "inti0", -1, 
	"hanshu_buff", enemy_skills1_8_be, "check", 0, "assemble", "be");
}


void enemy_skills1_9_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 受击 
	if (c->type_direct_damage && b->buff.inti[0] != a->huihe)
	{
		b->buff.inti[0] = a->huihe ; // 标记每回合只能触发一次
		add_buff_xitong(a, "文档的屏障" , 23, 2, 3, "buff", b->buff, "inti0", 1, "shenfen", 0); // inti[0] = 1; // 自毁开启 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemy_skills1_9_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_9第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	int success = 0 ;
	struct cause_damage *p2 = xunzhao_cause_damage(& (a->play[ b->goal ].be) , c->id , 700 , & success ) ; 
	if (success)
	{
		clear_cause_damage(p2);
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 100%物理直伤
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3 , 1 , 1 , b->shenfen , b->goal , c->position , 2 , 0); // 300%法术直伤
	}
	else 
	{
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 100%物理直伤
	}
}
void enemyadd_1_9 (struct assemble *a , struct attribute *b ) { // 添加敌人1-9 
	strcpy (b->name , "文档");
	b->id = -109 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "文档攻击");
	sk->hanshu = enemy_skills1_9_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	add_buff_xitong(a, "受到直伤时为目标添加屏障" , 0, -1, 7, 
	"struct skills", *sk, "position", 500, "shenfen", b->shenfen, "inti0", -1, 
	"hanshu_buff", enemy_skills1_9_be, "check", 0, "assemble", "be");
}

void enemy_skills1_10_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 7000  自爆
	if( a->play[b->buff.shenfen].die && b->buff.inti[0])
	{
		b->buff.inti[0] = 0 ;
		int sk = a->play[b->buff.shenfen].skills[0].inti[0];
		if(a->play[0].skills[sk].id == 3091)
		{
			a->play[0].skills[sk].inti[0] = 0; // 使投射冷却为0 
			for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			{
				add_buff_xitong(a, "眩晕" , 1, 1, 2, "buff", b->buff, "shenfen", j);
				add_cause_damage_max (a , tiqucanshu (a , 0 , 0) * 10 , 1 , 0 , 0 , j , sk , 2 , 0);
			}
		}
		else cuowu(b->buff.id);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemyadd_1_10_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 敌人回合开始 100
	if(a->play[0].skills[a->play[b->buff.shenfen].skills[0].inti[0]].id == 3091)
	{
		if(diffuse_tiqu_mubiao(a, b->buff.shenfen, 1)) 
			add_buff_xitong(a, "眩晕" , 1, 1, 2, "struct skills", // 长难句？ 
			a->play[0].skills[a->play[b->buff.shenfen].skills[0].inti[0]], "shenfen", diffuse_tiqu_mubiao(a, b->buff.shenfen, 1));
		if(diffuse_tiqu_mubiao(a, b->buff.shenfen, -1)) 
			add_buff_xitong(a, "眩晕" , 1, 1, 2, "struct skills", 
			a->play[0].skills[a->play[b->buff.shenfen].skills[0].inti[0]], "shenfen", diffuse_tiqu_mubiao(a, b->buff.shenfen, -1));
	}
	else cuowu(b->buff.id);
	b->next->hanshu (a , b->next);
}
void enemyadd_1_10 (struct assemble *a , struct attribute *b ) { // 添加敌人1-10 
	strcpy (b->name , "战术装备");
	b->id = -110 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "倒计时");
	sk->hanshu = playskills_NULL ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	add_buff_xitong(a, "禁疗", 21, -1, 7, 
	"struct skills", *sk, "zhengfu", -1, "qingchu", 0, "position", 1500, "floati0", 1, "check", 0, 
	"hanshu_buff", treatment_beilv_hanshu_xitong);
	
	add_buff_xitong(a, "回合开始" , 0, -1, 6, 
	"struct skills", *sk, "position", 100, "check", 0, "shenfen", b->shenfen, 
	"hanshu_buff", enemyadd_1_10_attribute_huihe, "assemble", "begin");
	
	add_buff_xitong(a, "自爆" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 7000, "hanshu_buff", enemy_skills1_10_passive, 
	"struct skills", *sk, "inti0", 1, "assemble", "be", "check", 0);
	
	add_buff_xitong(a, "战术装备伤害失效" , 16, -1, 7, 
	"struct skills", *sk, "position", 1500, "shenfen", b->shenfen, "inti", 3, 1, 0, 0x38, //仅受到流失伤害 
	"check", 0, "floati0", 0, "qingchu", 0);
}

static int enemy_skills3_5_1_phase_change (struct assemble *a , struct attribute *b); // 阶段切换 
void enemy_skills2_1_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 受击 
	if (c->type_direct_damage && b->buff.inti[0] != a->huihe)
	{
		b->buff.inti[0] = a->huihe ; // 标记每回合只能触发一次
		a->play[b->buff.laiyuan].skills[b->buff.skills].inti[0] = 1;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemy_skills2_1_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 2_1第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "", 3, 3, 3, "shenfen", b->goal, "laiyuan", b->shenfen, "storey", 1 + c->inti[0]); // 添加寒冷 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3 , 1 , 1 , b->shenfen , b->goal , c->position , 2 , 0); // 300%法术直伤
	c->inti[0] = 0;
}
void enemyadd_2_1 (struct assemble *a , struct attribute *b ) { // 添加敌人2-1 
	strcpy (b->name , "冰柱");
	b->id = -201 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "寒冷攻击");
	sk->hanshu = enemy_skills2_1_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->inti[0] = 0;
	
	add_buff_xitong(a, "受到直伤时下次技能额外造成寒冷" , 0, -1, 7, 
	"struct skills", *sk, "position", 500, "shenfen", b->shenfen, "inti0", -1, 
	"hanshu_buff", enemy_skills2_1_be, "check", 0, "assemble", "be");
}

void enemy_skills2_2_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示 
	if(b->buff.inti[ i - 1 ]) 
	{
		if(a->play[i].id == -202) // 如果目标对象是
		{
			print_13("倒计时: @d ", a->play[i].skills[0].inti[0]);
		}
		else
		{
			b->buff.inti[ i - 1 ] = 0;
			b->buff.storey -- ; 
			if(!b->buff.storey) b->buff.time = 1; // 没有 
		}
	}
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , i);
}
void enemy_skills2_2_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 2_2第1个技能 
	if(c->inti[0] > 0) c->inti[0]--;
	else // 倒计时为0释放此技能 
	{
		for(int j = 1; j <= 5; j++) if(a->play[j].id == -305) // 寻找迷迭香 
		{
			if(a->play[j].skills[0].inti[0] != 3) // 不是第三阶段 
				a->play[j].skills[2].hanshu(a, &a->play[j], &a->play[j].skills[2]); // 释放技能捕获 
			return;
		}
	}
}
void enemy_skills2_2_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 7000
	if( a->play[b->buff.shenfen].die && b->buff.inti[0])
	{
		b->buff.inti[0] = 0 ;
		for(int j = 1; j <= 5; j++) if(a->play[j].id == -305) // 寻找迷迭香 
		{
			print_all("战术装备自爆!\n");
			int *i1 = a->play[j].skills[0].inti;
			if(i1[0] == 1) // 迷迭香一阶段 
			{
				if(!a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1])
				{ // 非迷迭香俘获导致死亡 
					if(i1[1] > 0) i1[1]--;
					if(!i1[1]) enemy_skills3_5_1_phase_change(a, &a->play[j]);
				}
			}
			else if(i1[0] == 2) 
			{
				i1[1]++; // 迷迭香二阶段  战术装备死亡时增加层数 
				if(!a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1] && i1[4] <= a->huihe) 
					i1[2] = 2, i1[4] = a->huihe + 3; // 非迷迭香俘获导致死亡 进入两回合解除防备 
			}
			break;
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemyadd_2_2 (struct assemble *a , struct attribute *b ) { // 添加敌人2-2 
	strcpy (b->name , "迷迭香的战术装备");
	b->id = -202 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "战术装备倒计时");
	sk->hanshu = enemy_skills2_2_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->inti[0] = 3; // 倒计时
	sk->inti[1] = 0; // 标记是否迷迭香俘获导致死亡，为1时表示迷迭香俘获导致死亡 
	
	add_buff_xitong(a, "", 32, -1, 1, "shenfen", b->shenfen); // 免控 
	
	add_buff_xitong(a, "战术装备自爆" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 7000, "hanshu_buff", enemy_skills2_2_passive, 
	"struct skills", *sk, "inti0", 1, "assemble", "be", "check", 0);
	
	add_buff_xitong(a, "禁疗", 21, -1, 7, 
	"struct skills", *sk, "zhengfu", -1, "qingchu", 0, "position", 1500, "floati0", 1, "check", 0, 
	"hanshu_buff", treatment_beilv_hanshu_xitong);
	
	int success;
	struct showenemy *p4 = xunzhao_showenemy (& (a->showenemy) , sk->id , 1000 , &success) ;
	if ( success )
	{
		p4->buff.inti[ b->shenfen - 1 ] = 1 ;
		p4->buff.storey ++ ;
		if ( p4->buff.time >= 0 ) p4->buff.time = -1;
	}
	else 
	{
		add_buff_xitong(a, "战术装备倒计时" , 0, -1, 6, 
		"inti", 5, 0, 0, 0, 0, 0, "struct skills", *sk, "position", 1000, 
		"hanshu_buff", enemy_skills2_2_showenemy, "check", 0, "assemble", "showenemy");
		struct showenemy *p4 = xunzhao_showenemy (& (a->showenemy) , sk->id , 1000 , &success) ;
		if ( success ) 
		{
			p4->buff.inti[ b->shenfen - 1 ] = 1 ;
		}
		else cuowu(b->id);
	}
}

void enemy_skills3_5_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 二阶段双抗 三阶段血上限
	int *i = a->play[ b->buff.laiyuan ].skills[0].inti;
	if(!i[2]) c->magnification_ride += 0.1 * i[1]; // 不处于限制时间段 
	b->next->hanshu (a , b->next , c); 
}
void enemy_skills3_5_add_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 三阶段增伤 position = 2000
	c->add_damage += 0.2 * a->play[ b->buff.laiyuan ].skills[0].inti[1];
	b->next->hanshu (a , b->next , c);
}
void enemy_skills3_5_begin (struct assemble *a , struct attribute_huihe *b) {  // position = 8000
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	if (i[0] == 2) // 处于二阶段期间 
	{
		if(i[2])  // 被动失效阶段 不生成战术装备 
		{
			print_all("心绪力场失效，无法召唤战术装备\n");
			i[2]--;
		}
		else
		{
			for (int j = 1; j < 6; j ++) if (a->play[j].die) // 生成战术装备
			{
				clear_attribute (&a->play[j]); // 清除使用过的链表 
				cope_attribute (&a->play[j], j); // 生成链表 
				enemyadd_2_2 (a ,&a->play[j]); // 赋值 
				print_all("@s: 在@d生成\n",a->play[j].name, j); 
				
				add_buff_xitong(a, "防御力增加" , 11, -1, 5, 
				"buff", b->buff, "zhengfu", 1, "shenfen", j, "qingchu", 0,
				"hanshu_buff", enemy_skills3_5_parametersum);
				
				add_buff_xitong(a, "法抗增加" , 12, -1, 5, 
				"buff", b->buff, "zhengfu", 1, "shenfen", j, "qingchu", 0,
				"hanshu_buff", enemy_skills3_5_parametersum);
				
				break;
			}
			else if(j == 5) // 没有位置时使迷迭香释放俘获 
				a->play[b->buff.shenfen].skills[2].hanshu(a, &a->play[b->buff.shenfen], &a->play[b->buff.shenfen].skills[2]); 
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills3_5_end (struct assemble *a , struct attribute_huihe *b) {  // position = 8000
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	if (i[0] == 3 && i[1] > 0) // 三阶段
	{
		i[1]--; // 减少一层buff  添加减疗和易伤 
		i[3] = 1; // 标记消耗buff 
		add_buff_xitong(a, "迷迭香的减疗" , 21, -1, 4, 
		"buff", b->buff, "storeymax", -1, "qingchu", 0, "floati", 1, -0.1);
		add_buff_xitong(a, "迷迭香的易伤" , 15, -1, 4, 
		"buff", b->buff, "storeymax", -1, "qingchu", 0, "floati", 1, 0.2);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
static int enemy_skills3_5_1_phase_change (struct assemble *a , struct attribute *b) { // 阶段切换 
	if(b->skills[0].inti[0] == 1) // 阶段1进入阶段2 
	{
		b->skills[0].inti[0] = 2; // 二阶段 
		print_all("迷迭香进入二阶段!\n"); 
		b->hp = 1;
		b->die = 0;
		
		add_buff_xitong(a, "", 31, 1, 1, "shenfen", b->shenfen); // 进入一回合无敌 
		
		add_buff_xitong(a, "添加战术装备" , 0, -1, 6, 
		"struct skills", b->skills[0], "check", 0, "position", 8000, "shenfen", b->shenfen, 
		"hanshu_buff", enemy_skills3_5_begin, "assemble", "begin");
		
		for (int j = 1; j < 6; j ++) if (!a->play[j].die) // 向所有敌人添加双抗 
		{
			add_buff_xitong(a, "防御力增加" , 11, -1, 5, 
			"struct skills", b->skills[0], "zhengfu", 1, "shenfen", j, "qingchu", 0,
			"hanshu_buff", enemy_skills3_5_parametersum);
			
			add_buff_xitong(a, "法抗增加" , 12, -1, 5, 
			"struct skills", b->skills[0], "zhengfu", 1, "shenfen", j, "qingchu", 0,
			"hanshu_buff", enemy_skills3_5_parametersum);
		}
		return 1;
	}
	else  // 阶段2进入阶段3 
	{
		b->skills[0].inti[0] = 3; // 三阶段 
		b->skills[0].inti[2] = 0; 
		print_all("迷迭香进入三阶段!\n"); 
		b->hp = 1;
		b->die = 0;
		add_buff_xitong(a, "", 31, 2, 1, "shenfen", b->shenfen); // 进入两回合无敌 
		
		add_buff_xitong(a, "回合结束判断" , 0, -1, 6, 
		"struct skills", b->skills[0], "check", 0, "position", 4800, 
		"hanshu_buff", enemy_skills3_5_end, "assemble", "end", "shenfen", b->shenfen);
		
		add_buff_xitong(a, "50%加攻" , 10, -1, 6, 
		"struct skills", b->skills[0], "floati", 1, 0.5, "qingchu", 0, "check", 0, "mark", 3, "shenfen", b->shenfen);
		
		add_buff_xitong(a, "生命上限增加" , 13, -1, 6, 
		"struct skills", b->skills[0], "zhengfu", 1, "shenfen" ,b->shenfen, "qingchu", 0, "check", 0, 
		"hanshu_buff", enemy_skills3_5_parametersum);
		
		add_buff_xitong(a, "造成伤害增加" , 14, -1, 5, 
		"struct skills", b->skills[0], "qingchu", 0, "check", 0, "shenfen" ,b->shenfen, 
		"hanshu_buff", enemy_skills3_5_add_damage);
		
		for(int j = 1; j <= 5; j++) 
		while(a->play[j].id == -202 && !a->play[j].die) // 清除所有战术装备 
		{
			a->play[j].skills[0].inti[1] = 1;
			add_cause_damage_max(a, tiqucanshu(a, j, 3), 1, 0, -1, j, -1, 4, 0); // 流失血上限 
		}
		return 0;
	}
}
void enemy_skills3_5_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 7000 复活 
	if( a->play[b->buff.shenfen].die && b->buff.inti[0])
	{
		b->buff.inti[0] = enemy_skills3_5_1_phase_change(a, &a->play[b->buff.shenfen]);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemy_skills3_5_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 减伤
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
	if(i[0] == 2)
	{
		if(!i[2]) c->reduce_damage *= 0.4 ; // 第二阶段 不眩晕时拥有60%减伤 
	}
	else if(i[0] == 3) c->reduce_damage *= 0.1 ; // 第二阶段 90%减伤 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if(i[0] == 3 && c->type_direct_damage && !a->play[b->buff.shenfen].die) // 第三阶段受到直伤 
		add_cause_damage_max (a , tiqucanshu(a, b->buff.shenfen, 0) * 0.5 , 1 , 0 , b->buff.laiyuan , c->source_damage , b->buff.skills , 3 , 0);
}
void enemy_skills3_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_5第1个技能 
	if(c->inti[0] == 1) // 一阶段释放技能 
	{
//		生成战术装备 
		for (int j = 1; j < 6; j ++) if (a->play[j].die) // 生成战术装备
		{
			clear_attribute (&a->play[j]); // 清除使用过的链表 
			cope_attribute (&a->play[j], j); // 生成链表 
			enemyadd_2_2 (a ,&a->play[j]); // 赋值 
			print_all("@s: 在@d生成\n",a->play[j].name, j); 
			add_buff_xitong(a, "减伤" , 16, 3, 4,
			"struct skills", *c, "mark", 1, "floati", 1, 0.4, "shenfen", j);
			return;
		}
	}
	else if(c->inti[0] == 2) // 二阶段释放技能 
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 提取选择目标
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
//		检测目标处于眩晕则造成斩杀 
		struct control_transfer p;
		a->play[b->goal].control.hanshu(a, &(a->play[b->goal].control), &p); // 寻找眩晕 
		if(p.vertigo) add_cause_damage_max(a, tiqucanshu(a, b->goal, 3), 1, 0, b->shenfen, b->goal, c->position, 3, 0); // 斩杀 
		int sum = 0;
		for(int j = 1; j <= 5; j++) if(a->play[j].id == -202 && !a->play[j].die) sum++;
		for(int i = 0; i <= sum; i++)
		{
			struct cause_damage_transfer e;
			if ( add_cause_damage (a , &e , tiqucanshu (a , b->shenfen , 0) * (1 + !i), 1, !i, b->shenfen, b->goal, c->position, 1, 0)) // 物理伤害，首段直伤翻倍 
			{
				e.defense -= a->play[b->goal].value[1] * (0.5 + 0.25 * sum); // 无视基础防御 
				a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , &e);
			}
		}
		if(c->inti[0] == 2) // 防止出现直伤期间被进3阶段，导致在3阶段还有战术装备 
		{
			for (int j = 1; j < 6; j ++) if (a->play[j].die) // 生成战术装备
			{
				clear_attribute (&a->play[j]); // 清除使用过的链表 
				cope_attribute (&a->play[j], j); // 生成链表 
				enemyadd_2_2 (a ,&a->play[j]); // 赋值 
				print_all("@s: 在@d生成\n",a->play[j].name, j); 
				
				add_buff_xitong(a, "防御力增加" , 11, -1, 5, 
				"struct skills", b->skills[0], "zhengfu", 1, "shenfen", j, "qingchu", 0,
				"hanshu_buff", enemy_skills3_5_parametersum);
				
				add_buff_xitong(a, "法抗增加" , 12, -1, 5, 
				"struct skills", b->skills[0], "zhengfu", 1, "shenfen", j, "qingchu", 0,
				"hanshu_buff", enemy_skills3_5_parametersum);
				
				break;
			}
			else if(j == 5) add_buff_xitong(a, "眩晕" , 1, 1, 2, "struct skills", *c, "shenfen", b->goal); // 若没有位置则造成眩晕
		}
	}
	else
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 提取选择目标
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		if(c->inti[3])
		{
			c->inti[3] = 0;
			print_all("@s 所有正面效果被清除\n" , a->play[b->goal].name);
			clear_all_debuff ( a , b->goal , 1 ) ;
		}
		add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 5, 1, 1, b->shenfen, b->goal, c->position, 1, 0); // 物理直伤 
		add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2, 1, 1, b->shenfen, b->goal, c->position, 2, 0); // 法术直伤 
		add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 3) * 0.06, 1, 0, -1, b->shenfen, -1, 4, 0); // 流失6% 
	}
}
void enemy_skills3_5_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_5第2个技能  振幅
	print_all("@s 清除自身所有负面效果\n" , b->name);
	clear_all_debuff ( a , b->shenfen , -1 ) ;
	add_buff_xitong(a, "50%增伤" , 14, 2, 3, "struct skills", *c, "floati0", 0.5, "shenfen", b->shenfen);
	add_buff_xitong(a, "50%加攻" , 10, 2, 4, "struct skills", *c, "floati0", 0.5, "mark", 4, "shenfen", b->shenfen);
}
void enemy_skills3_5_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_5第3个技能  捕获
	print_all("捕获\n");
	int sum = 0;
	for(int j = 1; j <= 5; j++) if(a->play[j].id == -202 && !a->play[j].die) sum++;
	for(int j = 1; j <= 5; j++) 
	while(a->play[j].id == -202 && !a->play[j].die)
	{
		a->play[j].skills[0].inti[1] = 1;
		add_cause_damage_max(a, tiqucanshu(a, j, 3), 1, 0, -1, j, -1, 4, 0); // 流失血上限 
	}
	if(sum)
	{
		add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 5, 1, 0, b->shenfen, 0, 0, 3, 0); // 对玩家造成攻击力500%真伤附伤
		add_buff_xitong(a, "眩晕" , 1, 1, 2, "struct skills", *c, "shenfen", 0); 
		if(b->skills[0].inti[0] == 1) add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 3) * 0.1 * sum, 1, 0, -1, b->shenfen, -1, 4, 0); // 流失血上限百分比
	}
}
void enemy_skills3_5_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 1_1的选择技能 position = 1000 
	int *i = a->play[ b->buff.shenfen ].skills[0].inti;
	if(i[0] == 2)
	{
		if(i[2] || ((a->play[ b->buff.shenfen ].choose == 0) && (rand() % 2))) a->play[ b->buff.shenfen ].choose = 1 ; // 控制期间使用增幅 上一次使用投射时，有50%使用增幅
		else a->play[ b->buff.shenfen ].choose = 0 ; // 
	}
	else a->play[ b->buff.shenfen ].choose = 0 ;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills3_5_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示 
	if(a->play[i].id == -305)
	{
		int *i1 = a->play[ b->buff.laiyuan ].skills[0].inti;
		if(i1[0] == 1) print_13("第一阶段 ");
		else if(i1[0] == 2) 
		{
			if(i1[2]) print_13("第二阶段  心绪力场失效中: @d ", i1[2]);
			else print_13("第二阶段 ");
		}
		else print_13("最终思维崩坏阶段 ");
		print_13("buff层数: @d ", i1[1]);
	}
	b->next->hanshu (a , b->next , i);
}
void enemyadd_3_5 (struct assemble *a , struct attribute *b ) { // 添加敌人3-5 
	strcpy (b->name , "虚实之握 迷迭香");
	b->id = -305 ;
	b->type = 2 ; // boss
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 3 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills3_5_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & (b->skills[0]) ;
	strcpy (sk->skillsname , "投射"); // 
	sk->hanshu = enemy_skills3_5_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->inti[0] = 1; // 阶段 
	sk->inti[1] = 15; // buff层数 
	sk->inti[2] = 0; // 被动心绪力场失效持续时间 
	sk->inti[3] = 0; // 三阶段是否消耗buff 
	sk->inti[4] = -1; // 二阶段心绪力场失效是否能触发 
	 
	add_buff_xitong(a, "心绪力场" , 16, -1, 6, 
	"struct skills", *sk, "check", 0, "shenfen" ,b->shenfen, 
	"qingchu", 0, "check", 0, "hanshu_buff", enemy_skills3_5_be);
	
	add_buff_xitong(a, "", 32, -1, 1, "shenfen", b->shenfen); // 免控 
	
	add_buff_xitong(a, "死亡时进入下阶段" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 7000, "hanshu_buff", enemy_skills3_5_passive, 
	"struct skills", *sk, "inti0", 1, "assemble", "be", "check", 0);
	
	add_buff_xitong(a, "迷迭香阶段展示" , 0, -1, 5, 
	"struct skills", *sk, "position", 1000,
	"hanshu_buff", enemy_skills3_5_showenemy, "check", 0, "assemble", "showenemy");

	sk = &(b->skills[1]) ;
	strcpy (sk->skillsname , "振幅");
	sk->hanshu = enemy_skills3_5_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = &(b->skills[2]) ;
	strcpy (sk->skillsname , "捕获");
	sk->hanshu = enemy_skills3_5_3 ;
	enemy_skills_load_xitong(b, sk, 2); 
}

void enemy_skills2_3_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 2_3第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	int success;
	xunzhao_list(& (a->play[b->goal].list) , -13 , 0 , &success); // 处于撕裂损伤爆发 
	if(success)
	{
		add_buff_xitong(a, "2型加攻" , 10, -1, 5, 
		"struct skills", *c, "floati0", 0.1, "storeymax", -1,
		"shenfen", b->shenfen, "qingchu", 0);
	}
	add_buff_xitong(a, "2型加攻" , 10, -1, 5, 
	"struct skills", *c, "floati0", 0.1, "storeymax", -1,
	"shenfen", b->shenfen, "qingchu", 0);
	xunzhao_list(& (a->play[b->goal].list) , -14 , 0 , &success); // 凋亡 
	if(success)
	{
		struct parametersum *p = xunzhao_parametersum(&b->parametersum[0], c->id, 500, &success);
		if(success)
		for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die && j != b->shenfen)
			add_buff_xitong(a, "2型 加攻" , 10, 1, 4, 
			"struct skills", *c, "floati0", 0.1, "storey", p->buff.storey, "shenfen", j);
	}
	struct parametersum *p = xunzhao_parametersum(&b->parametersum[0], c->id, 500, &success);
	if(success && p->buff.storey >= 10)
	{
		add_buff_xitong(a, "2型加攻" , 10, -1, 6, 
		"struct skills", *c, "floati0", 0.1, "storeymax", -1, "storey", 1,
		"shenfen", b->shenfen, "qingchu", 0);
		add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2, 1, 1, b->shenfen, b->goal, c->position, 3, 0);
	}
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2, 1, 1, b->shenfen, b->goal, c->position, 3, 0);
}
void enemyadd_2_3 (struct assemble *a , struct attribute *b ) { // 添加敌人2-3 
	strcpy (b->name , "天使分身 2型");
	b->id = -203 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "HAND SONIC VERSION.2");
	sk->hanshu = enemy_skills2_3_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills2_4_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 2_4第1个技能 
	print_all("@s 清除所有敌人的负面效果\n" , b->name);
	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die)
		clear_all_debuff ( a , j , -1 ) ;
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	print_all("@s 所有正面效果被清除\n" , a->play[b->goal].name);
	clear_all_debuff ( a , b->goal , 1 ) ;
}
void enemy_skills2_4_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 2_4第2个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	c->cd = 2;
	add_bedamage ( a , b->goal , NULL , tiqucanshu(a, b->shenfen, 0) * 3 , 4 , 0 , 0); // 攻击力300%凋亡损伤 
}
void enemy_skills2_4_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 2_4第3个技能 
	c->cd = 3;
	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die)
		add_buff_xitong(a, "3型 屏障" , 23, 3, 4, 
		"struct skills", *c, "storey", 7 - live_enemy_number(a), "inti1", 0x33, // 仅对物法生效 
		"shenfen", j);
}
void enemy_skills2_4_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 2_4的选择技能 position = 1000 
	int success;
	xunzhao_list(&(a->play[0].list) , -14 , 0 , &success); // 凋亡 
	if(!success && !a->play[b->buff.shenfen].skills[1].cd) a->play[ b->buff.shenfen ].choose = 1;
	else if(!a->play[b->buff.shenfen].skills[2].cd) a->play[ b->buff.shenfen ].choose = 2;
	else a->play[ b->buff.shenfen ].choose = 0;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemyadd_2_4 (struct assemble *a , struct attribute *b ) { // 添加敌人2-4 
	strcpy (b->name , "天使分身 3型");
	b->id = -204 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 3 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills2_4_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "HAND SONIC VERSION.3");
	sk->hanshu = enemy_skills2_4_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "HOWLING");
	sk->hanshu = enemy_skills2_4_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = & ( b->skills[2]) ;
	strcpy (sk->skillsname , "DELAY");
	sk->hanshu = enemy_skills2_4_3 ;
	enemy_skills_load_xitong(b, sk, 2); 
}

void enemy_skills2_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 2_5第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	int success1, success2, storey = 1;
	xunzhao_list(& (a->play[b->goal].list) , -13 , 0 , &success1); // 撕裂
	xunzhao_list(& (a->play[b->goal].list) , -14 , 0 , &success2); // 凋亡 
	if(success1) storey++;
	if(success2) storey++;
	if(success1 && !success2)
	{
		struct bedamage_transfer b1;
		add_bedamage ( a , b->goal , &b1 , tiqucanshu(a, b->shenfen, 0) * 0.5 , 4 , 0 , 0);
		if(b1.baofa) storey++;
	}
	if(success2 && !success1)
	{
		struct bedamage_transfer b1;
		add_bedamage ( a , b->goal , &b1 , tiqucanshu(a, b->shenfen, 0) * 0.5 , 3 , 0 , 0);
		if(b1.baofa) storey++;
	}
	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die)
		add_buff_xitong(a, "4型 增伤" , 14, 3, 5, 
		"struct skills", *c, "floati", 1, 0.1, "storeymax", -1, "storey", storey, 
		"shenfen", j);
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2, 1, 1, b->shenfen, b->goal, c->position, 3, 0);
}
void enemyadd_2_5 (struct assemble *a , struct attribute *b ) { // 添加敌人2-5 
	strcpy (b->name , "天使分身 4型");
	b->id = -205 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "HAND SONIC VERSION.4");
	sk->hanshu = enemy_skills2_5_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills2_6_be3 (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 1000
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if(c->type_damage == 3 && c->sum > 0)
		add_bedamage ( a , c->target_damage , NULL , c->sum * 0.5 , 3 , 0 , 0); // 伤害量50%的撕裂 
}
void enemy_skills2_6_be4 (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 500
	if(c->type_damage == 3 && c->type_direct_damage) // 真实直伤 
	{
		int success;
		xunzhao_list(& (a->play[c->target_damage].list) , -14 , 0 , &success); // 凋亡 
		if(success)
			add_buff_xitong(a, "5型 易伤" , 15, 2, 4, 
			"buff", b->buff, "shenfen", c->target_damage, "storeymax", -1, "floati", 1, 0.1);
	}
	b->next->hanshu (a , b->next , c);
}
void enemy_skills2_6_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 2_6第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	int success;
	xunzhao_list(& (a->play[b->goal].list) , -13 , 0 , &success); // 撕裂
	if(!success)
		add_buff_xitong(a, "5型 真伤转损伤" , 0, 2, 7, 
		"struct skills", *c, "shenfen", b->goal, "zhengfu", -1, "mark", 1, 
		"hanshu_buff", enemy_skills2_6_be3, "position", 1000, "assemble", "be");
	
	xunzhao_list(& (a->play[b->goal].list) , -14 , 0 , &success); // 凋亡 
	if(success)
		add_buff_xitong(a, "5型 真伤转易伤" , 0, 2, 7, 
		"struct skills", *c, "shenfen", b->goal, "zhengfu", -1, "qingchu", 1, 
		"hanshu_buff", enemy_skills2_6_be4, "position", 500, "assemble", "be");
		
	add_buff_xitong(a, "5型 易伤" , 15, 2, 5, 
	"struct skills", *c, "shenfen", b->goal, "storeymax", -1, "floati0", 0.1, "mark", 2);
	
	struct cause_damage *p = xunzhao_mark_cause_damage(&a->play[b->goal].be, c->id, 2, 1000, &success);
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * (2 + (success ? p->buff.storey * 0.2 : 0)), 1 , 1, b->shenfen, b->goal, c->position, 3, 0);
	xunzhao_list(& (a->play[b->goal].list) , -13 , 0 , &success); // 撕裂
	if(success)
	{
		struct cause_damage *p = xunzhao_mark_cause_damage(&a->play[b->goal].be, c->id, 2, 1000, &success);
		if(success)
			add_buff_xitong(a, "5型 易伤" , 15, 2, 6, 
			"struct skills", *c, "shenfen", b->goal, "storeymax", -1, "floati", 1, 0.1, 
			"storey", int((p->buff.storey + 4)/ 5), "mark", 2); // 向上取正 
	}
	
}
void enemyadd_2_6 (struct assemble *a , struct attribute *b ) { // 添加敌人2-6 
	strcpy (b->name , "天使分身 5型");
	b->id = -206 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "HAND SONIC VERSION.5");
	sk->hanshu = enemy_skills2_6_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills3_4_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 天使立场 减伤 
	if(!a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0]) // 不处于失效 
		c->reduce_damage *= 0.4; // 60%减伤 
	b->next->hanshu (a , b->next , c);
}
void enemy_skills3_4_attribute_huihe_23 (struct assemble *a , struct attribute_huihe *b) { // position = 100
	add_buff_xitong(a, "屏障" , 23, 2, 2, "buff", b->buff, "shenfen", b->buff.shenfen); 
	b->next->hanshu (a , b->next);
}
void enemy_skills3_4_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_4第1个技能 
	add_buff_xitong(a, "减伤-防御型" , 16, -1, 5,
	"struct skills", *c, "mark", 1, "floati0", 0.4, "shenfen", b->shenfen, "qingchu", 0); // 额外60%减伤 
	
	add_buff_xitong(a, "回合开始获得屏障" , 0, -1, 7,  
	"struct skills", *c, "position", 100, "zhengfu", 1, "shenfen", b->shenfen, "mark", 2,  
	"hanshu_buff", enemy_skills3_4_attribute_huihe_23, "assemble", "begin");
	
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2, 1, 1, b->shenfen, b->goal, c->position, 3, 0);
}
void enemy_skills3_4_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_4第2个技能  扭曲
	print_all("@s 清除自身所有负面效果\n" , b->name);
	clear_all_debuff ( a , b->shenfen , -1 ) ;
	add_buff_xitong(a, "扭曲99%减伤" , 16, 2, 4,
	"struct skills", *c, "mark", 2, "floati", 1, 0.01, "shenfen", b->shenfen); // 99%减伤 
	c->cd = 2;
}
void enemy_skills3_4_attribute_huihe_hp (struct assemble *a , struct attribute_huihe *b) { // position = 500
	unit_hpmax_percentage (a , b->buff.shenfen , (1 - a->play[ b->buff.shenfen ].hp) * 0.1);
	b->next->hanshu (a , b->next);
}
void enemy_skills3_4_4 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_4第4个技能  协助
	if(live_enemy_number(a) == 1) return;
	int min = 0;
	float min_hp = 1;
	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die && j != b->shenfen)
	{
		if(a->play[j].hp < min_hp) min_hp = a->play[j].hp, min = j;
	}
	add_buff_xitong(a, "回合开始回血" , 0, -1, 6,  
	"struct skills", *c, "position", 500, "zhengfu", 1, "shenfen", min,
	"hanshu_buff", enemy_skills3_4_attribute_huihe_hp, "assemble", "begin");
}
void enemy_skills3_4_5 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_4第5个技能  吸收
	if(c->inti[0]) return; // 处于技能期间 不能再出发技能 
	c->inti[0] = 1; // 处于技能期间 
	b->skills[0].inti[0] = 2; // 进入 天使立场 失效期间 
	if(!b->die)
	{
//		print_all("天使分身死亡，@s 使用技能: @s\n",b->name, c->skillsname);
		print_all("GUARD SKILL ABSORB\n"); 
		int success;
		struct cause_damage *p1 = xunzhao_mark_cause_damage(&b->be, b->skills[0].id, 1, 1000, &success);
		if(success) clear_cause_damage(p1); // 清除减伤 
		struct attribute_huihe *p2 = xunzhao_mark_attribute_huihe(&b->begin, b->skills[0].id, 2, 100, &success);
		if(success) clear_attribute_huihe(p2); // 清除回合开始获得屏障 
		
		add_buff_xitong(a, "天使的最终易伤" , 15, -1, 7, 
		"struct skills", *c, "shenfen", b->shenfen, "inti", 3, 1, 2, 0x37, //易伤 倍率 非流失伤害 
		"check", 0, "floati0", 0.1, "qingchu", 0, "storey", live_enemy_number(a) - 1); 
	}
	else print_all("天使死亡，@s 使用技能: @s\n",b->name, c->skillsname);
	for(int j = 1; j <= 5; j++) // 清除所有天使分身 
		while(a->play[j].id <= -203 && a->play[j].id >= -206 && !a->play[j].die)
		{
			add_cause_damage_max(a, tiqucanshu(a, j, 3), 1, 0, -1, j, -1, 4, 0); // 流失血上限 
		}
	c->inti[0] = 0;
}
void enemy_skills3_4_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 7000
	if( a->play[b->buff.shenfen].die && b->buff.inti[0])
	{
		b->buff.inti[0] = 0 ;
		for(int j = 1; j <= 5; j++) if(a->play[j].id == -304) // 寻找
		{
			a->play[j].skills[4].hanshu(a, &a->play[j], &a->play[j].skills[4]);
			break;
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemy_skills3_4_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 3_4 回合开始时召唤天使分身 position = 100
	int *i = a->play[ b->buff.shenfen ].skills[0].inti ;
	if(i[0] > 0) 
	{
		i[0]--; // 使天使立场失效持续时间减1 
		if(i[0] == 0) i[1] = 1;
	}
	else
	{
		if(live_enemy_number(a) != 5) // 仍有空位 
		{
			int shenfen;
			for ( int j = 1 ; j < 6 ; j ++ )  if (a->play[ j ].die)
			{
				print_all("GUARD SKILL HARMONICS\n"); 
				clear_attribute (&a->play[j]); // 清除使用过的链表 
				cope_attribute (&a->play[j], j); // 生成链表 
				switch(live_enemy_number(a) - 1) // 由于生成列表会使人数加 1，所以要减 1 
				{
					case 1: enemyadd_2_4 (a ,&a->play[j]); break; // 赋值 
					case 2: enemyadd_2_3 (a ,&a->play[j]); break; // 赋值 
					case 3: enemyadd_2_6 (a ,&a->play[j]); break; // 赋值 
					case 4: enemyadd_2_5 (a ,&a->play[j]); break; // 赋值 
				}
				print_all("@s: 在@d生成\n",a->play[j].name, j); 
				shenfen = j;
				break;
			}
			
			add_buff_xitong(a, "天使立场" , 16, -1, 6, 
			"buff", b->buff, "shenfen", shenfen, "check", 0, "qingchu", 0, 
			"hanshu_buff", enemy_skills3_4_be, "mark", 2);
			
			add_buff_xitong(a, "", 32, -1, 1, "shenfen", shenfen); // 免控 
			
			add_buff_xitong(a, "生命上限增加100%" , 13, -1, 5, 
			"buff", b->buff, "qingchu", 0, "check", 0, "floati0", float(1), "shenfen", shenfen);
			
			add_buff_xitong(a, "死亡检测" , 0, -1, 7, 
			"shenfen", shenfen, "position", 7000, "hanshu_buff", enemy_skills3_4_passive, 
			"buff", b->buff, "inti0", 1, "assemble", "be", "check", 0);
		}
		else
		{
			print_all ("@s进入额外回合\n",a->play[b->buff.shenfen].name);
			a->play[b->buff.shenfen].additional.hanshu (a , & (a->play[b->buff.shenfen].additional)); // 进入额外回合 
		}
	}
	b->next->hanshu (a , b->next);
}
void enemy_skills3_4_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 3_4的选择技能 position = 1000 
	int *i = a->play[ b->buff.shenfen ].skills[0].inti ;
	if(i[0]) a->play[ b->buff.shenfen ].choose = 3; // 控制时使用协助
	else if(i[1]) a->play[ b->buff.shenfen ].choose = 0, i[1] = 0;
	else if(!a->play[b->buff.shenfen].skills[1].cd) a->play[ b->buff.shenfen ].choose = 1; // 优先使用 扭曲
	else 
	{
		float min_hp = 1;
		for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die && j != b->buff.shenfen) 
			if(a->play[j].hp < min_hp) min_hp = a->play[j].hp;
		if(min_hp < 0.5) a->play[ b->buff.shenfen ].choose = 3; // 有人血量低于 50%
		else 
		{
			int success;
			xunzhao_list(&(a->play[0].list) , -14 , 0 , &success); // 凋亡 
			if(!success && !a->play[b->buff.shenfen].skills[2].cd) a->play[ b->buff.shenfen ].choose = 2;
			else a->play[ b->buff.shenfen ].choose = 0;
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemyadd_3_4_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 损伤爆发触发效果 position = 1800
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->baofa && (c->leixing == 3 || c->leixing == 4)) // 撕裂或凋亡爆发
	{
		int success = 0 ;
		add_buff_xitong(a, "天使的最终易伤" , 15, -1, 6, 
		"buff", b->buff, "shenfen", b->buff.shenfen, "inti", 3, 1, 2, 0x37, //易伤 倍率 非流失伤害 
		"check", 0, "floati0", 0.1, "qingchu", 0);
	}
}
void enemy_skills3_4_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示 
	if(a->play[i].id == -304)
	{
		int *i1 = a->play[ b->buff.laiyuan ].skills[0].inti;
		if(i1[0])  print_13(" 天使立场失效中: @d ", i1[0]);
	}
	b->next->hanshu (a , b->next , i);
}
void enemyadd_3_4 (struct assemble *a , struct attribute *b ) { // 添加敌人3-4 
	strcpy (b->name , "ANGEL"); // angel
	b->id = -304 ;
	b->type = 2 ; // boss 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 5 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills3_4_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "GUARD SKILL HAND SONIC"); //  GUARD防御型 SKILL 
	sk->hanshu = enemy_skills3_4_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->inti[0] = 0; // 天使立场失效持续时间 
	sk->inti[1] = 1; // 下次优先使用 技能0 
	
	
	add_buff_xitong(a, "损伤爆发检测" , 0, -1, 7, 
	"shenfen", 0, "struct skills", *sk, "position", 1800, "zhengfu", -1, 
	"hanshu_buff", enemyadd_3_4_bedamage, "check", 0, "assemble", "bedamage");
	
	add_buff_xitong(a, "HARMONICS" , 0, -1, 7,  //谐音
	"struct skills", *sk, "position", 100, "zhengfu", 1, "shenfen", b->shenfen, 
	"hanshu_buff", enemy_skills3_4_attribute_huihe, "check", 0, "assemble", "begin");
	
	add_buff_xitong(a, "天使立场" , 16, -1, 6, 
	"struct skills", *sk, "shenfen", b->shenfen, "check", 0, "qingchu", 0, 
	"hanshu_buff", enemy_skills3_4_be, "mark", 2); 
	
	add_buff_xitong(a, "", 32, -1, 1, "shenfen", b->shenfen); // 免控 
	
	add_buff_xitong(a, "生命上限增加100%" , 13, -1, 5, 
	"struct skills", *sk, "qingchu", 0, "check", 0, "floati0", float(1), "shenfen", b->shenfen);
	
	add_buff_xitong(a, "状态展示" , 0, -1, 5, 
	"struct skills", *sk, "position", 1000,
	"hanshu_buff", enemy_skills3_4_showenemy, "check", 0, "assemble", "showenemy");
	
	add_buff_xitong(a, "死亡检测" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 7000, "hanshu_buff", enemy_skills3_4_passive, 
	"struct skills", *sk, "inti0", 1, "assemble", "be", "check", 0);
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "DISTORITION");
	sk->hanshu = enemy_skills3_4_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = & ( b->skills[2]) ;
	strcpy (sk->skillsname , "HOWLING");// HOWLING
	sk->hanshu = enemy_skills2_4_2 ;
	enemy_skills_load_xitong(b, sk, 2); 
	
	sk = & ( b->skills[3]) ;
	strcpy (sk->skillsname , "ASSIST"); // 协助
	sk->hanshu = enemy_skills3_4_4 ;
	enemy_skills_load_xitong(b, sk, 3); 
	
	sk = & ( b->skills[4]) ;
	strcpy (sk->skillsname , "ABSORB");
	sk->hanshu = enemy_skills3_4_5 ;
	enemy_skills_load_xitong(b, sk, 4); 
	sk->inti[0] = 0; // 是否处于技能使用期间，防止多次出发 
}

void enemy_skills1_11_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_11第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	print_all("@s 所有正面效果被清除\n" , a->play[b->goal].name);
	clear_all_debuff ( a , b->goal , 1 ) ;
}
void enemyadd_1_11 (struct assemble *a , struct attribute *b ) { // 添加敌人1-11 
	strcpy (b->name , "执着清正面之人");
	b->id = -111 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "清除正面");
	sk->hanshu = enemy_skills1_11_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills1_12_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_12第1个技能 
	int goal = rand_tiqu_mubiao(a);
	if(!goal) return;
	print_all("@s 所有负面效果被清除\n" , a->play[goal].name);
	clear_all_debuff ( a , goal , -1 ) ;
}
void enemyadd_1_12 (struct assemble *a , struct attribute *b ) { // 添加敌人1-12 
	strcpy (b->name , "执着清负面之人");
	b->id = -112 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "清除负面");
	sk->hanshu = enemy_skills1_12_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills1_13_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_13第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0), 1, 1, b->shenfen, b->goal, c->position, 1, 0);
	int success;
	struct cause_damage *p = xunzhao_cause_damage(&b->be, c->id, 700, &success);
	if(success)
	{
		clear_cause_damage(p);
		add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 3, 1, 1, b->shenfen, b->goal, c->position, 1, 0);
	}
	else add_buff_xitong(a, "红绿灯屏障" , 23, 2, 2, "struct skills", *c, "shenfen", b->shenfen); 
}
void enemyadd_1_13 (struct assemble *a , struct attribute *b ) { // 添加敌人1-13 
	strcpy (b->name , "红绿灯");
	b->id = -113 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "红绿灯攻击"); // wiki没找到 名 
	sk->hanshu = enemy_skills1_13_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemyadd_1_14_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position 500
	if(!a->play[b->buff.laiyuan].die && a->play[b->buff.laiyuan].id == -114)
	{
		c->magnification_add += a->play[b->buff.laiyuan].value[b->buff.inti[0]] * 0.2; // 增加传令兵20%基础数值 
	}
	else b->buff.time = 1; // 来源不对时，清除该buff 
	b->next->hanshu (a , b->next , c); 
}
void enemyadd_1_14 (struct assemble *a , struct attribute *b ) { // 添加敌人1-14 
	strcpy (b->name , "传令兵");
	b->id = -114 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量 
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "无技能");
	sk->hanshu = playskills_NULL ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	for(int j = 1; j < 6; j++)
	{
		add_buff_xitong(a, "传令兵加攻" , 10, -1, 7, 
		"inti0", 0, "struct skills", *sk, "zhengfu", 1, "qingchu", 0, 
		"hanshu_buff", enemyadd_1_14_parametersum, "check", 0, "shenfen", j);
		
		add_buff_xitong(a, "传令兵加防" , 11, -1, 7, 
		"inti0", 1, "struct skills", *sk, "zhengfu", 1, "qingchu", 0, 
		"hanshu_buff", enemyadd_1_14_parametersum, "check", 0, "shenfen", j);
	}
}

void enemy_skills1_15_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_15第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	int success;
	struct bedamage_transfer b1;
	add_bedamage ( a , b->goal , &b1 , tiqucanshu(a, b->shenfen, 0) * 1.5 , 3 , 0 , 0); // 撕裂损伤 
	if(b1.baofa)
		add_buff_xitong(a, "杀手兔真伤dot" , 18, 3, 4, 
		"shenfen", b->goal,  "struct skills", *c, "storey", 4, "hanshu_buff", player_skills2_14_dot);
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0), 1, 1, b->shenfen, b->goal, c->position, 1, 0);
	xunzhao_list (& (a->play[ b->goal ].list) , -13 , 0 , &success); // 若处于撕裂爆发 
	if(success) add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 3, 1, 1, b->shenfen, b->goal, c->position, 3, 0); // 额外造成真伤 
}
void enemyadd_1_15 (struct assemble *a , struct attribute *b ) { // 添加敌人1-15 
	strcpy (b->name , "杀手兔");
	b->id = -115 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "杀手兔攻击");
	sk->hanshu = enemy_skills1_15_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills3_2_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_2第1个技能 
	for(int j = 1; j <= 5; j++) if(a->play[j].id == -303) // 寻找另一个
	{
		if(!a->play[j].die) // 另一个没死 
		{
			if(a->play[j].skills[0].inti[0] && a->play[j].hp < 0.3) 
			{
				add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 3) * 0.2 * (1 - a->play[b->shenfen].hp), 1, 0, -1, b->shenfen, -1, 4, 0); // 流失血上限
				unit_hpmax_percentage(a, j, 0.25);
			}
			else
			{
				b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
				if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
				add_buff_xitong(a, "易伤" , 15, 1, 3, // 易伤
				"struct skills", *c, "shenfen" ,b->goal , "floati0", 0.75);
			}
		}
		break;
	}
}
void enemy_skills3_2_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_2第2个技能 
	for(int j = 1; j <= 5; j++) if(a->play[j].id == -303) // 寻找另一个
	{
		if(!a->play[j].die) // 另一个没死 
		{
			if(a->play[j].skills[0].inti[0]) 
			{
				add_buff_xitong(a, "减伤", 16, 2, 4, 
				"struct skills", *c, "shenfen" ,b->shenfen , "floati0", 1 - a->play[b->shenfen].hp, "mark", c->position);
				return;
			}
		}
		break;
	}
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	float value = b->value[3] * 0.15 * a->play[b->shenfen].hp;
	add_cause_damage_max(a, value, 1, 0, -1, b->shenfen, -1, 4, 0); // 流失
	add_cause_damage_max(a, value, 1, 1, b->shenfen, b->goal, c->position, 2, 0);
}
void enemy_skills3_2_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_2第3个技能 	
	for(int j = 1; j <= 5; j++) if(a->play[j].id == -303) // 寻找另一个
	{
		if(!a->play[j].die) // 另一个没死 
		{
			add_buff_xitong(a, "减伤", 16, 2, 4, 
			"struct skills", *c, "shenfen" ,j , "floati0", 0.5, "mark", c->position);
			add_buff_xitong(a, "防御力提升", 11, 2, 4, 
			"struct skills", *c, "shenfen" ,j , "floati0", float(1), "mark", c->position);
		}
	}
	add_buff_xitong(a, "减伤", 16, 2, 4, 
	"struct skills", *c, "shenfen" ,b->shenfen , "floati0", 0.5, "mark", c->position);
	add_buff_xitong(a, "防御力提升", 11, 2, 4, 
	"struct skills", *c, "shenfen" ,b->shenfen , "floati0", float(1), "mark", c->position);
}
void enemy_skills3_2_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 3_2的选择技能 position = 1000 
	for(int j = 1; j <= 5; j++) if(a->play[j].id == -303) // 寻找另一个
	{
		if(!a->play[j].die) // 另一个没死 
		{
			if(a->play[j].skills[0].inti[0]) a->play[ b->buff.shenfen ].choose = rand() % 2;
			else a->play[ b->buff.shenfen ].choose = rand() % 3;
		}
		else a->play[ b->buff.shenfen ].choose = 1;
		break;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills3_2_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 6700 复活 
	if(a->play[b->buff.shenfen].die)
	{
		for(int j = 1; j <= 5; j++) if(a->play[j].id == b->buff.inti[0]) // 寻找另一个 
		{
			if(a->play[j].skills[0].inti[0] > 0 || a->play[j].die) // 另一个处于复活阶段  
			{
				add_cause_damage_max(a, tiqucanshu(a, j, 3), 1, 0, -1, j, -1, 4, 0); // 流失血上限 // 处死另一个 
				break; // 不执行复活 
			}
			a->play[b->buff.shenfen].hp = 0.6;
			a->play[b->buff.shenfen].die = 0;
			c->dead = 0;
			a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] = 3; // 复活倒计时 
			break;
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemy_skills3_2_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示 
	if(a->play[i].id == -302 || a->play[i].id == -303)
	{
		int *i1 = a->play[i].skills[0].inti;
		if(i1[0])  print_13(" 准备复活中: @d ", i1[0]);
	}
	b->next->hanshu (a , b->next , i);
}
void enemy_skills3_2_huihe_end (struct assemble *a , struct attribute_huihe *b) { // position = 4800 复活倒计时，到0时修改血量 
	if(!a->play[b->buff.shenfen].die)
	{
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti;
		if(i[0] > 0) // 处于倒计时期间 
		{
			i[0]--;
			if(i[0] == 0) // 进行复活 
			{
				
			}
		}
	}
	b->next->hanshu (a , b->next);
}
void enemyadd_3_2_be(struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 无敌  position = 1500
	if(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] > 0) // 处于复活期间 
	{
		for(int j = 1; j <= 5; j++) if(a->play[j].id == b->buff.inti[0]) // 寻找另一个
		{
			if(!a->play[j].die) // 另一个没死 
			{
				c->magnification = 0; // 无敌 
			}
			break;
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemyadd_3_2 (struct assemble *a , struct attribute *b ) { // 添加敌人3-4 
	strcpy (b->name , "接潮主教");
	b->id = -302 ;
	b->type = 2 ; // boss 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 3 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills3_4_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills3_2_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->inti[0] = 0; // 复活倒计时 
	
	add_buff_xitong(a, "要求同时死亡" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 6700, "hanshu_buff", enemy_skills3_2_passive, 
	"struct skills", *sk, "inti0", -303, "assemble", "be", "check", 0);
	
	add_buff_xitong(a, "状态展示" , 0, -1, 5, 
	"struct skills", *sk, "position", 1000,
	"hanshu_buff", enemy_skills3_2_showenemy, "check", 0, "assemble", "showenemy");
	
	add_buff_xitong(a, "复活期间无敌" , 16, -1, 6, 
	"struct skills", *sk, "position", 1500, "shenfen", b->shenfen, "inti0", -303,
	"hanshu_buff", enemyadd_3_2_be, "qingchu", 0);
	
	add_buff_xitong(a, "复活倒计时结算", 0, -1, 5,
	"struct skills", *sk, "hanshu_buff", enemy_skills3_2_huihe_end, "shenfen", b->shenfen, 
	"position", 4800, "assemble", "end");
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills3_2_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = & ( b->skills[2]) ;
	strcpy (sk->skillsname , "技能三");
	sk->hanshu = enemy_skills3_2_3 ;
	enemy_skills_load_xitong(b, sk, 2); 
}

void enemy_skills3_3_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_3第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "攻击力提升叠加", 10, -1, 4, 
	"struct skills", *c, "shenfen", b->shenfen, "floati0", 0.15, "storeymax", -1);
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0), 1, 1, b->shenfen, b->goal, c->position, 1, 0);
}
void enemy_skills3_3_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_3第2个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 3) * 0.2 * a->play[b->shenfen].hp, 1, 0, -1, b->shenfen, -1, 4, 0); // 流失血上限
	struct cause_damage_transfer e;
	if ( add_cause_damage (a , &e , tiqucanshu (a , b->shenfen , 0) * 3, 1, 1, b->shenfen, b->goal, c->position, 1, 0)) // 物理伤害
	{
		if(e.defense > 0) e.defense *= 0.3; // 无视防御 
		a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , &e);
	}
}
void enemy_skills3_3_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_3第3个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "dot", 18, 3, 4, 
	"struct skills", *c, "shenfen", b->goal, "floati0", float(0.5), "inti0", 1);
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0), 1, 1, b->shenfen, b->goal, c->position, 1, 0);
}
//void enemy_skills3_3_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 3_3的选择技能 position = 1000 
//	int *i = a->play[ b->buff.shenfen ].skills[0].inti ;
//	if(i[0] > 0) a->play[ b->buff.shenfen ].choose = -1; // 处于复活期间 不能选择技能 
//	else
//	{
//		a->play[ b->buff.shenfen ].choose = 0;
//	}
//	if(b->next != NULL) b->next->hanshu (a , b->next);
//}
void enemyadd_3_3 (struct assemble *a , struct attribute *b ) { // 添加敌人3-3 
	strcpy (b->name , "接潮篾死体");
	b->id = -303 ;
	b->type = 2 ; // boss 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 3 ; // 技能数量  
	
//	int success = 0 ; 
//	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
//	if ( success ) p0->hanshu = enemy_skills3_3_chooseskills ; // 添加选择技能函数 
//	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills3_3_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->inti[0] = 0; // 复活倒计时 
	
	add_buff_xitong(a, "要求同时死亡" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 6700, "hanshu_buff", enemy_skills3_2_passive, 
	"struct skills", *sk, "inti0", -302, "assemble", "be", "check", 0);
	
	add_buff_xitong(a, "状态展示" , 0, -1, 5, 
	"struct skills", *sk, "position", 1000,
	"hanshu_buff", enemy_skills3_2_showenemy, "check", 0, "assemble", "showenemy");
	
	add_buff_xitong(a, "复活期间无敌" , 16, -1, 6, 
	"struct skills", *sk, "position", 1500, "shenfen", b->shenfen, "inti0", -302,
	"hanshu_buff", enemyadd_3_2_be, "qingchu", 0);
	
	add_buff_xitong(a, "复活倒计时结算", 0, -1, 5,
	"struct skills", *sk, "hanshu_buff", enemy_skills3_2_huihe_end, "shenfen", b->shenfen, 
	"position", 4800, "assemble", "end");
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills3_3_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = & ( b->skills[2]) ;
	strcpy (sk->skillsname , "技能三");
	sk->hanshu = enemy_skills3_3_3 ;
	enemy_skills_load_xitong(b, sk, 2); 
}

void enemy_skills3_1_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_1第1个技能 
//	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
//	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "易伤" , 15, 2, 4, // 易伤
	"struct skills", *c, "shenfen" ,b->shenfen , "floati0", float(1), "mark", 1);
	add_buff_xitong(a, "增伤", 14, 3, 4, 
	"struct skills", *c, "shenfen", b->shenfen, "floati0", 0.5, "mark", 1);
	if(b->skills[0].inti[0] && (b->skills[0].inti[1] == a->huihe))
	{
		add_buff_xitong(a, "攻击力提升", 10, 3, 4, 
		"struct skills", *c, "shenfen", b->shenfen, "floati0", 0.5, "mark", 1);
	}
}
void enemy_skills3_1_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_1第2个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	if(b->skills[0].inti[0] && (b->skills[0].inti[1] == a->huihe))
	{
		print_all("@s 清除自身所有负面效果\n" , b->name);
		clear_all_debuff ( a , b->shenfen , -1 );
		add_buff_xitong(a, "减伤", 16, 1, 4, 
		"struct skills", *c, "shenfen" ,b->shenfen , "floati0", 0.75, "mark", 2);
		
		struct cause_damage_transfer e;
		if ( add_cause_damage (a , &e , tiqucanshu (a , b->shenfen , 0) * 2.5, 1, 1, b->shenfen, b->goal, c->position, 1, 0)) // 物理伤害
		{
			a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , &e);
			if(e.sum > 0) unit_hp_recover(a, b->shenfen, 0.25 * e.sum);
		}
	}
	else add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2.5, 1, 1, b->shenfen, b->goal, c->position, 1, 0);
}
void enemy_skills3_1_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_1第3个技能
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	if(b->skills[0].inti[0] && (b->skills[0].inti[1] == a->huihe))
	{
		print_all("@s 所有正面效果被清除\n" , a->play[b->goal].name);
		clear_all_debuff ( a , b->goal , 1 ) ;
		add_buff_xitong(a, "" , 11, 1, 4, // 
		"struct skills", *c, "shenfen" ,b->shenfen , "floati0", float(1), "mark", 3);
	}
	add_buff_xitong(a, "dot", 18, 3, 5, 
	"struct skills", *c, "shenfen", b->goal, "floati0", float(0.75), "inti0", 1, "mark", 3);
}
void enemy_skills3_1_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 限伤 position = 2500
	if ( c->type_damage == 1 || c->type_damage == 2 ) // 物法
	{
		float i = tiqucanshu ( a , b->buff.shenfen , 3) ;
		if ( c->sum > i * 0.15) 
		{
			c->sum = i * 0.15;
			a->play[b->buff.shenfen].skills[0].inti[0] = 1;
			a->play[b->buff.shenfen].skills[0].inti[1] = a->huihe;
//print_all("123\n");
//getch();
		}
		
	} 
	b->next->hanshu (a , b->next , c);
}
static int enemy_skills3_1_buff_time_settlement (struct assemble *a , struct buff *c){ // 
	if(a->play[c->shenfen].hp <= 0.5) c->storey -= 2;
	else c->storey--;
	if(c->storey < -5) c->storey = -5;
	return 0;
}
void enemy_skills3_1_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 3_1的选择技能 position = 1000 
	int *i = a->play[ b->buff.shenfen ].skills[0].inti ;
	if(a->play[ b->buff.shenfen ].choose == 0) a->play[ b->buff.shenfen ].choose = 1;
	else if(i[0] && i[1] == a->huihe) a->play[ b->buff.shenfen ].choose = rand() % 2;
	else a->play[ b->buff.shenfen ].choose = rand() % 3;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemyadd_3_1 (struct assemble *a , struct attribute *b ) { // 添加敌人3-1 
	strcpy (b->name , "保安");
	b->id = -301 ;
	b->type = 2 ; // boss 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 3 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills3_1_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills3_1_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->inti[0] = 0; // 表示限伤是否触发 
	sk->inti[1] = 1; // 表示限伤累计在哪回合 
	
	add_buff_xitong(a, "限伤" , 0, -1, 7, 
	"struct skills", *sk, "position", 2500, "zhengfu", 1, "shenfen", b->shenfen, 
	"hanshu_buff", enemy_skills3_1_be, "check", 0, "assemble", "be"); // 限伤
	
	add_buff_xitong(a, "加攻" , 10, -1, 7, 
	"struct skills", *sk, "floati0", 0.1, "qingchu", 0, "check", 0, "shenfen", b->shenfen, 
	"storey", 10, "hanshu_time", enemy_skills3_1_buff_time_settlement);
	
	add_buff_xitong(a, "加防" , 11, -1, 7, 
	"struct skills", *sk, "floati0", 0.1, "qingchu", 0, "check", 0, "shenfen", b->shenfen, 
	"storey", 10, "hanshu_time", enemy_skills3_1_buff_time_settlement);
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills3_1_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = & ( b->skills[2]) ;
	strcpy (sk->skillsname , "技能三");
	sk->hanshu = enemy_skills3_1_3 ;
	enemy_skills_load_xitong(b, sk, 2); 
}

void enemy_skills3_6_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_6第1个技能  
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * (1.5 + 0.1 * a->huihe), 1, 1, b->shenfen, b->goal, c->position, 2, 0);
}
void enemy_skills3_6_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_6第2个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "减攻" , 10, 1, 3, 
	"struct skills", *c, "floati0", -0.5, "shenfen", b->goal);
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2, 1, 1, b->shenfen, b->goal, c->position, 2, 0);
}
void enemy_skills3_6_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_6第3个技能
	add_buff_xitong(a, "" , 11, 2, 3, 
	"struct skills", *c, "floati0", float(2), "shenfen", b->shenfen);
	add_buff_xitong(a, "加攻" , 10, 2, 3, 
	"struct skills", *c, "floati0", 0.1 * a->huihe, "shenfen", b->shenfen);
}
void enemyadd_3_6_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 100
	add_buff_xitong(a, "环境减攻" , 10, -1, 5, 
	"buff", b->buff, "floati0", -0.05, "shenfen", 0, "storeymax", -1, "mark", 1);
	b->next->hanshu (a , b->next);
}
void enemyadd_3_6_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 3_2 攻击力增加 
	if (a->play[ b->buff.laiyuan ].hp <= 0.5) c->magnification_ride += 0.5; 
	b->next->hanshu (a , b->next , c); 
}
void enemyadd_3_6 (struct assemble *a , struct attribute *b ) { // 添加敌人3-6 
	strcpy (b->name , "寒灾");
	b->id = -306 ;
	b->type = 2 ; // boss 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 3 ; // 技能数量  
	
//	int success = 0 ; 
//	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
//	if ( success ) p0->hanshu = enemy_skills3_6_chooseskills ; // 添加选择技能函数 
//	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills3_6_1 ;
	enemy_skills_load_xitong(b, sk, 0);
	
	add_buff_xitong(a, "添加向玩家减功", 0, -1, 6,
	"struct skills", *sk, "shenfen", b->shenfen, "position", 100, "check", 0, 
	"assemble", "begin", "hanshu_buff", enemyadd_3_6_attribute_huihe);
	
	add_buff_xitong(a, "血量低于一半时攻击力提升" , 10, -1, 7, 
	"struct skills", *sk, "qingchu", 0, "zhengfu", 1, "check", 0, 
	"hanshu_buff", enemyadd_3_6_parametersum, "shenfen", b->shenfen, "mark", 1);
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills3_6_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = & ( b->skills[2]) ;
	strcpy (sk->skillsname , "技能三");
	sk->hanshu = enemy_skills3_6_3 ;
	enemy_skills_load_xitong(b, sk, 2); 
}

void enemy_skills2_7_1 (struct assemble *a , struct attribute *b , struct skills *c) { //
	add_buff_xitong(a, "", 11, -1, 5, 
	"struct skills", *c, "floati0", 0.15 * a->play[b->shenfen].hp, "shenfen", b->shenfen, 
	"qingchu", 0, "hanshu_success", add_buff_success_floati0_add);
	add_buff_xitong(a, "", 12, -1, 5, 
	"struct skills", *c, "floati0", 0.15 * a->play[b->shenfen].hp, "shenfen", b->shenfen, 
	"qingchu", 0, "hanshu_success", add_buff_success_floati0_add);
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 3) * 0.15 * a->play[b->shenfen].hp, 1, 0, -1, b->shenfen, -1, 4, 0); // 流失血上限
}
void enemy_skills2_7_2 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "加攻" , 10, 1, 3, 
	"struct skills", *c, "floati0", 1 - b->hp, "shenfen", b->shenfen);
	if(b->hp <= 0.5)
	{
		add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 5, 1, 1, b->shenfen, b->goal, c->position, 1, 0);
		unit_hp_recover(a, b->shenfen, b->value[3] * 0.25);
	}
	else add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2.5, 1, 1, b->shenfen, b->goal, c->position, 1, 0);
}
void enemy_skills2_7_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 2_4的选择技能 position = 1000 
	if(a->play[b->buff.shenfen].hp > 0.5) a->play[ b->buff.shenfen ].choose = rand() % 2;
	else a->play[ b->buff.shenfen ].choose = 1;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemyadd_2_7 (struct assemble *a , struct attribute *b ) { // 添加敌人2-7 
	strcpy (b->name , "红刀哥");
	b->id = -207 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 2 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills2_7_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills2_7_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills2_7_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
}

void enemy_skills2_8_1 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "", 11, -1, 5, 
	"struct skills", *c, "floati0", -0.15, "shenfen", b->shenfen, 
	"qingchu", 0, "storeymax", -1);
	add_buff_xitong(a, "", 12, -1, 5, 
	"struct skills", *c, "floati0", -0.15, "shenfen", b->shenfen, 
	"qingchu", 0, "storeymax", -1);
	add_buff_xitong(a, "", 3, 3, 3, "shenfen", b->goal, "laiyuan", b->shenfen, "storey", 5); // 添加寒冷
}
void enemy_skills2_8_2 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	int success = 0, storey = 0;
	struct control *p1 = xunzhao_control (& (a->play[b->goal].control) , -21 , 500 , &success); 
	if(success) storey = 10;
	else
	{
		struct parametersum *p2 = xunzhao_parametersum (&(a->play[b->goal].parametersum[0]), -20, 900, &success);
		if(success) storey = p2->buff.storey;
	}
	if(storey)
		add_buff_xitong(a, "" , 10, 1, 4, 
		"struct skills", *c, "floati0", 0.05, "shenfen", b->shenfen, "storey", storey);
	if(storey == 10)
	{
		add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 5, 1, 1, b->shenfen, b->goal, c->position, 1, 0);
		unit_hp_recover(a, b->shenfen, b->value[3] * 0.25);
	}
	else add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 2.5, 1, 1, b->shenfen, b->goal, c->position, 1, 0);
}
void enemy_skills2_8_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 2_4的选择技能 position = 1000 
	{
		int success = 0;
		struct control *p1 = xunzhao_control (& (a->play[0].control) , -21 , 500 , &success); 
		if(success) a->play[ b->buff.shenfen ].choose = 1;
		else a->play[ b->buff.shenfen ].choose = rand() % 2;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemyadd_2_8 (struct assemble *a , struct attribute *b ) { // 添加敌人2-7 
	strcpy (b->name , "冰刀哥");
	b->id = -208 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 2 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills2_8_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills2_8_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills2_8_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
}

void enemy_skills1_16_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_16第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	
	int success = 0, storey = 0;
	struct parametersum *p1 = xunzhao_parametersum (&(a->play[b->goal].parametersum[0]), -20, 900, &success);
	if(success && p1->buff.storey >= 5)
	{
		add_buff_xitong(a, "", 3, 3, 3, "shenfen", b->goal, "laiyuan", b->shenfen, "storey", 3); // 添加寒冷
	}
	else
	{
		add_buff_xitong(a, "", 3, 3, 3, "shenfen", b->goal, "laiyuan", b->shenfen, "storey", 1); // 添加寒冷
	}
	
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0), 1, 1, b->shenfen, b->goal, c->position, 1, 0);
	
}
void enemyadd_1_16 (struct assemble *a , struct attribute *b ) { // 添加敌人1-16 
	strcpy (b->name , "雪怪小队");
	b->id = -116 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "雪怪小队攻击");
	sk->hanshu = enemy_skills1_16_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills1_17_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 1_17第1个技能 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	
	add_buff_xitong(a, "", 3, 3, 3, "shenfen", b->goal, "laiyuan", b->shenfen, "storey", 1); // 添加寒冷
	
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0), 1, 1, b->shenfen, b->goal, c->position, 2, 0);
}
void enemyadd_1_17 (struct assemble *a , struct attribute *b ) { // 添加敌人1-17 
	strcpy (b->name , "雪怪术士");
	b->id = -117 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "雪怪术士攻击");
	sk->hanshu = enemy_skills1_17_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills1_18_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 7000
	{
		int sum = 1;
		for(int i = 2; i <= a->huihe - b->buff.inti[0]; i += i + 1) sum++;
		add_buff_xitong(a, "", 3, 3, 3, "shenfen", 0, "laiyuan", b->buff.shenfen, "storey", sum); // 添加寒冷
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemyadd_1_18 (struct assemble *a , struct attribute *b ) { // 添加敌人1-18 
	strcpy (b->name , "冰爆虫");
	b->id = -118 ;
	b->type = 0 ; // 普通敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "冰爆虫攻击");
	sk->hanshu = enemy_skills1_1_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	add_buff_xitong(a, "死亡时自爆" , 0, -1, 7, 
	"shenfen", b->shenfen, "position", 7000, "hanshu_buff", enemy_skills1_18_passive,  
	"struct skills", *sk, "inti0", a->huihe, "assemble", "be", "check", 0);
}

void enemy_skills2_9_1 (struct assemble *a , struct attribute *b , struct skills *c) { //
	c->cd = 2;
	int goal = enemy_hp_panding(a);
	print_all("@s 清除 @s 控制效果\n" , b->name, a->play[goal].name);
	clear_kongzhi_debuff ( a , goal) ;
	print_all ("@s进入额外回合\n",a->play[goal].name);	
	a->play[goal].additional.hanshu(a, &(a->play[goal].additional)); // 进入额外回合 
}
void enemy_skills2_9_2 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_bedamage ( a , b->goal , NULL , tiqucanshu(a, b->shenfen, 0) * 0.5 , 1 , 0 , 0); // 造成损伤 
	add_bedamage ( a , b->goal , NULL , tiqucanshu(a, b->shenfen, 0) * 0.5 , 3 , 0 , 0); // 造成损伤 
	add_buff_xitong(a, "" , 10, 1, 3, 
	"struct skills", *c, "floati0", -0.25, "shenfen", b->goal);
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 3, 1, 1, b->shenfen, b->goal, c->position, 1, 0);
}
void enemy_skills2_9_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 2_4的选择技能 position = 1000 
	if(!a->play[ b->buff.shenfen ].skills[0].cd && live_enemy_number(a) > 1) a->play[ b->buff.shenfen ].choose = 0;
	else a->play[ b->buff.shenfen ].choose = 1;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills2_9_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 减伤 
	if(live_enemy_number(a) > 1) c->reduce_damage *= 0.75; // 25%减伤 // 不处于失效 
	b->next->hanshu (a , b->next , c);
}
void enemy_skills2_9_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) {
	if(live_enemy_number(a) > 1) c->magnification_ride -= 0.5;
	if(b->next != NULL) b->next->hanshu (a , b->next , c); // 根据 inti[0]来根据将 float[0]加在哪个参数 
}
void enemyadd_2_9 (struct assemble *a , struct attribute *b ) { // 添加敌人2-7 
	strcpy (b->name , "布洛尼亚");
	b->id = -209 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 2 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills2_9_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills2_9_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	add_buff_xitong(a, "减伤" , 16, -1, 5, 
	"struct skills", *sk, "shenfen", b->shenfen, "check", 0, "qingchu", 0, 
	"hanshu_buff", enemy_skills2_9_be); 
	
	add_buff_xitong(a, "受到损伤减少" , 19, -1, 5, 
	"shenfen", b->shenfen, "struct skills", *sk, "qingchu", 0, "check", 0, 
	"hanshu_buff", enemy_skills2_9_bedamage); 
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills2_9_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
}

void enemy_skills2_10_1 (struct assemble *a , struct attribute *b , struct skills *c) { //
	int sum = 0;
	print_all("所有敌人的负面效果被清除\n");
	for(int i = 1; i < 6; i++) sum += clear_all_debuff ( a , i , -1 ) ;
	if(sum)
		for(int i = 1; i < 6; i++) unit_hpmax_percentage(a, i, 0.01 * sum);
}
void enemy_skills2_10_2 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	print_all("@s 所有正面效果被清除\n" , a->play[b->goal].name);
	int sum = clear_all_debuff ( a , b->goal , 1 );
	if(sum)
		add_cause_damage_max(a, tiqucanshu(a, b->goal, 3) * 0.01 * sum, 1, 1, b->shenfen, b->goal, c->position, 3, 0);
}
void enemyadd_2_10 (struct assemble *a , struct attribute *b ) { // 添加敌人2-7 
	strcpy (b->name , "执着清buff之人");
	b->id = -210 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 2 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills2_10_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills2_10_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
}

void enemy_skills2_11_1 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_bedamage ( a , b->goal , NULL , 1000 , bedamage_cd(a, b->goal, NULL, NULL) , 0 , 0); // 造成损伤 
}
void enemyadd_2_11 (struct assemble *a , struct attribute *b ) { // 添加敌人2-7 
	strcpy (b->name , "女巫");
	b->id = -211 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "仍药水");
	sk->hanshu = enemy_skills2_11_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	
	add_buff_xitong(a, "" , 19, -1, 5, 
	"shenfen", b->shenfen, "struct skills", *sk, "qingchu", 0, "check", 0, 
	"floati0", -0.75); 
}

void enemy_skills2_12_1 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	float value = c->floati[0];
	c->floati[0] = 0;
	add_buff_xitong(a, "洛神的受治疗提升" , 21, 3, 5, 
	"struct skills", *c, "storeymax", 10, "floati0", 0.05, "mark", b->shenfen, "shenfen", b->shenfen);
	if(value) unit_hp_recover (a , b->shenfen , value * 0.25); // 恢复血量 
	add_cause_damage_max(a,  tiqucanshu(a, b->shenfen, 0) + value, 1, 1, b->shenfen, b->goal, c->position, 2, 0);
}
void enemy_skills2_12_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 减伤 
	c->reduce_damage *= 1 - (1 - a->play[b->buff.shenfen].hp) * 0.75; // 减伤
	b->next->hanshu (a , b->next , c);
}
void enemy_skills2_12_treatbe (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 损失血量后回血 position = 900
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if(!dead_jiance ( a , b->buff.laiyuan ) && a->play[b->buff.laiyuan].id == -212)
	{
		if ( !dead_jiance ( a , b->buff.shenfen ) && c->type_direct_damage) 
		{
			float value = tiqucanshu(a, b->buff.laiyuan, 3) * (1 - a->play[b->buff.shenfen].hp) * 0.25;
			a->play[b->buff.laiyuan].skills[0].floati[0] += value;
			add_cause_damage_max(a, value, 1, 0, -1, b->buff.laiyuan, -1, 4, 0); // 流失血上限
			add_buff_xitong(a, "洛神的受治疗提升" , 21, 3, 5, 
			"buff", b->buff, "storeymax", 10, "floati0", 0.05, "mark", b->buff.laiyuan, "shenfen", b->buff.shenfen);
			unit_hp_recover (a , b->buff.shenfen , value); // 恢复血量 
		}
	}
	else b->buff.time = 1;
}
void enemy_skills2_12_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff   i 为敌人进入的位置 
	if(!dead_jiance ( a , b->buff.laiyuan ) && a->play[b->buff.laiyuan].id == -212)
	{
		add_buff_xitong(a, "洛神的受伤后回血" , 0, -1, 8,  
		"buff", b->buff, "position", 900, "zhengfu", 1, "shenfen", i, "mark", b->buff.shenfen, 
		"hanshu_buff", enemy_skills2_12_treatbe, "check", 0, "assemble", "be"); 
	}
	else b->buff.time;
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}
void enemyadd_2_12 (struct assemble *a , struct attribute *b ) { // 添加敌人
	strcpy (b->name , "洛神");
	b->id = -212 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills2_12_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->floati[0] = 0; // 累计治疗量 
	
	add_buff_xitong(a, "减伤" , 16, -1, 5, 
	"struct skills", *sk, "shenfen", b->shenfen, "check", 0, "qingchu", 0, 
	"hanshu_buff", enemy_skills2_12_be); 
	
	for(int j = 1; j < 6; j++) if(j != b->shenfen)
		add_buff_xitong(a, "洛神的受伤后回血" , 0, -1, 8,  
		"struct skills", *sk, "position", 900, "zhengfu", 1, "shenfen", j, "mark", b->shenfen, 
		"hanshu_buff", enemy_skills2_12_treatbe, "check", 0, "assemble", "be"); 
	
	add_buff_xitong(a, "洛神的初始添加Buff" , 0, -1, 4, 
	"struct skills", *sk, "hanshu_buff", enemy_skills2_12_beginbeaddbuff, "check", 0, "assemble", "assemble_beginbeaddbuff");
}

void enemy_skills2_13_1 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_cause_damage_max(a,  tiqucanshu(a, b->shenfen, 3) * 0.05, 1, 1, b->shenfen, b->goal, c->position, 2, 0);
}
void enemyadd_2_13 (struct assemble *a , struct attribute *b ) { // 添加敌人
	strcpy (b->name , "武装驮兽");
	b->id = -213 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 1 ; // 技能数量  
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills2_13_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
}

void enemy_skills3_7_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 7000
	if(a->play[b->buff.shenfen].die && b->buff.inti[0])
	{
		b->buff.inti[0] = 0 ;
		for(int j = 1; j <= 5; j++) if(a->play[j].id == -307) // 寻找
		{
			a->play[j].skills[0].inti[3]++; // 减少紫箭倍率
			if(a->play[b->buff.shenfen].type == 1 && a->play[j].skills[0].inti[1] > 0)
			{
				a->play[j].skills[0].inti[1]--; // 减少迷彩回合 
			}
			break;
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
static bool enemy_skills3_7_create_enemy(struct assemble *a, int id, struct skills c){
//	本来应该先sk再id,结果一边看tolove一边敲导致下面赋值把长度赋值在外面图方便直接把定义顺序改变 
//print_all("@d  123123\n", id);
	for(int j = 1; j < 6 ; j++) if(a->play[j].die)
	{
		clear_attribute (&a->play[j]); // 清除使用过的链表 
		cope_attribute (&a->play[j], j); // 生成链表 
		create_enemy(id, a, j);
		print_all("@s: 在@d生成\n",a->play[j].name, j); 
		
		add_buff_xitong(a, "死亡检测" , 0, -1, 7, 
		"shenfen", j, "position", 7000, "hanshu_buff", enemy_skills3_7_passive, 
		"struct skills", c, "inti0", 1, "assemble", "be", "check", 0);
		break;
	}
	else if(j == 5) return 1;
	return 0;
}
static void enemy_skills3_7_summmon(struct assemble *a , struct attribute *b, int succse){
	int pool_1[50] = {0}, pool_2[50] = {0}, max_1 = 0, max_2 = 0;
	int pool_chance_1[50] = {0}, pool_chance_2[50] = {0};
	for(int i = 1; i <= 9 ; i++) pool_add(pool_1, pool_chance_1, &max_1, -100 - i, 100);
	for(int i = 11; i <= 15 ; i++) pool_add(pool_1, pool_chance_1, &max_1, -100 - i, 100);
	for(int i = 7; i <= 13 ; i++) pool_add(pool_2, pool_chance_2, &max_2, -200 - i, 100);
//for(int j = 0; j < 3 ; j++) print_all("123  @d\n",pool_1[pool_probability(pool_chance_1, max_1)]);
//print_all("123\n");
//getch();
	if(succse) // 技能召唤 
	{
		if(live_enemy_number(a) > 3) enemy_skills3_7_create_enemy(a, pool_2[pool_probability(pool_chance_2, max_2)], b->skills[0]);
		else 
		{
			for(int j = 0; j < 3 ; j++) 
				if(enemy_skills3_7_create_enemy(a, pool_1[pool_probability(pool_chance_1, max_1)], b->skills[0])) break;
		}
	}
	else // 回合开始召唤 
	{
		int sum = b->skills[0].inti[0] / 3;
		b->skills[0].inti[0] -= sum;
		while(sum > 0)
		{
			if(5 - live_enemy_number(a) < sum)
			{
				if(enemy_skills3_7_create_enemy(a, pool_2[pool_probability(pool_chance_2, max_2)], b->skills[0])) break;
				sum -= 3;
			}
			else
			{
				if(enemy_skills3_7_create_enemy(a, pool_1[pool_probability(pool_chance_1, max_1)], b->skills[0])) break;
				sum--;
			}
		}
		b->skills[0].inti[0] += sum;
	}
}
void enemy_skills3_7_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_7第1个技能  紫箭 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	int beilv = 10 - c->inti[3];
	c->inti[3] = 0;
	c->inti[1] -= 4; 
	if(beilv > 0) add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * beilv, 1, 1, b->shenfen, b->goal, c->position, 2, 0);
}
void enemy_skills3_7_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_7第2个技能 召唤敌人 
	enemy_skills3_7_summmon(a, b, 1);
}
void enemy_skills3_7_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_7第3个技能 普通攻击 
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_cause_damage_max(a, tiqucanshu(a, b->shenfen, 0) * 3, 1, 1, b->shenfen, b->goal, c->position, 2, 0);
	b->skills[0].inti[1]++;
}
void enemy_skills3_7_4 (struct assemble *a , struct attribute *b , struct skills *c) { // 3_4第4个技能 击杀一只小怪 
	for(int j = 1; j < 6 ; j++) if(!a->play[j].die)
	{
		if(a->play[j].type == 0)
		{
			add_cause_damage_max(a, tiqucanshu(a, j, 3), 1, 0, -1, j, -1, 4, 0); // 流失血上限 
			b->skills[0].inti[1] += 3;
			break;
		}
	}
}
void enemy_skills3_7_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 3_7 position = 100
	{
		int *i = a->play[ b->buff.shenfen ].skills[0].inti ;
		if(i[2] > 0) i[2]--;
		i[0] += 2;
		if(i[0] > 0 && live_enemy_number(a) != 5) enemy_skills3_7_summmon(a, &a->play[b->buff.shenfen], 0);// 召唤敌人 
	}
	b->next->hanshu (a , b->next);
}
void enemy_skills3_7_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 减伤 
	if(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[2] > 0 && live_enemy_number(a) != 1) // 不处于失效 
		c->reduce_damage *= 0.6; // 减伤 
	b->next->hanshu (a , b->next , c);
}
void enemy_skills3_7_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示 
	if(a->play[i].id == -307)
	{
		int *i1 = a->play[ b->buff.laiyuan ].skills[0].inti;
		if(live_enemy_number(a) == 1) print_all(" 迷彩失效中");
		print_13(" 能量: @d  敌人点数: @d  迷彩回合数: @d ", i1[1], i1[0], i1[2]);
	}
	b->next->hanshu (a , b->next , i);
}
void enemy_skills3_7_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 3_7的选择技能 position = 1000 
	{
		int *i = a->play[ b->buff.shenfen ].skills[0].inti ;
		if(i[1] >= 4) a->play[ b->buff.shenfen ].choose = 0;
		else if(i[0] >= 10 && live_enemy_number(a) == 5 ) 
		{
			for (int j = 1; j < 6; j ++) 
				if(a->play[j].type == 0)
				{
					a->play[ b->buff.shenfen ].choose = 3;
					break;
				}
				else if(j == 5) a->play[ b->buff.shenfen ].choose = 2;
		}
		else if(live_enemy_number(a) != 5) a->play[ b->buff.shenfen ].choose = 1 + rand() % 3;
		else a->play[ b->buff.shenfen ].choose = 2;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills3_7_choose (struct assemble *a , struct attribute_huihe *b) { // 迷彩
//	if(b->next != NULL)  
	b->next->hanshu (a , b->next);
	if(b == NULL) return;
	if(!dead_jiance(a, b->buff.laiyuan) && a->play[b->buff.laiyuan].id == b->buff.id)
		if(a->play[ b->buff.shenfen ].goal == b->buff.laiyuan && live_enemy_number(a) != 1 && a->play[b->buff.laiyuan].skills[0].inti[0] > 0)
		{
			int sum = 0 , i[5]; // sum统计人头 i[]存储存活的位置 
		    for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1 && j != b->buff.laiyuan) i[ sum ] = j , sum ++;
		    a->play[ b->buff.shenfen ].goal = i[ rand () % sum ];
		    print_all("不能选择处于迷彩的敌方单位\n");
		}
}
void enemyadd_3_7 (struct assemble *a , struct attribute *b ) { // 添加敌人3-7 
	strcpy (b->name , "浮士德");
	b->id = -307 ;
	b->type = 2 ; // boss 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 4 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills3_7_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills3_7_1 ;
	enemy_skills_load_xitong(b, sk, 0);
	sk->inti[0] = 8; // 召唤敌人的点数 
	sk->inti[1] = 0; // 能量 
	sk->inti[2] = 15; // 迷彩 
	sk->inti[3] = 0; // 下次紫箭减少倍率次数 
	
	add_buff_xitong(a, "不能选择处于迷彩的敌人" , 0, -1, 5, 
	"struct skills", *sk, "position", 100, "hanshu_buff", enemy_skills3_7_choose, "check", 0, "assemble", "choosegoal"); // position 先随便填个100吧 
	
	add_buff_xitong(a, "回合开始召唤敌人" , 0, -1, 7, 
	"struct skills", *sk, "position", 100, "zhengfu", 1, "shenfen", b->shenfen, 
	"hanshu_buff", enemy_skills3_7_attribute_huihe, "check", 0, "assemble", "begin");
	
	add_buff_xitong(a, "", 32, -1, 1, "shenfen", b->shenfen); // 免控 
	
	add_buff_xitong(a, "状态展示" , 0, -1, 5, 
	"struct skills", *sk, "position", 1000,
	"hanshu_buff", enemy_skills3_7_showenemy, "check", 0, "assemble", "showenemy");
	
	add_buff_xitong(a, "迷彩期间减伤" , 16, -1, 5, 
	"struct skills", *sk, "shenfen", b->shenfen, "check", 0, "qingchu", 0, 
	"hanshu_buff", enemy_skills3_7_be); 
	
	for (int j = 1; j < 6; j ++) if(j != b->shenfen)
		add_buff_xitong(a, "死亡检测" , 0, -1, 7, 
		"shenfen", j, "position", 7000, "hanshu_buff", enemy_skills3_7_passive, 
		"struct skills", *sk, "inti0", 1, "assemble", "be", "check", 0);
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills3_7_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = & ( b->skills[2]) ;
	strcpy (sk->skillsname , "技能三");
	sk->hanshu = enemy_skills3_7_3 ;
	enemy_skills_load_xitong(b, sk, 2); 
	
	sk = & ( b->skills[3]) ;
	strcpy (sk->skillsname , "技能四");
	sk->hanshu = enemy_skills3_7_4 ;
	enemy_skills_load_xitong(b, sk, 3); 
}

static void enemy_skills2_14_causebedamage (struct assemble *a , struct attribute *b, float value, int goal) { // 造成损伤 简化代码  
	struct bedamage_transfer b1;
	add_bedamage ( a , goal , &b1 , value , 2 , 0 , 0); // 造成损伤 
	if ( b1.yichu > 0 )
	{
		add_cause_damage_max(a, b1.yichu, 1, 0, b->shenfen, goal, 0, 2, 0);
	}
}
void enemy_skills2_14_1 (struct assemble *a , struct attribute *b , struct skills *c) { //
	if(b->skills[0].inti[0] < 5) b->skills[0].inti[0]++; // 增加能量 
	struct cause_damage_transfer e;
	int success;
	struct list *p1 = xunzhao_list(& (a->play[b->goal].list) , -12 , 0 , &success);
	if(success) if(b->skills[0].inti[0] < 5) b->skills[0].inti[0]++; // 增加能量 
	if(add_cause_damage (a , &e , 2 * tiqucanshu(a, b->shenfen, 0) , 1 , 1 , b->shenfen , b->goal , c->position , 2 , 0))
	{
		a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
	}
	if(success)
	{
		enemy_skills2_14_causebedamage(a, b, e.sum, b->goal);
		unit_hp_recover(a, b->shenfen, c->inti[0] * 0.2 * tiqucanshu(a, b->shenfen, 0)); // 恢复能量攻击力血量 
	}
}
void enemy_skills2_14_2_dot (struct assemble *a , struct attribute_huihe *b) {  // dot 
	enemy_skills2_14_causebedamage(a, &(a->play[b->buff.laiyuan]), 100 * b->buff.inti[0], b->buff.shenfen);
	b->buff.inti[0]++;
	{
		int success;
		xunzhao_list(& (a->play[b->buff.shenfen].list) , -12 , 0 , &success);
		if(success) b->buff.time = 1;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills2_14_2 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	if(b->skills[0].inti[0] < 5) b->skills[0].inti[0]++; // 增加能量 
	add_buff_xitong(a, "恭子的灼燃损伤dot", 18, -1, 5, 
	"struct skills", *c, "shenfen", b->goal, "position", 400, "inti0", 1, 
	"hanshu_buff", enemy_skills2_14_2_dot);
}
void enemy_skills2_14_3 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->bedamage_parametersum[2] = 0;
	if(b->skills[0].inti[0] < 5) b->skills[0].inti[0]++; // 增加能量 
	b->skills[0].floati[0] = 1000;
	c->cd = 3;
}
void enemy_skills2_14_4 (struct assemble *a , struct attribute *b , struct skills *c) { //
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	enemy_skills2_14_causebedamage(a, b, (2 + 0.2 * b->skills[0].inti[0]) * tiqucanshu(a, b->shenfen, 0), b->goal);
	int success;
	struct list *p1 = xunzhao_list(& (a->play[b->goal].list) , -12 , 0 , &success);
	if(success)
	{
		clear_list(p1); // 清除冷却 
		add_buff_xitong(a, "受到灼燃损伤增加" , 19, 3, 7, 
		"shenfen", b->shenfen, "struct skills", *c, "floati0", 0.2 * b->skills[0].inti[0], "shenfen", b->goal,  
		"qingchu", 0, "inti1", 0x01 << 2, "hanshu_success", add_buff_success_copy_floati0); // 重复施加取最大值 
		if(b->skills[0].inti[0] >= 5)
		{
			b->skills[0].inti[0] = 0;
			print_all ("@s进入额外回合\n",a->play[b->shenfen].name);	
			b->additional.hanshu(a, &(a->play[b->shenfen].additional)); // 进入额外回合 
		}
		else b->skills[0].inti[0] = 0;
	}
}
void enemy_skills2_14_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 2_4的选择技能 position = 1000 
//	if(!a->play[ b->buff.shenfen ].skills[0].cd && live_enemy_number(a) > 1) a->play[ b->buff.shenfen ].choose = 0;
//	else a->play[ b->buff.shenfen ].choose = 1;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void enemy_skills2_14_because (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 减伤 
	if(live_enemy_number(a) > 1) c->reduce_damage *= 0.75; // 25%减伤 // 不处于失效 
	b->next->hanshu (a , b->next , c);
}
void enemy_skills2_14_bedamage_hudun (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // position = 1500
	if(c->leixing == 2 && c->sum > 0)
	{
		float *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati;
		if(i[0] > 0)
		{
			if(c->sum >= i[0]) c->sum -= i[0], i[0] = 0;
			else i[0] -= c->sum, c->sum = 0;
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void enemy_skills2_14_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 2700 物法转损伤 
	if (( c->type_damage == 1 || c->type_damage == 2 ) && c->sum > 0) // 物法直伤 
	{
		float p;
		if(c->type_damage == 1) p = 0.4;
		else p = 0.6;
		if(a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati[0] > 0) p += 0.2;
		float value = c->sum * p;
		c->sum *= 1 - p; 
		add_bedamage (a, b->buff.shenfen, NULL, value, 2, 0, 0); 
	}
	b->next->hanshu (a , b->next , c);
}
void enemy_skills2_14_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { //攻击力增加 
	c->magnification_ride += 0.1 * a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0];
	b->next->hanshu (a , b->next , c); 
}
void enemy_skills2_14_add_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 增伤
	c->add_damage += 0.1 * a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0];
	b->next->hanshu (a , b->next , c);
}
void enemy_skills2_14_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // 有护盾免控 position = 1000
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati[0] > 0 && beaddbuff_kongzhi_success ( c ) ) c->success = 0 ; 
	if ( b->next != NULL ) b->next->hanshu (a , b->next , c);
}
void enemy_skills2_14_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示 
	if(a->play[i].id == -214)
	{
		print_13(" 能量: @d  灼燃损伤护盾: @f ", 
			a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0], a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].floati[0]);
	}
	b->next->hanshu (a , b->next , i);
}
void enemyadd_2_14 (struct assemble *a , struct attribute *b ) { // 添加敌人2-7 
	strcpy (b->name , "魔法少女恭子");
	b->id = -214 ;
	b->type = 1 ; // 精英敌人 
	enemy_numerical_load ( b->id , b->value ); // 初始数值四维载入 
	b->skillsmax = 4 ; // 技能数量  
	
	int success = 0 ; 
	struct attribute_huihe * p0 = xunzhao_attribute_huihe ( & ( b->chooseskills ) , -1 , 1000 , & success ) ;
	if ( success ) p0->hanshu = enemy_skills2_14_chooseskills ; // 添加选择技能函数 
	else cuowu(10009);
	
	struct skills *sk = & ( b->skills[0]) ;
	strcpy (sk->skillsname , "技能一");
	sk->hanshu = enemy_skills2_14_1 ;
	enemy_skills_load_xitong(b, sk, 0); 
	sk->floati[0] = 1000; // 灼燃护盾 
	sk->inti[0] = 0; // 能量
	
	add_buff_xitong(a, "有护盾时拥有减伤" , 16, -1, 5, 
	"struct skills", *sk, "qingchu", 0, "check", 0, "shenfen", b->shenfen, 
	"hanshu_buff", enemy_skills2_14_because);
	
	add_buff_xitong(a, "根据能量攻击力提升" , 10, -1, 6, 
	"struct skills", *sk, "qingchu", 0, "zhengfu", 1, "check", 0, "shenfen", b->shenfen, 
	"hanshu_buff", enemy_skills2_14_parametersum);
	
	add_buff_xitong(a, "根据能量增伤" , 14, -1, 5, 
	"struct skills", *sk, "qingchu", 0, "check", 0, "shenfen", b->shenfen, 
	"hanshu_buff", enemy_skills2_14_add_damage);
	
	add_buff_xitong(a, "受到灼燃损伤最终减少" , 19, -1, 7, 
	"shenfen", b->shenfen, "struct skills", *sk, "qingchu", 0, "check", 0, "position", 900, 
	"inti", 2, 3, 0x01 << 2, "floati0", 0.1); 
	
	add_buff_xitong(a, "受到损伤减少" , 19, -1, 5, 
	"shenfen", b->shenfen, "struct skills", *sk, "qingchu", 0, "floati0", -0.5, "check", 0); 
	
	add_buff_xitong(a, "灼燃损伤护盾" , 0, -1, 7, 
	"shenfen", b->shenfen, "struct skills", *sk, "qingchu", 0, "floati0", -0.5, "position", 1500, 
	"hanshu_buff", enemy_skills2_14_bedamage_hudun, "assemble", "bedamage"); 
	
	add_buff_xitong(a, "受到的物法转灼燃损伤" , 0, -1, 7, 
	"struct skills", *sk, "zhengfu", 1, "position", 2700, "hanshu_buff", enemy_skills2_14_be, 
	"check", 0, "assemble", "be", "shenfen", b->shenfen);
	
	add_buff_xitong(a, "状态展示" , 0, -1, 5, 
	"struct skills", *sk, "position", 1000,
	"hanshu_buff", enemy_skills2_14_showenemy, "check", 0, "assemble", "showenemy");
	
	add_buff_xitong(a, "有护盾时免疫控制" , 0, -1, 7, 
	"struct skills", *sk, "zhengfu", 1, "check", 0, "position", 1000, "shenfen", b->shenfen, 
	"hanshu_buff", enemy_skills2_14_beaddbuff, "assemble", "beaddbuff");
	
	sk = & ( b->skills[1]) ;
	strcpy (sk->skillsname , "技能二");
	sk->hanshu = enemy_skills2_14_2 ;
	enemy_skills_load_xitong(b, sk, 1); 
	
	sk = & ( b->skills[2]) ;
	strcpy (sk->skillsname , "技能三");
	sk->hanshu = enemy_skills2_14_3 ;
	enemy_skills_load_xitong(b, sk, 2); 
	
	sk = & ( b->skills[3]) ;
	strcpy (sk->skillsname , "技能四");
	sk->hanshu = enemy_skills2_14_4 ;
	enemy_skills_load_xitong(b, sk, 3); 
}












void enemy_description(int id, int i){ // 敌人描述，可简单或详细描述，详细描述需要重新打印界面 
	if(i) big_broder(); // 有清屏 
	
	print_all("还没写好哦\n");
	if(i)wait_to_touch(); 
}

void create_enemy(int id, struct assemble *p, int j){ // 和技能一样上面的都可以用静态修饰了 
	switch (id) 
	{
		case -101: enemyadd_1_1 ( p , &p->play[j]); break;
		case -102: enemyadd_1_2 ( p , &p->play[j]); break;
		case -103: enemyadd_1_3 ( p , &p->play[j]); break;
		case -104: enemyadd_1_4 ( p , &p->play[j]); break;
		case -105: enemyadd_1_5 ( p , &p->play[j]); break;
		case -106: enemyadd_1_6 ( p , &p->play[j]); break;
		case -107: enemyadd_1_7 ( p , &p->play[j]); break;
		case -108: enemyadd_1_8 ( p , &p->play[j]); break;
		case -109: enemyadd_1_9 ( p , &p->play[j]); break;
		case -110: enemyadd_1_10 ( p , &p->play[j]); break;
		case -111: enemyadd_1_11 ( p , &p->play[j]); break;
		case -112: enemyadd_1_12 ( p , &p->play[j]); break;
		case -113: enemyadd_1_13 ( p , &p->play[j]); break;
		case -114: enemyadd_1_14 ( p , &p->play[j]); break;
		case -115: enemyadd_1_15 ( p , &p->play[j]); break;
		case -116: enemyadd_1_16 ( p , &p->play[j]); break;
		case -117: enemyadd_1_17 ( p , &p->play[j]); break;
		case -118: enemyadd_1_18 ( p , &p->play[j]); break;
//		case -119: enemyadd_1_19 ( p , &p->play[j]); break;
		
		case -201: enemyadd_2_1 ( p , &p->play[j]); break;
		case -202: enemyadd_2_2 ( p , &p->play[j]); break;
		case -203: enemyadd_2_3 ( p , &p->play[j]); break;
		case -204: enemyadd_2_4 ( p , &p->play[j]); break;
		case -205: enemyadd_2_5 ( p , &p->play[j]); break;
		case -206: enemyadd_2_6 ( p , &p->play[j]); break;
		case -207: enemyadd_2_7 ( p , &p->play[j]); break;
		case -208: enemyadd_2_8 ( p , &p->play[j]); break;
		case -209: enemyadd_2_9 ( p , &p->play[j]); break;
		case -210: enemyadd_2_10 ( p , &p->play[j]); break;
		case -211: enemyadd_2_11 ( p , &p->play[j]); break;
		case -212: enemyadd_2_12 ( p , &p->play[j]); break;
		case -213: enemyadd_2_13 ( p , &p->play[j]); break;
		case -214: enemyadd_2_14 ( p , &p->play[j]); break;
//		case -215: enemyadd_2_15 ( p , &p->play[j]); break;
//		case -216: enemyadd_2_16 ( p , &p->play[j]); break;
//		case -217: enemyadd_2_17 ( p , &p->play[j]); break;
//		case -218: enemyadd_2_18 ( p , &p->play[j]); break;
//		case -219: enemyadd_2_19 ( p , &p->play[j]); break;
		
		case -301: enemyadd_3_1 ( p , &p->play[j]); break;
		case -302: enemyadd_3_2 ( p , &p->play[j]); break;
		case -303: enemyadd_3_3 ( p , &p->play[j]); break;
		case -304: enemyadd_3_4 ( p , &p->play[j]); break;
		case -305: enemyadd_3_5 ( p , &p->play[j]); break;
		case -306: enemyadd_3_6 ( p , &p->play[j]); break;
		case -307: enemyadd_3_7 ( p , &p->play[j]); break;
	}
}

/*
	char skillsname[ 30 ]; //技能名字
	void  (* hanshu) (struct assemble *a , struct attribute *b , struct skills *c); // 技能函数 （参数为 总 和 单位属性） 
	int cd; // 技能cd 
	int id; 
	int position; // 该技能在第几个 
	int inti[ 10 ]; 
	float floati[ 10 ]; 
	int (* intp)[ 10 ]; 
	float (* floatp)[ 10 ]; 
	
struct attribute { // play 的 单位属性 
	float hp;         //当前血量百分比，为 0到 1   系统赋值  
	char name[ 20 ]; //名字  
	int die;          //死亡判定，为1时表示死了    系统赋值 
	// 为1死亡时,将不再执行该单位的回合函数(即不需要在战斗中清除该单位的数据，仅在重新部署单位时生效)，其他单位许多函数也不会对该单位生效 
	int shenfen;     // 位置 玩家位置为0,          系统赋值 
	int id;           //  一般敌人才会有id  
	int type;         // 种类 0 ：小怪 1 ：精英，玩家 2 ：boss 
	int choose;       // 最近使用技能 (可考虑通过每回合赋值判断有无使用某些函数) 受struct chooseskills改变 默认值为0还是-1？ 系统赋值 
	int goal;         // 最近选择目标 (可考虑通过每回合赋值判断有无使用某些函数) 受struct choosegoal改变                     系统赋值 
	int shunxu;       // 总回合中6个单位执行顺序 ，其中玩家为0 为首个行动  系统赋值 
	float value[4];  // 基础 0.攻击力 1.防御力 2.法抗 3.生命上限 此处为基础值，在战斗开始前计入 
	int skillsmax;               // 该单位拥有的技能数量
 //  struct assemble_begin begin; 
	struct cause_damage cause;   // 造成伤害 最后接上目标的收到伤害链 
	struct cause_damage be;      // 受到伤害 无来源伤害可直接接上受到伤害 
	struct skills skills[5];  // 五个技能 结构体 指针 
	struct parametersum parametersum[4]; //  计算  0.攻击力 1.防御力 2.法抗 3.生命上限
	struct parametersum treatment; // 受治疗 
	struct beaddbuff beaddbuff; //被添加 buff
	float bedamage_parametersum[5]; // 五种损伤的对应数值 （直接给一个数组方便点） // 0,神经 1,侵蚀 2,灼燃 3,撕裂 4,凋亡 //损伤冷却buff存在无函数列表list 系统赋值 
	struct bedamage bedamage; //被添加元素损伤 
	struct attribute_huihe DoT; // dot 链表 委屈一下结构体和回合结构体公用 
	struct attribute_huihe begin;      // 回合开始
	struct attribute_huihe img;        // 回合进行 （包含选择技能链，包含执行技能 （均需要进行控制判断）） 
	struct attribute_huihe end;        // 回合结束 (包含结算cd)
	struct attribute_huihe additional; // 额外回合 
	struct attribute_huihe chooseskills;  //选择技能 (包含展示技能) 委屈一下结构体和回合结构体公用 
	struct attribute_huihe choosegoal;  //选择目标 (这个为技能自己触发，不在回合循环里) 委屈一下结构体和回合结构体公用 
	struct control control; // 控制判断链（不仅决定能不能释放技能，还决定能不能进行反击）
	struct list list; //无函数列表  
*/
