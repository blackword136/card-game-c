
// static 前缀是简化代码所用，不会被赋值到结构体里，因此不需要被其他文件访问 
void playskills_NULL (struct assemble *a , struct attribute *b , struct skills *c) { 	}// 空技能函数 
void playskills_0 (struct assemble *a , struct attribute *b , struct skills *c) { // 空技能 
	c->hanshu = playskills_NULL;
	strcpy (c->skillsname , empty_name);
	c->id = 0; 
}

void player_skills1_1_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第1个_等级1
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标  
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
//add_bedamage ( a , b->goal , NULL , 1000 , 1 , 0 , 0); 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 2 , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 200%攻击力物理直伤
}
void playskills1_1_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_1_1;
	c->id = 1011; 
	play_skill_name ( c->id , c->skillsname ) ;
}
static void player_skills1_1_tianjiabuff (struct assemble *a , struct attribute *b , int id , int storey , int skills ) {  // skills1_1 减防易伤 添加buff简化代码
	add_buff_xitong(a, "普攻攻击的20%减防" , 11, 2, 5, 
	"shenfen", b->goal, "struct skills", b->skills[skills], "storey", storey, "storeymax", -1, "floati0", -0.2);
	add_buff_xitong(a, "普攻攻击的20%易伤" , 15, 2, 5, 
	"shenfen", b->goal, "struct skills", b->skills[skills], "storey", storey, "storeymax", -1, "floati0", 0.2);
}
void player_skills1_1_2 (struct assemble *a , struct attribute *b , struct skills *c) {  // skills1级技能_第1个_等级2
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 提取选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	player_skills1_1_tianjiabuff (a , b , c->id , 1 , c->position); // 添加一层20%减防和10%易伤 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 4 , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 400%攻击力物理直伤 
}
void player_skills1_1_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 1_1 选择技能的追加攻击 
//	if(b->next != NULL)  
	b->next->hanshu (a , b->next);
	if(b == NULL) return;
	if (kongzhipandaun (a, b->buff.shenfen) == -1) return; // 受控制时跳过 
	if (! check_goal (a,  a->play[ b->buff.shenfen ].goal, b->buff.shenfen)) return; // 检测选择目标是否正确
	if (b->buff.id == 1013 && a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[2]) // 释放强化追加攻击 
	{ 
		a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[2] = 0; 
//		print_all ("触发技能@s的强化追加攻击\n" , a->play[ b->buff.shenfen ].skills[ b->buff.skills ].skillsname); 
//		print_all ("我将，巡征追猎。\n");
		print_all ("大捷，已定!\n");
		float beilv = 0 ;
		player_skills1_1_tianjiabuff (a , & (a->play[ b->buff.shenfen ]) , b->buff.id , 6 , b->buff.skills); // 添加6层20%减防和10%易伤 
		for (int j = 0; j < 6; j ++) 
		{
			if ( !a->play[ a->play[ b->buff.shenfen ].goal ].die )
			{
				add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 0) * 2 , 1 + beilv , 0 , b->buff.shenfen , 
				a->play[ b->buff.shenfen ].goal , b->buff.skills , 1 , 0);
				beilv += 0.1 ;
			}
			else break ;
		}
    	if ( !a->play[ a->play[ b->buff.shenfen ].goal ].die )
    	{
		    add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 0) * 4 , 1 + beilv , 1 , b->buff.shenfen , 
			a->play[ b->buff.shenfen ].goal , b->buff.skills , 1 , 0); 
		}
		else a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[0] += 7 - beilv / 0.1 ; // 返回剩余攻击次数的飞黄 
	}
	else 
	{
		if ( rand() % 2 ) print_all ("太慢!\n");
		else print_all ("不行。\n");
	//	print_all ("触发技能@s的追加攻击\n" , a->play[ b->buff.shenfen ].skills[ b->buff.skills ].skillsname); 
		player_skills1_1_tianjiabuff (a , & (a->play[ b->buff.shenfen ]) , b->buff.id , 1 , b->buff.skills); // 添加一层20%减防和10%易伤 
		add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 0) * 2 , 1 , 1 , b->buff.shenfen , a->play[ b->buff.shenfen ].goal , b->buff.skills , 1 , 0);  
	}
	if (b->buff.id == 1013)
	{
		a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[0] ++; // 飞黄层数增加 
		int *i = a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti ; // 是否强化 
		if (! i[1]&& i[0] >= 6) i[0] -= 6 , i[1] = 1; // 是否获得强化层数 
		if (i[1]) print_all ("下次追加攻击获得强化\n");
	}
	ifdie_rand_mubiao (a , &(a->play[ b->buff.shenfen ].goal)); // 如果此次追加攻击击杀目标，则切换目标
}
void playskills1_1_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_1_2; 
	c->id = 1012; 
	play_skill_name ( c->id , c->skillsname ) ;
	
	b->goal = -1;
	
	add_buff_xitong(a, "选择目标触发追加攻击" , 0, -1, 5, 
	"struct skills", *c, "position", 100, "hanshu_buff", player_skills1_1_attribute_huihe, "check", 0, "assemble", "choosegoal");
	// 一个典型的玩家系统添加Buff，一个单位 skills position hanshu_buff check assemble 五个信息即可，剩余为默认值 
//	struct attribute_huihe *p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 创造内存 
//	add_buff (& (p3->buff) , -1 , b->shenfen , 0 , 0 , b->shenfen , c->id , 100 , c->position); // 给buff赋值数值 
//	p3->hanshu = player_skills1_1_attribute_huihe; // 给关键的函数赋值 
//	hanshu_attribute_huihe (xunzhao_attribute_huihe (& (b->choosegoal) , c->id , p3->buff.position , NULL ) , p3);// 选泽目标
//	strcpy (p3->buff.name , "选择目标触发追加攻击");
}
void player_skills1_1_3 (struct assemble *a , struct attribute *b , struct skills *c) {  // skills1级技能_第1个_等级3 
//	c->inti[0] ++; // 飞黄层数增加
	if (c->inti[1])  // 有强化 
	{
		c->inti[1] = 0; // 清除强化 
		c->inti[2] = 1; // 下次追加攻击强化 
//		print_all ("@s进入额外回合\n",b->name);
		print_all ("我将，巡征追猎。\n");
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//		a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
	}
	else 
	{
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 提取选择目标
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		player_skills1_1_tianjiabuff (a , b , c->id , 1 , c->position); // 添加一层20%减防和10%易伤 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 6 , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 600%攻击力物理直伤 
		if(rand() % 2) print_all("不避，不悔!\n");
		else print_all("无惧，无畏!\n");
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 提取选择目标
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
		player_skills1_1_tianjiabuff (a , b , c->id , 1 , c->position); // 添加一层20%减防和10%易伤 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 6 , 1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 600%攻击力物理直伤 
	}
}
void player_skills1_1_3_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_1_3 展示 
//	int *i = c->inti ; // 是否强化 
//	if (! i[1]&& i[0] >= 6) i[0] -= 6 , i[1] = 1; // 是否获得强化层数 
	if (c->inti[1]) print_all ("此次释放技能后获得额外回合  ");
	print_all ("飞黄层数: (@d / 6)" , c->inti[0]); 
}
void playskills1_1_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_1_3; 
	c->id = 1013; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills1_1_3_showskills ;
	c->inti[0] = 6 ; // 初始飞黄为6 
	c->inti[1] = 0; // 是否强化 
	c->inti[2] = 0; // 下次追加攻击是否强化 
	
	b->goal = -1;
	
	add_buff_xitong(a, "选择目标触发追加攻击" , 0, -1, 5, 
	"struct skills", *c, "position", 100, "hanshu_buff", player_skills1_1_attribute_huihe, "check", 0, "assemble", "choosegoal");
//这里曾经由于单位初始赋值参数颠倒，导致地址和Buff混乱从而头疼了半天 
//struct attribute_huihe * p2 = &b->choosegoal;
//p2 = p2->next;
////if ( p2->next != NULL )printf("123 %d   \n",p2->next->buff.position );
//	while(p2->next == NULL) {
//		printf("%d   \n",p2->buff.position );
//		p2 = p2->next;
//	}
//printf("%d   \n",b->choosegoal.next->buff.position );
}

void player_skills1_2_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第2个_等级1
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标
	diffuse_cause_damage_3 (a , b->shenfen , c->position , 1.5 , 1 , 1 , b->goal , 1); // 主目标 1.5 副目标 1 直伤  物理 
}
void playskills1_2_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_2_1; 
	c->id = 1021; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills1_2_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第2个_等级2
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	float i1 = c->inti[0] * 0.01 + 1; 
	if (i1 >= 2) i1 = 1.99; //最多计入99层 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 2.5 , i1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 250%攻击力物理直伤
	
	for (int diffuse = - 1; diffuse < 1; diffuse ++)  // 打相邻两个 
	{
		int j = diffuse_tiqu_mubiao (a , b->goal , diffuse); 
		if (! j) continue; 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 1.5 , i1 , 1 , b->shenfen , j , c->position , 1 , 0); // 150%攻击力物理直伤
		
		j = diffuse_tiqu_mubiao (a , j , diffuse);
		if (! j) continue; 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) , i1 , 1 , b->shenfen , j , c->position , 1 , 0); // 100%攻击力物理直伤
	}
}
void player_skills1_2_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 造成伤害 兼半血增伤 position = 2000
	if (c->type_direct_damage == 1) 
	{ 
		a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[0] ++; // 造成直伤就加一层 谜底 
		if ( b->buff.id == 1023 ) a->play[0].skills[ b->buff.skills ].inti[ c->target_damage ] ++ ; // 添加解读 
	}
	if (c->skills == b->buff.skills && a->play[ c->target_damage ].hp <= 0.5) c->add_damage += 0.5 ; // 半血50%增伤 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	int *i = a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti;
	if (c->type_direct_damage == 1 && i[0] >= 99 && b->buff.id == 1023 && i[ c->target_damage ] > 0) // 造成直伤且谜底有99层 
	{
		add_cause_damage_max (a , i[0] * i[ c->target_damage ] , 1 , 0 , b->buff.shenfen , c->target_damage , b->buff.skills , 1 , 0); // 物理附伤
	}
}
void player_skills1_2_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_2展示  
	if ( c->inti[6] > 0 ) print_all ("存储解读层数: @d " , c->inti[6]); 
	print_all ("谜底层数: @d" , c->inti[0]); 
}
void playskills1_2_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_2_2;
	c->id = 1022; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills1_2_showskills ;
	c->inti[0] = 0 ; // 谜底层数 
	
	add_buff_xitong(a, "造成直伤时获得谜底" , 0, -1, 5, 
	"struct skills", *c, "position", 2000, "hanshu_buff", player_skills1_2_cause_damage, "check", 0, "assemble", "cause");
}
void player_skills1_2_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第2个_等级3
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	float i1 = c->inti[0] * 0.01 + 1; 
	if (i1 >= 2) i1 = 1.99; //最多计入99层 
	
	if ( c->inti[6]) // 主目标额外添加解读 
	{
		c->inti[6] = 0 ;
		c->inti[ b->goal ] += c->inti[6] ;
	}
	
	struct buff p5;  
	c->inti[0] += 6 , c->inti[ b->goal ] += 6; // 主目标额外添加6层谜底和解读
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 3.5 , i1 , 1 , b->shenfen , b->goal , c->position , 1 , 0); // 350%攻击力物理直伤
	
	for (int diffuse = - 1; diffuse < 1; diffuse ++) // 打相邻两个 
	{ 
		int j = diffuse_tiqu_mubiao (a , b->goal , diffuse); 
		if (! j) continue; 
		c->inti[0] += 2 , c->inti[ j ] += 2;  // 副目标额外添加2层谜底和解读
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 2.5 , i1 , 1 , b->shenfen , j , c->position , 1 , 0); // 250%攻击力物理直伤
		
		j = diffuse_tiqu_mubiao (a , j , diffuse);
		if (! j) continue; 
		add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 1.5 , i1 , 1 , b->shenfen , j , c->position , 1 , 0); // 150%攻击力物理直伤
	}
	
	if(c->inti[0] >= 99) // 仅谜底达到99层时，才能触发强化攻击 
	{
		if (c->inti[ b->goal ] < 42) // 模拟大招分配 
		{
			int sum = 1;
			for(int i = 1 ; i < 6 ; i ++) sum += c->inti[i] - 1; // 计算所有敌人解读层数之和 
			if(sum >= 42)
			{
				for(int i = 1 ; i < 6 ; i ++) if(i != b->goal)
				{
					c->inti[ b->goal ] += c->inti[i] - 1;
					c->inti[i] = 1;
				}
			}
		}
		if (c->inti[ b->goal ] >= 42) // 主目标解读层数大于42层 的追加攻击 
		{ 
	//		print_all ("@s解读层数达到42层,额外造成一次全体攻击\n" , a->play[ b->goal ].name );
			print_all ("我有一个大胆的想法\n");
			c->cd = 1;
			c->inti[ b->goal ] -= 42; 
			int yichu = c->inti[0] - 99; 
			for ( int j = 1; j <= 5 ; j ++ ) if (a->play[ j ].die != 1) // 强化战技享受两倍谜底倍率，且可计算溢出的谜底层数 
				add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * (1 + c->inti[0] * 0.03) , 
				1 + 0.02 * c->inti[0], 1 , b->shenfen , j , c->position , 1 , 0); 
			if (yichu > 0) c->inti[0] -= yichu; 
			if ( c->inti[0] >= 99 && a->play[ b->goal ].die != 1 ) c->inti[ b->goal ] += 15 ; // 释放强化战技后目标没死则为其添加15层解读 
		}
	}
	if(c->inti[7] && c->inti[0] >= 99 ) // 首次释放额外回合 
	{
		c->inti[7] = 0;
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	}
}
void playskills1_2_3_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { //  半血追击和死亡传递解读 
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ;
	if (a->play[ b->buff.shenfen ].hp <= 0.5 && b->buff.inti[0])  // 追加攻击
	{ 
		b->buff.inti[0] = 0 ;  
//		print_all ("@s血量低于50%,@s获得攻击力提升buff，并触发@s的追加攻击\n" , 
//		a->play[ b->buff.shenfen ].name , a->play[ b->buff.laiyuan ].name , a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].skillsname); 
		if ( rand() % 2 ) print_all ("转圈圈喽~\n");
		else print_all ("骨碌碌~\n");
		add_buff_xitong(a, "转圈圈的30%加攻" , 10, 3, 3, "buff", b->buff, "storeymax", 5, "floati", 1, 0.3);
		
		if (kongzhipandaun (a , b->buff.laiyuan) != -1) // 受控制时跳过 
		{
			float i1 = i[0] * 0.01 + 1;  // 提取谜底层数 
			if (i1 >= 2) i1 = 1.99; //最多计入99层 
			for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			{
				i[ j ] ++ , i[0] ++ ; // 解读和谜底额外加一层 
				add_cause_damage_max (a , tiqucanshu (a , b->buff.laiyuan , 0) , i1 , 1 , b->buff.laiyuan , j , b->buff.skills , 1 , 0); // 100%攻击力物理直伤
			}
			ifdie_rand_mubiao ( a , & ( a->play[ b->buff.laiyuan ].goal ) ) ; // 追加攻击后检测更换目标 
		}
	} // 追加攻击部分结束 
	if (dead_jiance ( a , b->buff.shenfen ) == 1 && b->buff.inti[1])  // 死亡传递解读
	{ 
		b->buff.inti[1] = 0 ;  
		int i2 = enemy_hp_panding  (a);  // 返回一个级别最高，血量最高的敌人 
		if (i2 != -1) i[ i2 ] += i[ b->buff.shenfen ]; // 添加解读 
		else i[6] += i[ b->buff.shenfen ]; // 存储给技能  无人可传递则储存给技能 
		i[ b->buff.shenfen ] = 0 ;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void playskills1_2_3_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff   i 为敌人进入的位置 
	a->play[0].skills[b->buff.skills].inti[ i ] = 1; // 初始解读为1层 
	
	add_buff_xitong(a, "半血追击" , 0, -1, 7, 
	"buff", b->buff, "shenfen", i, "position", 7000, "inti", 2, 1, 1, 
	"hanshu_buff", playskills1_2_3_cause_damage, "check", 0, "assemble", "be"); // 半血追击和死亡传递解读 
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}
void playskills1_2_3_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示敌人解读层数 
//	print_all("第@d个敌人：解读层数 @d \n" , i , a->play[0].skills[ b->inti[1]].inti[ i ]);     
	print_13("解读层数 @d " , a->play[b->buff.laiyuan].skills[b->buff.skills].inti[ i ]);
	b->next->hanshu (a , b->next , i);
}
void playskills1_2_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_2_3;
	c->id = 1023; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills1_2_showskills ;
	c->inti[0] = 25; // 谜底层数 -----------------初始添加25层谜底
	c->inti[1] = 1;  // 位置为1的敌人的解读层数 
	c->inti[2] = 1;  // 位置为2的敌人的解读层数 
	c->inti[3] = 1;  // 位置为3的敌人的解读层数 
	c->inti[4] = 1;  // 位置为4的敌人的解读层数 
	c->inti[5] = 1;  // 位置为5的敌人的解读层数 
	c->inti[6] = 25;  // 主目标额外添加解读 
	c->inti[ 7 ] = 1;  // 首次额外回合 
	int i = b->shenfen; 
	
	add_buff_xitong(a, "造成直伤时获得谜底" , 0, -1, 5, 
	"struct skills", *c, "position", 2000, "hanshu_buff", player_skills1_2_cause_damage, "check", 0, "assemble", "cause"); // 兼半血增伤 
	
	add_buff_xitong(a, "转圈圈的初始添加Buff" , 0, -1, 4, 
	"struct skills", *c, "hanshu_buff", playskills1_2_3_beginbeaddbuff, "check", 0, "assemble", "assemble_beginbeaddbuff");
	
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 敌人初始添加 半血追击和死亡传递解读
	{
		add_buff_xitong(a, "半血追击" , 0, -1, 7, 
		"struct skills", *c, "shenfen", j, "position", 7000, "inti", 2, 1, 1, 
		"hanshu_buff", playskills1_2_3_cause_damage, "check", 0, "assemble", "be"); // 半血追击和死亡传递解读 
	}
	
	add_buff_xitong(a, "解读层数展示" , 0, -1, 5, 
	"struct skills", *c, "position", 1000, "hanshu_buff", playskills1_2_3_showenemy, "check", 0, "assemble", "showenemy");
}

static void player_skills1_3_tianjiadot (struct assemble *a , struct attribute *b , int storey , int magnification , int goal, struct skills *c); 

void player_skills1_3_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills3级技能_第3个_等级1
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	add_buff_xitong(a, "奥迹dot" , 18, 3, 4, "shenfen", b->goal, "qingchu", 0,"struct skills", *c, "floati", 1, float(1)); // floati[0] = 1; // 倍率 
}
void playskills1_3_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_3_1; 
	c->id = 1031; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void playskills1_3_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // skills1_3的死亡传递 
	int success = 0 ;
	if (dead_jiance ( a , b->buff.shenfen ) == 1 && b->buff.inti[0]) 
	{ 
		b->buff.inti[0] = 0 ;  
		if (b->buff.id == 1032) 
		{ // 相邻目标
			for (int diffuse = - 1; diffuse < 1; diffuse ++) 
			{ // 相邻两个 
				int j = diffuse_tiqu_mubiao (a , b->buff.shenfen , diffuse); 
				if (! j) continue;  
				struct attribute_huihe *p2 = xunzhao_attribute_huihe (& (a->play[ j ].DoT) , b->buff.id , 500 , &success); 
				if (success) 
				player_skills1_3_tianjiadot (a , & (a->play[ b->buff.laiyuan ]) , p2->buff.storey , 
				0 , j, & (a->play[ b->buff.laiyuan].skills[b->buff.skills]));
			}
		}
		else if (b->buff.id == 1033) 
		{ // 剩余敌人 
			a->play[b->buff.laiyuan].skills[b->buff.skills].inti[0] = 1; // 触发死亡转移时，使被动额外回合可触发 
			for (int goal = 1; goal <= 5; goal ++)
			if (goal != b->buff.shenfen && a->play[ goal ].die != 1) 
			{
				struct attribute_huihe *p2 = xunzhao_attribute_huihe (& (a->play[ goal ].DoT) , b->buff.id , 500 , &success); 
				if (success) 
				player_skills1_3_tianjiadot (a , & (a->play[ b->buff.laiyuan ]) , p2->buff.storey , 
				0 , goal, & (a->play[ b->buff.laiyuan].skills[b->buff.skills]));
			}
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void player_skills1_3_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills3级技能_第3个_等级2
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (check_goal (a , b->goal , b->shenfen))  // 检测选择目标是否正确
	for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) // 打三 
	{
		int j = diffuse;  
		if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
			player_skills1_3_tianjiadot (a , b , 1 , 1 , j, c); // 倍率为100% 
	}
	if (c->inti[0]) 
	{
		c->inti[0] = 0;  
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//		a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
	}
}
void playskills1_3_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_3_2; 
	c->id = 1032; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 1; // 首次使用获得额外回合 
}
void player_skills1_3_3_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // skills1_3_3的受伤传递
	int storey = 0; 
	if (c->dot) storey = 1; 
	else if (c->type_direct_damage && rand() % 2) storey = 1; 
	else if (! rand() % 4) storey = 1; 
//print_all ("找不到2\n"); 
//	print_all ("@d   @d   @d   @d   \n",b->buff.id,b->buff.laiyuan,b->buff.shenfen,storey);
//getch();
	if (storey) 
		player_skills1_3_tianjiadot (a , & (a->play[ b->buff.laiyuan ]) , storey , 0 , 
		b->buff.shenfen, & (a->play[ b->buff.laiyuan].skills[b->buff.skills]));
	b->next->hanshu (a , b->next , c);
}
void player_skills1_3_3_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // skills1_3_3 的被添加dot
//if ( b->next != NULL ) print_all ("@d   \n",b->next->buff.position);
//print_all ("@d  @d  @d  \n",c->buff.id,b->buff.id,c->leixing);
//int success = 0 ;
//struct beaddbuff *p4 = xunzhao_beaddbuff (& (a->play[1].beaddbuff) , 1033 , 500 , &success);
//if ( success ) print_all ("@d   \n",p4->buff.id);
//else print_all ("找不到\n");
//struct cause_damage *p2 = xunzhao_cause_damage (& (a->play[ b->buff.shenfen ].be) , 1033 , 500 , &success);
//if ( success ) print_all ("@d   \n",p2->buff.id);
//getch();
	if (c->buff.id != b->buff.id && c->leixing == 18) // 被添加dot buff,且来源不是此技能id 
		player_skills1_3_tianjiadot (a , & (a->play[ b->buff.laiyuan ]) , 2 , 0 , 
		b->buff.shenfen, & (a->play[ b->buff.laiyuan].skills[b->buff.skills])); 
		
	if ( b->next != NULL ) b->next->hanshu (a , b->next , c);
}
static void player_skills1_3_tianjiadot (struct assemble *a , struct attribute *b , int storey , int magnification , int goal, struct skills *c) { // skills1_3 简化代码 
	if(add_buff_xitong(a, "奥迹dot", 18, -1, 7, 
	"shenfen", goal, "position", 1000, "qingchu", 0, "storey", storey, "storeymax", -1, "struct skills", *c, "floati", 1, float(1)) == 2)
	{
		add_buff_xitong(a, "奥迹的死亡传递" , 0, -1, 7, 
		"shenfen", goal, "zhengfu", -1, "position", 7000, "hanshu_buff", playskills1_3_cause_damage, "struct skills", *c, "inti0", 1, "assemble", "be");
		if (c->id == 1033) 
		{
			add_buff_xitong(a, "奥迹的受伤传递" , 0, -1, 6,  // skills1_3_3 的受伤传递 
			"shenfen", goal, "zhengfu", -1, "position", 500, "hanshu_buff", player_skills1_3_3_be, "struct skills", *c, "assemble", "be");
			add_buff_xitong(a, "奥迹的被添加dot" , 0, -1, 6,   // skills1_3_3 的被添加dot
			"shenfen", goal, "zhengfu", -1, "position", 500, "hanshu_buff", player_skills1_3_3_beaddbuff, "struct skills", *c, "assemble", "beaddbuff"); 
		}
	}
	if (magnification) 
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * magnification , 1 , 1 , b->shenfen , goal , c->position , 2 , 0); // 攻击力法术直伤 
}
void player_skills1_3_3_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_3_3展示  
	if (c->inti[0]) print_all ("可进入额外回合 "); 
}
void player_skills1_3_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills3级技能_第3个_等级3
	for (int goal = 1; goal <= 5; goal ++) if (a->play[ goal ].die != 1) 
		player_skills1_3_tianjiadot (a , b , 1 , 3 , goal, c); // 倍率为300% 
	if (c->inti[0]) 
	{ 
		c->inti[0] = 0;  
		c->cd = 1;
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//		a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
	}
}
void playskills1_3_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_3_3; 
	c->id = 1033; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills1_3_3_showskills ;
	c->inti[0] = 1; // 首次使用获得额外回合 
}

void player_skills1_4_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第4个_等级1
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (check_goal (a , b->goal , b->shenfen)) // 检测选择目标是否正确 
	a->play[ b->goal ].DoT.hanshu (a , & (a->play[ b->goal ].DoT)); // 执行目标dot函数 
}
void playskills1_4_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_4_1; 
	c->id = 1041; 
	play_skill_name ( c->id , c->skillsname ) ;
}
static void playskills1_4_cause ( struct assemble *a , struct attribute *b , struct skills *c , int magnification , int goal , int x , int dot ) ;
void player_skills1_4_bedot_hp (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // skills1_4的受dot伤害转治疗 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->dot && c->sum > 0) unit_hp_recover (a , b->buff.laiyuan , 0.25 * c->sum);
}
void player_skills1_4_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第4个_等级2
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确 
	for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
	{ // 打三 
		int j = diffuse;  
		if ( j == b->goal || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
			if (j == b->goal) playskills1_4_cause ( a , b , c , 1 , j , 0 , 1 ) ;
			else playskills1_4_cause ( a , b , c , 1 , j , 0 , 0 ) ;
	}
}
void playskills1_4_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_4_2; 
	c->id = 1042; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills1_4_3_printf (struct assemble *a , struct attribute_huihe *b) {  // 技能 1_4_3 回合开始展示 
//	struct list *p4 = & (a->play[ b->buff.shenfen ].list); 
//	if (! xunzhao_list (p4 , b->buff.id , 0)) cuowu(1); 
	int *xp = & (a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[0]) ; 
	(*xp) ++; // 回合开始自动加一层 
	if (*xp < 5) print_all ("@s的能量层数: @d\n" , a->play[ b->buff.shenfen ].skills[ b->buff.skills ].skillsname , *xp); 
	else print_all ("@s的能量层数: @d  已达到5层\n" , a->play[ b->buff.shenfen ].skills[ b->buff.skills ].skillsname , *xp); 
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void player_skills1_4_3_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_4_3展示  
	if (c->inti[0] < 5) print_all ("能量层数: (@d / 5)" , c->inti[0]); 
	else print_all ("能量层数: @d  已达到5层" , c->inti[0]); 
}
void player_skills1_4_3_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 技能1_4_3 的死亡判定 
	if (dead_jiance ( a , b->buff.shenfen ) == 1 && b->buff.inti[0]) 
	{
		b->buff.inti[0] = 0 ;
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] ++; // // 敌人死亡加一层
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
static void playskills1_4_cause ( struct assemble *a , struct attribute *b , struct skills *c , int magnification , int goal , int x , int dot ) { // // skills1_4 简化代码
//	x 表示添加游丝还是触电 ， dot 表示是否触发dot和添加dot转奶
	if ( x ) // 1043的添加游丝 
	{
		add_buff_xitong(a, "游丝" , 18, 3, 5, "shenfen", goal, "struct skills", *c, "storeymax", -1, "mark", 1, "floati", 1, float(2));
	}
	else // 添加触电 
	{
		add_buff_xitong(a, "触电" , 18, 3, 5, "shenfen", goal, "struct skills", *c, "storeymax", 3, "mark", 2, "floati", 1, float(1));
	}
	if ( dot ) // 添加掠夺和引爆dot 
	{
		if (add_buff_xitong(a, "dot转奶" , 0, -1, 5, 
		"shenfen", goal, "struct skills", *c, "position", 900, "hanshu_buff", player_skills1_4_bedot_hp, "assemble", "be") == 2 && c->id == 1043)
		{ // 初始添加上面的 Buff 时，添加下面的 buff 
			add_buff_xitong(a, "掠夺" , 0, -1, 7, 
			"zhengfu", -1, "shenfen", goal, "struct skills", *c, "position", 7000, "inti", 1, 1, 
			"hanshu_buff", player_skills1_4_3_cause_damage, "assemble", "be");
		}
		if(a->play[ goal ].hp > 0)a->play[ goal ].DoT.hanshu (a , & (a->play[ goal ].DoT)); // 执行目标dot函数 
	}
	add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * magnification , 1 , 1 , b->shenfen , goal , c->position , 2 , 0); // 造成法术直伤 
}
void player_skills1_4_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第4个_等级3
	if (c->inti[0] >= 5) 
	{
		c->inti[0] -= 5; 
		c->inti[0] ++; // // 使用技能加一层
		for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1) playskills1_4_cause ( a , b , c , 5 , j , 1 , 1 ) ;
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
	}
	else 
	{
		c->inti[0] ++; // // 使用技能加一层
		b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
		if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确 
	
		for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
		{ // 打三 
			int j = diffuse;  
			if ( j == b->goal || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) // 添加触电 
			{
				if (j == b->goal) playskills1_4_cause ( a , b , c , 3 , j , 0 , 1 );
				else playskills1_4_cause ( a , b , c , 3 , j , 0 , 0 );
			}
		}
	}
}
void playskills1_4_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_4_3; 
	c->id = 1043; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 5 ; // 能量 
	c->showskills = player_skills1_4_3_showskills ;
	
	add_buff_xitong(a, "能量层数展示" , 0, -1, 5, 
	"struct skills", *c, "position", 5000, "hanshu_buff", player_skills1_4_3_printf, "check", 0, "assemble", "begin"); // 回合开始展示 能量层数 
}

void player_skills1_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第5个_等级1
	if (b->hp >= 1) return;
	c->cd = 3; 
//b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
//if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确 
//addhp.value = tiqucanshu (a , b->goal , 3) * 0.2; 
//a->play[ b->goal ].treatment.hanshu (a , & (a->play[ b->goal ].treatment) , & addhp); 
	unit_hpmax_percentage (a , b->shenfen , (1 - b->hp) * 0.2);
}
void playskills1_5_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_5_1; 
//	strcpy (c->skillsname , "急救");
	c->id = 1051; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills1_5_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第5个_等级2
	if (b->hp >= 1) return;
	c->cd = 3; 
	unit_hpmax_percentage (a , b->shenfen , (1 - b->hp) * 0.4);
}
static void player_skills1_5_addbuff (struct assemble *a , struct attribute *b , struct skills *c) {
	add_buff_xitong(a, "受治疗提升50%" , 21, 3, 3, "struct skills", *c, "storeymax", 3, "floati", 1, 0.5);
}
void player_skills1_5_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 技能1_5的 回合开始半血时回血 position = 450 
	if (a->play[ b->buff.shenfen ].hp <= 0.5 && a->huihe >= b->buff.inti[0] + 3)  // 通过回合数判定 等效三回合cd 
	{
		print_all ("触发急救!\n");
		b->buff.inti[0] = a->huihe; // 记录buff cd 
		if (b->buff.id == 1053)  // 等级三的受治疗量增加 
			player_skills1_5_addbuff (a , &(a->play[b->buff.shenfen]) , &(a->play[b->buff.shenfen].skills[b->buff.skills]));
		unit_hpmax_percentage (a , b->buff.shenfen , (1 - a->play[ b->buff.shenfen ].hp) * 0.4);
	} 
	b->next->hanshu (a , b->next);
}
void player_skills1_5_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_5展示  
	int success = 0 , cd = 0 ;
	struct attribute_huihe *p7 = xunzhao_attribute_huihe (& (b->begin) , c->id , 450 , &success);
	if ( success )  
	{
		if ( ( cd = p7->buff.inti[0] + 3 - a->huihe ) > 0 )
		print_all ("回合开始时治疗cd中: @d" , cd);
	}
	else cuowu(0);
	if (c->id == 1053)  
	{
		struct cause_damage *p3 = xunzhao_cause_damage (& (b->be) , c->id , 900 , &success);
		if ( success )  
		{
			if ( ( cd = p3->buff.inti[0] + 3 - a->huihe ) > 0 )
			print_all (" 受伤时治疗cd中: @d" , cd);
		}
		else cuowu(0); 
	}
}
static void playskills1_5_addsk (struct assemble *a , struct attribute *b , struct skills *c) { // 1_5_addsk
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills1_5_showskills ;
	
	add_buff_xitong(a, "回合开始时半血回血" , 0, -1, 7,  //  急救的回合开始半血时回血  inti[0] = -3; // 表示cd 
	"struct skills", *c, "position", 450, "zhengfu", 1, "inti", 1, -3, "hanshu_buff", player_skills1_5_attribute_huihe, "check", 0, "assemble", "begin");
}
void playskills1_5_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_5_2; 
	c->id = 1052; 
	playskills1_5_addsk (a , b , c);
}
void player_skills1_5_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第5个_等级3
	if (b->hp >= 1) return;
	c->cd = 1; 
	// 等级三的受治疗量增加 
	player_skills1_5_addbuff (a , b , c);
	unit_hpmax_percentage (a , b->shenfen , (1 - b->hp) * 0.4);
}
void playskills1_5_3_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 技能1_5_3的 受伤后半血时回血
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (a->play[ b->buff.shenfen ].hp <= 0.5 && a->huihe >= b->buff.inti[0] + 3)  // 通过回合数判定 等效三回合cd 
	{
		print_all ("触发急救!\n");
	// 等级三的受治疗量增加 
		player_skills1_5_addbuff (a , &(a->play[b->buff.shenfen]) , &(a->play[b->buff.shenfen].skills[b->buff.skills]));
		b->buff.inti[0] = a->huihe;
		unit_hpmax_percentage (a , b->buff.shenfen , (1 - a->play[ b->buff.shenfen ].hp) * 0.4);
	} 
}
void playskills1_5_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_5_2; 
//	strcpy (c->skillsname , "急救");
	c->id = 1053; 
	playskills1_5_addsk (a , b , c);
	
	add_buff_xitong(a, "受伤后半血时回血" , 0, -1, 7,  //  急救的受伤后半血时回血 inti[0] = -3; // 表示cd
	"struct skills", *c, "position", 900, "zhengfu", 1, "inti", 1, -3, "hanshu_buff", playskills1_5_3_be, "check", 0, "assemble", "be");
}

void player_skills1_6_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第6个_等级1
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
	{ // 打三 
		int j = diffuse;  
		if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
		{
			int value = tiqucanshu (a , b->shenfen , 0) * 0.5; // 50%攻击力
			if (j == b->goal) value *= 2; // 主目标2倍 
			add_bedamage ( a , j , NULL , value , 2 , 0 , 0); // 造成灼燃损伤 
			add_cause_damage_max (a , value , 1 , 1 , b->shenfen , j , c->position , 2 , 0); // 法术直伤
		} 
	}
}
void playskills1_6_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_6_1;
	c->id = 1061; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills1_6_tianjiabuff (struct assemble *a , int shenfen , int goal , int id , int skills , float beilv) { // 1_6添加损伤增减 
	add_buff_xitong(a, "天坠之火的受到损伤增加" , 19, 3, 3, 
	"shenfen", goal, "struct skills", a->play[shenfen].skills[skills], "floati", 1, 0.5 + 0.5 * (id == 1063));
	add_bedamage ( a , goal , NULL ,  tiqucanshu (a , shenfen , 0) * beilv , 2 , 0 , 0); // 造成灼燃损伤
	add_cause_damage_max (a ,  tiqucanshu (a , shenfen , 0) * beilv , 1 , 1 , shenfen , goal , skills , 2 , 0); // 法术直伤
}
void player_skills1_6_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第6个_等级2
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	struct cause_damage_transfer e; 
	for (int diffuse = b->goal - 1; diffuse <= b->goal + 1; diffuse ++) 
	{ // 打三 
		int j = diffuse;  
		if ((j == b->goal) || (j = diffuse_tiqu_mubiao (a , b->goal , diffuse - b->goal))) 
		{
			player_skills1_6_tianjiabuff (a , b->shenfen , j , c->id , c->position , 1.5 * ( 1 + (j == b->goal) )); // 添加受损伤增加  150%攻击力  主目标2倍 
		} 
	}
}
void playskills1_6_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_6_2;
	c->id = 1062; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills1_6_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第6个_等级3
//print_all ("@d   \n",c->inti[0]);
	if (c->inti[0])  // 强化主动技
	{ 
		c->cd = 1;
		c->inti[0] --; 
		for (int j = 1; j <= 5; j ++) if (a->play[ j ].die != 1) // 攻击敌方全体
		{  
			player_skills1_6_tianjiabuff (a , b->shenfen , j , c->id , c->position , 3); // 添加受损伤增加 
		}
		for (int x = 1; x <= 5; x ++)  // 5次弹射
		{ 
			int j = rand_tiqu_mubiao (a); 
			player_skills1_6_tianjiabuff (a , b->shenfen , j , c->id , c->position , 1); // 添加受损伤增加 
		}
		
		print_all ("@s进入额外回合\n",b->name);
		b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//		a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
	}
	else 
	{
		player_skills1_6_2 (a , b , c);
	}
}
void playskills1_6_3_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 灼燃引爆和追加攻击
	if (c->sum > 0) b->buff.floati[0] += c->sum; // 记录造成损伤 
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->baofa && c->leixing == 2) // 灼燃爆发 触发追加攻击 
	{ 
//		print_all ("@s灼燃爆发，触发@s的追加攻击\n", a->play[ b->buff.shenfen ].name , a->play[ b->buff.laiyuan ].name); 
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] ++; // 强化主动技 ++
		print_all ("逃不掉的!\n");
		if (kongzhipandaun (a , b->buff.shenfen) != -1)  // 受控制时跳过 
		{
			for (int j = 1; j <= 5; j ++) if (a->play[ j ].die != 1)  // 攻击敌方全体 
			{
				player_skills1_6_tianjiabuff (a , b->buff.laiyuan , j , b->buff.id , b->buff.skills , 2.5); // 添加受损伤增加  250%
			}
		}
		if (a->play[ b->buff.shenfen ].die != 1) 
		{
			float value = tiqucanshu (a , b->buff.laiyuan , 0) * ( 1 + b->buff.floati[0] / 300 ); // 攻击力乘 1 + 损伤统计量 / 300
			b->buff.floati[0] = 0; // 损伤统计量清0 
			add_cause_damage_max (a , value , 1 , 0 , b->buff.laiyuan , b->buff.shenfen , b->buff.skills , 2 , 0); //引爆的附伤 
		}
	}
}
void player_skills1_6_3_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 1_6_3 玩家回合开始追击 
	if (b->buff.inti[0]) 
	{
		b->buff.inti[0] = 0;
		b->buff.time = 1; // 某种方式上实现了自毁
		print_all ("逃不掉的!\n");
		a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] ++; // 强化主动技 ++
		if (kongzhipandaun (a , b->buff.shenfen) != -1)  // 受控制时跳过 
		{
			for (int j = 1; j <= 5; j ++) if (a->play[ j ].die != 1)  // 攻击敌方全体 
			{
				player_skills1_6_tianjiabuff (a , b->buff.laiyuan , j , b->buff.id , b->buff.skills , 2.5); // 添加受损伤增加 
			}
		}
	}
	b->next->hanshu (a , b->next);
}
void playskills1_6_3_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff   i 为敌人进入的位置 
	add_buff_xitong(a, "灼燃引爆和追加攻击" , 0, -1, 8, 
	"shenfen", i, "struct skills", a->play[b->buff.laiyuan].skills[b->buff.skills], "position", 1800, "zhengfu", -1, "floati", 1, 0, 
	"hanshu_buff", playskills1_6_3_bedamage, "check", 0, "assemble", "bedamage");
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}
void player_skills1_6_3_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_6_3展示  
	if ( c->inti[0]) print_all ("此次攻击拥有强化 (强化剩余次数: @d)" , c->inti[0]);
}
void playskills1_6_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_6_3;
	c->inti[0] = 0; // 强化主动技能次数 
	c->id = 1063; 
	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills1_6_3_showskills ;
	
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 敌人初始添加 灼燃引爆和追加攻击
	{
		add_buff_xitong(a, "灼燃引爆和追加攻击" , 0, -1, 8, 
		"shenfen", j, "struct skills", *c, "position", 1800, "zhengfu", -1, "floati", 1, 0, 
		"hanshu_buff", playskills1_6_3_bedamage, "check", 0, "assemble", "bedamage");
	}
	
	add_buff_xitong(a, "天坠之火的初始添加Buff" , 0, -1, 4, 
	"struct skills", *c, "hanshu_buff", playskills1_6_3_beginbeaddbuff, "check", 0, "assemble", "assemble_beginbeaddbuff");

	add_buff_xitong(a, "首回合的追加攻击" , 0, -1, 7, 
	"struct skills", *c, "zhengfu", 1, "inti", 1, 1, "position", 100, 
	"hanshu_buff", player_skills1_6_3_attribute_huihe, "check", 0, "assemble", "begin"); //  玩家首回合开始时触发一次追加攻击
}

void player_skills1_7_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 1_7 攻击力增加 
	if (b->buff.inti[0])  // 技能开始时
		c->magnification_ride += b->buff.floati[0] * a->play[ b->buff.shenfen ].skills[ b->buff.skills ].inti[1]; // 向技能提取攻击力buff层数 
//	else if (a->huihe > 20 + b->buff.inti[1]) c->magnification_ride += 20 * b->buff.floati[0];
	else 
	{
		if ( ( a->huihe - b->buff.inti[1]) > 20 ) c->magnification_ride += b->buff.floati[0] * 20; // 最多统计20层 
		c->magnification_ride += b->buff.floati[0] * (a->huihe - b->buff.inti[1]); // 初始有一层 
	} 
	b->next->hanshu (a , b->next , c); 
}
void player_skills1_7_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_7展示  
	if ( c->inti[0]) print_all ("技能已开启 攻击力叠加层数: @d" , c->inti[1]); 
	else 
	{
		if ( a->huihe - c->inti[2] >= 20 ) print_all ("攻击力已叠满 20 层"); 
		else print_all ("攻击力叠加层数: @d" , a->huihe - c->inti[2]); 
	}
}
void player_skills1_7_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 1_7 的技能结束判定时机 
	if (a->huihe == b->buff.storey)  // 时机 回合数以达到 
	{
	    int success = 0 ;
		struct parametersum *p2 = xunzhao_parametersum (& (a->play[ b->buff.shenfen ].parametersum[0]) , b->buff.id , 500 , &success); 
		if (!success) cuowu(1);
		p2->buff.inti[0] = 0; // 通知该buff技能已关闭 
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
		i[2] = p2->buff.inti[1] = a->huihe; // 使攻击力buff 数值按回合数计算 
		i[0] = 0; // 表示技能关闭 
		a->play[ b->buff.shenfen ].skills[ b->buff.skills ].cd = 20; // 技能进入cd 
	}
	b->next->hanshu (a , b->next);
} 
static void playskills1_7_addsk (struct assemble *a , struct attribute *b , struct skills *c) {
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = 0; // 表示技能默认关闭 
	c->inti[1] = 0; // 表示当前统计的加攻层数 
	c->inti[2] = 0; // 给展示技能计算层数 由于技能开启时 c->inti[1]表示攻击力层数，因此需要额外一个参数给展示技能储存 
	c->showskills = player_skills1_7_showskills ;
	
	add_buff_xitong(a, "攻击力提升" , 10, -1, 7, 
	"struct skills", *c, "zhengfu", 1, "qingchu", 0, "inti", 2, 0, 0 - 10 * (c->id == 1073), "floati", 1, 0.05 * ( 1 + (c->id == 1073) ), 
	"hanshu_buff", player_skills1_7_parametersum, "check", 0);
		
//	p3->buff.floati[0] = 0.05 * ( 1 + (c->id == 1073) ); // 每层提升多少百分比攻击力 
//	p3->buff.inti[0] = 0; // 让技能提示该buff此时技能是否处于开启中 
//	p3->buff.inti[1] = 0 - 10 * (c->id == 1073); // 通过回合差计算当前有几层攻击力层数 
	
	if(c->id != 1071)
	{
		add_buff_xitong(a, "技能结束时机" , 0, -1, 6, 
		"struct skills", *c, "position", 4800, "storey", -1,  
		"hanshu_buff", player_skills1_7_attribute_huihe, "check", 0, "assemble", "end"); // storey = -1; // 技能与回合数比较 的技能结束判定 
	}
}
void playskills1_7_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = playskills_NULL; // 没有主动技能 
	c->id = 1071; 
	playskills1_7_addsk (a , b , c);
}
static void player_skills1_7_cause_damage (struct assemble *a , struct attribute *b , struct skills *c , int goal , int type) { // 1_7 造成伤害 简化代码所用
	struct cause_damage_transfer e;  
	float value; 
	if (type == 3)  // 造成真伤 
	{
		value = tiqucanshu (a , b->shenfen , 0) * 0.5 * (1 + c->inti[0] * 2); // 通过乘除省去了检测 c->inti[0]是否处于技能期间的三倍真伤 
		if ( add_cause_damage (a , & e , value , 1 , 0 , b->shenfen , goal , c->position , 3 , 0 ) ) // 50%攻击真实附伤  
		{
			a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
			if (c->inti[0]&& e.dead && c->inti[1] > 0) c->inti[1] --; // 技能已开启 则 击杀目标减少一层攻击力buff 
		}
	}
	else  // 技能期间的直伤 
	{
		value = tiqucanshu (a , b->shenfen , 0) * 0.3 * c->inti[1]; // 攻击力	乘 0.3 乘 攻击力层数 
		for (int j = 1; j <= 5; j ++) if (a->play[ j ].die != 1)  // 攻击敌方全体
		if ( add_cause_damage (a , & e , value , 1 , 1 , b->shenfen , j , c->position , 1 , 0 ) ) // 物理直伤  
		{ 
			a->play[ b->shenfen ].cause.hanshu (a , & (a->play[ b->shenfen ].cause) , & e);
			if (e.dead && c->inti[1] > 0) c->inti[1] --; // 击杀目标减少一层攻击力buff 
		}
	}
}
void player_skills1_7_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第7个_等级2
	if (!c->inti[0])  // 技能从关闭变成开启 
	{
		int success = 0 ;
		struct parametersum *p2 = xunzhao_parametersum ( & (b->parametersum[0]) , c->id , 500 , &success); 
		if (!success) cuowu(1); 
		c->inti[0] = p2->buff.inti[0] = 1; // 表示技能开始 
		c->inti[1] = a->huihe - p2->buff.inti[1]; // 计算加攻层数 并赋值给各个buff 
		if ( c->inti[1] > 20 ) c->inti[1] = 20; // 最多统计20层 
		struct attribute_huihe *p3 = xunzhao_attribute_huihe ( & (b->end) , c->id , 4800 , &success); 
		if (!success) cuowu(1); 
		p3->buff.storey = a->huihe + 5; // 技能结束时机 
//		p3->buff.inti[0] = a->huihe + 5; // 技能结束时机 
	}
	player_skills1_7_cause_damage (a , b , c , 0 , 1);  
}
void playskills1_7_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_7_2;  
	c->id = 1072; 
	playskills1_7_addsk (a , b , c);
}
void player_skills1_7_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第7个_等级3
	if (!c->inti[0])  // 技能从关闭变成开启 
	{
		int success = 0 ;
		struct parametersum *p2 = xunzhao_parametersum (& (b->parametersum[0]) , c->id , 500 , &success); 
		if (!success) cuowu(1); 
		c->inti[0] = p2->buff.inti[0] = 1; // 表示技能开始 
		c->inti[1] = a->huihe - p2->buff.inti[1]; // 计算加攻层数 并赋值给各个buff 
		if ( c->inti[1] > 20 ) c->inti[1] = 20; // 最多统计20层 
		c->inti[1] *= 3 ; // 3级技能使加攻层数翻三倍 
		struct attribute_huihe *p3 = xunzhao_attribute_huihe (& (b->end) , c->id , 4800 , &success); 
		if (!success) cuowu(1);
		p3->buff.storey = a->huihe + 5; // 技能结束时机 
//		p3->buff.inti[0] = a->huihe + 5; // 技能结束时机 
	}
	player_skills1_7_cause_damage (a , b , c , 0 , 1);  
}
void player_skills1_7_3_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 造成直伤后附加真实附伤 position = 2000
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->type_direct_damage)
player_skills1_7_cause_damage (a , &(a->play[ b->buff.shenfen ]) , &(a->play[ b->buff.shenfen ].skills[ b->buff.skills ]) , c->target_damage , 3);
}
void player_skills1_7_3_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 受到直伤后附加真实附伤 position = 500
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if (c->type_direct_damage && !a->play[b->buff.shenfen].die)
player_skills1_7_cause_damage (a , & (a->play[ b->buff.shenfen ]) , & (a->play[ b->buff.shenfen ].skills[ b->buff.skills ]) , c->source_damage , 3);
}
void playskills1_7_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_7_3;  
	c->id = 1073; 
	playskills1_7_addsk (a , b , c);
//	play_skill_name ( c->id , c->skillsname ) ;
//	c->inti[0] = 0; // 表示技能默认关闭 
	c->inti[1] = -10; // 表示当前统计的加攻层数 
	c->inti[2] = -10; // 给展示技能计算层数 由于技能开启时 c->inti[1]表示攻击力层数，因此需要额外一个参数给展示技能储存 
	
	add_buff_xitong(a, "造成直伤时追加真伤" , 0, -1, 5, 
	"struct skills", *c, "position", 2000,
	"hanshu_buff", player_skills1_7_3_cause, "check", 0, "assemble", "cause"); //  造成直伤时追加真伤
	
	add_buff_xitong(a, "受到直伤时追加真伤" , 0, -1, 5, 
	"struct skills", *c, "position", 500,
	"hanshu_buff", player_skills1_7_3_be, "check", 0, "assemble", "be");  //  受到直伤时追加真伤
}

static void player_skills1_8_kanpozhan (struct assemble *a , struct attribute *b , struct skills *c) { // 强化反击 
//	cause_damage_be_block ( c ); // 格挡 
	c->inti[1] = 0; // 强化反击置零 
	if ( rand() % 2 ) print_all ("上决浮云，喝!\n");
	else print_all ("下绝地纪，灭!\n"); 
	c->inti[5] = 1 ;   // 等效添加增伤 
	for ( int j = 1; j <= 5 ; j ++ ) if (a->play[ j ].die != 1) 
	{
		if ( j == c->inti[2] )
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 8 , 1 , 1 , b->shenfen , j , c->position , 1 , 0); // 800%攻击力物理直伤
		else 
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * 4 , 1 , 1 , b->shenfen , j , c->position , 1 , 0); // 400%攻击力物理直伤
	}
	float i2 = 0.8 ; // 基础弹射倍率0.8 
	int jishu = 3; // 基础弹射次数3 
	if(c->inti[4] > 120 ) 
	{
		i2 += (c->inti[4] - 120) * 0.01 ; // 消耗大于120的，每多一点，加一点倍率 。最多200%倍率 
		jishu += (c->inti[4] - 120) / 20 ; // 消耗大于120的，每多20点，加一次附伤 。最多9次 
	}
	for ( int j = 0; j < jishu ; j ++ ) // 弹射 
	{
		int i4 ;
		if ( i4 = rand_tiqu_mubiao (a) )
			add_cause_damage_max (a , tiqucanshu (a , b->shenfen , 0) * i2 , 1 , 0 , b->shenfen , i4 , c->position , 1 , 0); // i2%攻击力物理附伤
		else break;
	}
}
void player_skills1_8_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 1_8_1 的反击 500
	if (c->type_direct_damage && kongzhipandaun (a , b->buff.shenfen) != -1 ) 
	{  //  受到直伤时 
	//	print_all ("@s受到@s的攻击触发追加攻击 ",a->play[b->buff.shenfen].name , a->play[c->source_damage].name);
		int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
		if ( b->buff.id != 1083 && (! i[1]) && i[2] != c->source_damage ) 
		{
			if (rand() % 2) print_all ("来得正好\n");
			else print_all ("就是你了\n");
		}
		int goal = c->source_damage; 
		if(ifdie_rand_mubiao (a , &goal)) // 目标死亡随机切换目标 
		{
			if (b->buff.id == 1081) 
				add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 0) * 1.5 , 1 , 0 , 
				b->buff.shenfen , goal , b->buff.skills , 1 , 0); // 150%攻击力物理附伤
		    else if (b->buff.id == 1082) 
			{
		   	    unit_hp_recover(a , b->buff.shenfen , tiqucanshu (a , b->buff.shenfen , 0) * 0.15 ); // 回复15%攻击力血量 
		    	diffuse_cause_damage_3 (a , b->buff.shenfen , b->buff.skills , 3 , 1.5 , 0 , goal , 1); // 主目标 3 副目标 1.5 附伤  物理 
			}
			else if (b->buff.id == 1083) 
			{
				i[3] += 15 ; // 回复15点能量 
				unit_hp_recover (a , b->buff.shenfen , tiqucanshu (a , b->buff.shenfen , 0) * 0.25); // 回复25%攻击力血量 
				if (i[1]&& i[2] == c->source_damage) // 拥有强化追加攻击 并且伤害来源为锁定目标
				{
					cause_damage_be_block ( c ); // 格挡 
					player_skills1_8_kanpozhan (a , & (a->play[ b->buff.shenfen ]) , & (a->play[ b->buff.shenfen ].skills[b->buff.skills])); // 强化反击 
				}
				else 
				{
					diffuse_cause_damage_3 (a , b->buff.shenfen , b->buff.skills , 4 , 2 , 0 , goal , 1); // 主目标 4 副目标 2 附伤  物理 
				}
			}
			else cuowu(b->buff.id);
		}
    }
	b->next->hanshu (a , b->next , c);
}
static void playskills1_8_addsk (struct assemble *a , struct attribute *b , struct skills *c) { // 1_8_addsk
	play_skill_name ( c->id , c->skillsname ) ;
	add_buff_xitong(a, "受到直伤时触发追加攻击" , 0, -1, 6, 
	"struct skills", *c, "position", 500, "zhengfu", 1,
	"hanshu_buff", player_skills1_8_be, "check", 0, "assemble", "be");
}
void playskills1_8_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = playskills_NULL;
	c->id = 1081; 
	playskills1_8_addsk (a , b , c) ;
}
void player_skills1_8_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第8个_等级2
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	unit_hp_recover(a , b->shenfen , tiqucanshu (a , b->shenfen , 0) * 0.25 ); // 回复25%攻击力血量 
    diffuse_cause_damage_3 (a , b->shenfen , c->position , 3 , 1.5 , 1 , b->goal , 1); // 主目标 3 副目标 1.5 附伤  物理 
}
void playskills1_8_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_8_2;
	c->id = 1082; 
	playskills1_8_addsk (a , b , c) ;
}
void player_skills1_8_begin (struct assemble *a , struct attribute_huihe *b) { // 1_8_3 回合内判定 	//position 5000
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if (i[1]&& kongzhipandaun (a , b->buff.shenfen) != -1) 
	{ // 仍存有强化追加攻击 
		if ( a->play[ i[2]].die ) // 目标死亡随机切换目标 
		{ 
			int goal = rand_tiqu_mubiao (a); 
			if (goal) i[2] = goal ; // 全都没了那还是虚空索敌吧 
		}
		unit_hp_recover (a , b->buff.shenfen , tiqucanshu (a , b->buff.shenfen , 0) * 0.25); // 回复25%攻击力血量 
		player_skills1_8_kanpozhan (a , & (a->play[ b->buff.shenfen ]) , & (a->play[ b->buff.shenfen ].skills[b->buff.skills])); // 强化反击 
	}
	i[0] = 0 ; // 进入回合内 
	i[4] = 0 ; // 层数清0 
	i[5] = 0 ; // 增伤清0 
	b->next->hanshu (a , b->next);
}
void player_skills1_8_end (struct assemble *a , struct attribute_huihe *b) { // 1_8_3 回合外判定    	//position = 1000
	a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[0] = 1 ; // 进入回合外 
	b->next->hanshu (a , b->next);
}
void player_skills1_8_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 1_8 攻击力增加 
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if (i[4] > 0) // 有消耗能量 
	{
		if(i[4] > 120) c->magnification_ride += 1.2 + 0.005 * i[4]; // 层数来源于技能参数 
		else c->magnification_ride += 0.01 * i[4];
	}
	b->next->hanshu (a , b->next , c); 
}
void player_skills1_8_3_add_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 回合外增伤 回能  position = 6000
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if (i[0]) 
	{
		i[3] += 5 ; // 回合外玩家造成任意伤害时，回复5点能量 
		if (i[5]) c->add_damage += 0.005 * i[4]; // 增伤层数来源于技能参数 
	}
	b->next->hanshu (a , b->next , c);
}
void player_skills1_8_3_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 进入格挡期间75%减伤 position = 1000
	if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[1]) c->reduce_damage *= 0.25 ; // 格挡期间75%减伤
	b->next->hanshu (a , b->next , c);
}
void player_skills1_8_3_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // 格挡期间不能被添加控制 position = 1000
	if ( beaddbuff_kongzhi_success ( c ) ) c->success = 0 ; 
	if ( b->next != NULL ) b->next->hanshu (a , b->next , c);
}
void player_skills1_8_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第8个_等级3
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if (! check_goal (a , b->goal , b->shenfen)) return; // 检测选择目标是否正确
	if ( ! c->inti[1] && c->inti[3] >= 120 ) 
	{
		c->inti[1] = 1 ;   // 记录持有反击 
		c->inti[2] = b->goal ; // 记录目标 
		if(c->inti[3] > 240)
		{
			c->inti[4] = 240 ; // 记录消耗能量 
			c->inti[3] -= 240 ; // 扣能量 
		}
		else
		{
			c->inti[4] = c->inti[3];
			c->inti[3] = 0 ;
		}
		unit_hp_recover(a , b->shenfen , tiqucanshu (a , b->shenfen , 0) * (0.25 + c->inti[4] * 0.01)); // 回复血量 
		print_all ("@s进入格挡\n",b->name);
	}
	else
	{
		unit_hp_recover (a , b->shenfen , tiqucanshu (a , b->shenfen , 0) * 0.25); // 回复25%攻击力血量 
	}
    diffuse_cause_damage_3 (a , b->shenfen , c->position , 5 , 2.5 , 1 , b->goal , 1); // 主目标 5 副目标 2.5 附伤  物理 
    c->inti[3] += 30 ; // 每次释放技能拿30能量 
}
void player_skills1_8_3_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_8_3展示  
	if(c->inti[3] < 120) print_all ("能量: (@d / 120)" , c->inti[3]); 
	else if(c->inti[3] < 240) print_all ("能量: (@d / 240)" , c->inti[3]); 
	else print_all ("能量: (@d > 240)" , c->inti[3]); 
}
void playskills1_8_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_8_3;
	c->id = 1083; 
//	play_skill_name ( c->id , c->skillsname ) ;
	c->showskills = player_skills1_8_3_showskills ;
	c->inti[0] = 1 ;   // 1 表示处于回合外，默认1 
	c->inti[1] = 1 ;   // 是否拥有强化追击 
	c->inti[2] = enemy_hp_panding (a) ;   // 强化追击的锁定单位 
	c->inti[3] = 120 ; // 能量
	c->inti[4] = 120 ;   // 消耗能量 
	c->inti[5] = 0 ;   // 是否持有增伤 
	
	playskills1_8_addsk (a , b , c) ;
	
	add_buff_xitong(a, "勘破·斩的回合内判定" , 0, -1, 5, 
	"struct skills", *c, "position", 6000,
	"hanshu_buff", player_skills1_8_begin, "check", 0, "assemble", "begin"); // 回合内判定
	
	add_buff_xitong(a, "勘破·斩的回合外判定" , 0, -1, 5, 
	"struct skills", *c, "position", 1000,
	"hanshu_buff", player_skills1_8_end, "check", 0, "assemble", "end");  // 回合外判定 
	
	add_buff_xitong(a, "勘破·斩攻击力提升" , 0, -1, 6, 
	"struct skills", *c, "position", 500, "zhengfu", 1,
	"hanshu_buff", player_skills1_8_parametersum, "check", 0, "assemble", "parametersum[0]");
	
//	struct parametersum *p3 = (struct parametersum *) malloc (sizeof (struct parametersum));
//	add_buff (& (p3->buff) , -1 , b->shenfen , 1 , 0 , b->shenfen , c->id , 500 , c->position);
//	p3->hanshu = player_skills1_8_parametersum; 
//	hanshu_parametersum (xunzhao_parametersum (& (b->parametersum[0]) , c->id , p3->buff.position , NULL) , p3);
//	strcpy (p3->buff.name , "勘破·斩攻击力提升");
	
	add_buff_xitong(a, "回合外增伤及回能" , 0, -1, 6, 
	"struct skills", *c, "position", 5000, "zhengfu", 1,
	"hanshu_buff", player_skills1_8_3_add_damage, "check", 0, "assemble", "cause");
	
	add_buff_xitong(a, "进入格挡期间75%减伤" , 0, -1, 6, 
	"struct skills", *c, "position", 1000, "zhengfu", 1,
	"hanshu_buff", player_skills1_8_3_be, "check", 0, "assemble", "be");
	
	add_buff_xitong(a, "进入格挡期间免疫控制" , 0, -1, 6, 
	"struct skills", *c, "position", 1000, "zhengfu", 1,
	"hanshu_buff", player_skills1_8_3_beaddbuff, "check", 0, "assemble", "beaddbuff");
}

static int player_skills1_9_chooseskills_buff (struct assemble *a , struct attribute *b , struct skills *c) { // 1_9返回选择技能目标 
	open_new_line ( -1 ) ; // 若打印指针不在开头，则换行 
	int i_length[5] = { 0 } , i_width[5] = { 0 } , i_succes[5] = { 0 } , weiji = -2 ;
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
		for ( int j = 0 ; j < a->play[ b->shenfen ].skillsmax ; j ++ ) if ( j != c->position )
		{
			i_length[ j ] = length_now ;
			i_width[ j ] = width_now ;
			if ( a->play[ b->shenfen ].skills[ j ].cd > 0 ) // cd中 
			{
				print_all("    @d: @s (冷却中 @d)\n", j + 1 , a->play[ b->shenfen ].skills[ j ].skillsname ,  a->play[ b->shenfen ].skills[ j ].cd);
			}
			else
			{
				print_all("    @d: @s\n", j + 1 , a->play[ b->shenfen ].skills[ j ].skillsname);
			}
			if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
			{
				produce_big_broder_1 ();
				shibai = 1 ;
				break ;
			}
		}
		if ( shibai ) continue ;
		print_all("选择一个技能(通过ws上下移动)，输入换行进行确定\n");
		if ( length_now < i1 ) // 检测到下一页 
		{
			produce_big_broder_1 ();
		}
		else break ;
	}
	int now = 0 ;
	if ( !c->position ) if ( b->skillsmax == 1 ) cuowu(1);
	else now = 1 ;
	while (1) 
	{
		char charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
		if ( charp1 == 'w' ) // 往上 
		{
			for ( int i = now - 1 ; i >= 0 ; i -- ) 
			if ( i != c->position ) 
			{
				now = i ;
				break ;
			} 
		}
		else if ( charp1 == 's' ) // 往下 
		{
			for ( int i = now + 1 ; i < b->skillsmax ; i ++ ) 
			if ( i != c->position ) 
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
void player_skills1_9_zhuijiagongji ( struct assemble *a , struct attribute *b , struct skills *c , int storey , int *goal) { // 1_9_3的追加攻击 
	int *i = c->inti ; 
	i[1] += storey ; 
	if ( i[1] < 8 ) return ; // 每次触发追加攻击时 检测是否需要更换目标 
	if (kongzhipandaun (a , b->shenfen) == -1) return ; // 控制时不能进行追加攻击 
	while ( i[1] >= 8 ) // 层数达到8层 追加攻击敌方全体 
	{
		i[1] -= 8 ;
		if ( i[2] < 10 ) i[2] ++ ; // 无视防御层数 最多10层 
		if ( i[3] > 0 )  // 强化追加攻击
		{
			print_all ("自讨苦吃？\n");
			i[3] -- ;
			if ( i[4] > a->huihe ) // 无cdbuff 
			{
				for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
				{
					add_buff_xitong(a, "20%易伤" , 15, 2, 4, "struct skills", *c, "shenfen", j, "storeymax", 2, "floati", 1, 0.2);
				}
			}
			if ( c->inti[5] > a->huihe ) // 有cdbuff 
			{
				for ( int x = 0 ; x < b->skillsmax ; x ++ )
					if (b->skills[ x ].cd) b->skills[ x ].cd -- , i[1] ++ ;
			}
			else c->cd -- ; // 减cd
			for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			{
				struct cause_damage_transfer e; 
				if ( add_cause_damage (a , & e , tiqucanshu (a ,  b->shenfen , 0) * 3 , 1 , 1 , b->shenfen , j , c->position , 1 , 0 ) ) // 300%攻击力物理直伤
				{
					e.defense *= 1 - i[2] * 0.1 ;  // 无视防御层数
					b->cause.hanshu (a , & (b->cause) , & e);
				}
			}
			for ( int j = 0 ; j < ( i[2] - 1 ) / 2 + 1 ; j ++ ) // 弹射附伤 
			{
				int p = rand_tiqu_mubiao (a) ;
				if ( ! p ) break ;
				struct cause_damage_transfer e; 
				if ( add_cause_damage (a , & e , tiqucanshu (a ,  b->shenfen , 0) * ( 1 + 0.1 * i[2]) , 1 , 0 , b->shenfen , p , c->position , 1 , 0 ) ) // %攻击力物理附伤
				{
					if ( e.defense > 0 ) e.defense *= 1 - i[2] * 0.1 ;  // 无视防御层数
					b->cause.hanshu (a , & (b->cause) , & e);
				}
			}
		}
		else // 普通追加攻击 
		{ 
			if (rand() % 2) print_all ("不守规矩\n");
			else print_all ("教育时间\n");
			for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
			{
				struct cause_damage_transfer e; 
				if ( add_cause_damage (a , & e , tiqucanshu (a ,  b->shenfen , 0) * 2 , 1 , 1 , b->shenfen , j , c->position , 1 , 0 ) )  // 200%攻击力物理直伤
				{
					if ( e.defense > 0 ) e.defense *= 1 - i[2] * 0.1 ;  // 无视防御层数
					b->cause.hanshu (a , & (b->cause) , & e);
				}
			}
		} 
	}
	ifdie_rand_mubiao ( a , goal ) ;
}
void player_skills1_9_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第9个_等级1
	c->inti[0] = player_skills1_9_chooseskills_buff ( a , b , c ) ; // 该技能选择的技能
	c->cd = 3 ;
}
void player_skills1_9_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 1_9 收债的选择技能 
	b->next->hanshu (a , b->next); // a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti
	int choose = a->play[b->buff.laiyuan].choose ;
	if (choose >= 0 && choose < a->play[b->buff.laiyuan].skillsmax && choose == a->play[b->buff.laiyuan].skills[b->buff.skills].inti[0]) 
	{ // 仅当选择正确时 
		if ( a->play[ b->buff.shenfen ].hp >= 0.05 ) 
			add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 3) * 0.04 , 1 , 0 , -1 , b->buff.shenfen , -1 , 4 , 0) ; // 流失自身4%血量 
		else if ( a->play[ b->buff.shenfen ].hp > 0.01 )
			add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 3) * ( a->play[ b->buff.shenfen ].hp - 0.01 ) , 1 , 0 , -1 , b->buff.shenfen , -1 , 4 , 0) ;
		add_buff_xitong(a, "收债的加攻" , 10, 1, 2, "buff", b->buff, "floati", 1, b->buff.floati[0]);
		add_buff_xitong(a, "收债的增伤" , 14, 1, 2, "buff", b->buff, "floati", 1, b->buff.floati[0]);
		if ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti[4] > a->huihe ) // 无cdbuff 
		player_skills1_9_zhuijiagongji (a, &(a->play[b->buff.laiyuan]), &(a->play[b->buff.laiyuan].skills[b->buff.skills]), 2, & a->play[b->buff.laiyuan].goal);
	}
}
void player_skills1_9_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 选择的技能造成直伤时增加层数
	int *i = a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti ; 
	if (c->type_direct_damage == 1 && i[0] == c->skills) 
	{ 
		if ( b->buff.id == 1093 ) 
player_skills1_9_zhuijiagongji (a, & ( a->play[ b->buff.laiyuan ]), & ( a->play[ b->buff.laiyuan ].skills[ b->buff.skills ]), 1 , & c->source_damage );
		else if ( b->buff.id == 1092 ) 
		{
			i[1] ++; // 造成直伤就加一层
			while ( i[1] >= 8 ) // 层数达到8层 追加攻击敌方全体 
			{
				i[1] -= 8 ;
				for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
				add_cause_damage_max (a , tiqucanshu (a , b->buff.laiyuan , 0) * 2 , 1 , 1 , b->buff.laiyuan , j , b->buff.skills , 1 , 0); // 200%攻击力物理直伤
			}
			if ( c->source_damage > 0 && c->source_damage < 6 ) // 选择目标死亡时改变选择目标 
			{
				int goal = c->source_damage; 
				if ( a->play[ goal ].die ) 
				{ 
					goal = rand_tiqu_mubiao (a); // 目标死亡随机切换目标 
					if (!goal) goal = c->source_damage; // 全都没了那还是虚空索敌吧 
				}	
			}
		}
		else cuowu(1);
	}
	b->next->hanshu (a , b->next , c);
}	
void player_skills1_9_showskills (struct assemble *a , struct attribute *b , struct skills *c) {  // 技能 1_9展示  
	if(c->id != 1091)
	{
		print_13 ("当品层数: (@d / 8) ",c->inti[1]) ;
		if ( c->id == 1093 && (c->inti[3] > 0) ) print_13 ("强化追击次数：@d ", c->inti[3]);
	}
	if(c->inti[0] != -1) print_13 ("选择技能 @s ", b->skills[c->inti[0]].skillsname);
}
static void playskills1_9_addsk (struct assemble *a , struct attribute *b , struct skills *c) { // 1_9_addsk
	play_skill_name ( c->id , c->skillsname ) ;
	c->inti[0] = -1 ; // 该技能选择的技能，默认-1即不能触发加Buff 
	c->inti[1] = 0 ; // 触发追加攻击的层数 
	c->inti[2] = 0 ; // 当品层数 最多10层，初始0层
	c->inti[3] = 0 ; // 强化追加攻击层数 
	c->inti[4] = -1 ; // 无冷却的强化 
	c->inti[5] = -1 ; // 有冷却的强化 
	
	add_buff_xitong(a, "收债的选择技能" , 0, -1, 6, 
	"struct skills", *c, "position", 900, "floati", 1, 0.25 + 0.25 * (c->id == 1093),
	"hanshu_buff", player_skills1_9_attribute_huihe, "check", 0, "assemble", "chooseskills"); // floati[0] = 0.25; // 加攻增伤数值 
	
	if(c->id != 1091)
	{
		add_buff_xitong(a, "选择的技能造成直伤时增加层数" , 0, -1, 5, 
		"struct skills", *c, "position", 2000, "hanshu_buff", player_skills1_9_cause_damage, "check", 0, "assemble", "cause");
	}
	c->showskills = player_skills1_9_showskills ;
}
void playskills1_9_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_9_1;
	c->id = 1091; 
	playskills1_9_addsk (a , b , c);
}
void player_skills1_9_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第9个_等级2
	c->inti[0] = player_skills1_9_chooseskills_buff ( a , b , c ) ; // 该技能选择的技能
	c->cd = 3 ;
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//	a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
}
void playskills1_9_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_9_2;
	c->id = 1092; 
	playskills1_9_addsk (a , b , c);
}
void player_skills1_9_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第9个_等级3
	c->inti[0] = player_skills1_9_chooseskills_buff ( a , b , c ) ; // 该技能选择的技能
	add_buff_xitong(a, "收债的加攻" , 10, 1, 2, "struct skills", *c, "floati", 1, 0.5);
	add_buff_xitong(a, "收债的增伤" , 14, 1, 2, "struct skills", *c, "floati", 1, 0.5);
	c->cd = 3 ;
	if ( b->skills[ c->inti[0]].cd ) 
	{ // 处于cd 
		c->inti[5] = a->huihe + 3 ; // 加buff回合 
		int sum = ( b->skills[ c->inti[0]].cd - 1 ) / 4 + 1 ; // 至少减少1cd 
		b->skills[ c->inti[0]].cd -= sum ;
		if ( sum > 8 ) sum = 8 ;
		if ( sum / 4 ) c->inti[3] += sum / 4 ; // 加强化追击 
		player_skills1_9_zhuijiagongji (a, b , c , sum * 2 , &b->goal);
	}
	else 
	{ // 不处于cd 
		c->inti[4] = a->huihe + 3 ; // 加buff回合 
		c->inti[3] += 2 ; // 加强化追击 
	}
	if ( c->inti[3] > 2 ) c->inti[3] = 2 ;
	for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1)  // 检测选择目标是否正确
	{
		c->inti[1] ++ ;
		struct cause_damage_transfer e; 
		if ( add_cause_damage (a , & e , tiqucanshu (a ,  b->shenfen , 0) * 3 , 1 , 1 , b->shenfen , j , c->position , 1 , 0 ) ) // 300%攻击力物理直伤
		{
			if ( e.defense > 0 ) e.defense *= 1 - c->inti[2] * 0.1 ;  // 无视防御层数
			b->cause.hanshu (a , & (b->cause) , & e);
		}
	}
	player_skills1_9_zhuijiagongji (a, b , c , 0 , &b->goal);
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//	a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
}
void playskills1_9_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 	
	c->hanshu = player_skills1_9_3;
	c->id = 1093; 
	playskills1_9_addsk (a , b , c);
}

void player_skills1_10_1 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第10个_等级1
	add_buff_xitong(a, "50%加攻" , 10, 2, 2, "struct skills", *c, "floati", 1, 0.5);
	add_buff_xitong(a, "50%增伤" , 14, 2, 2, "struct skills", *c, "floati", 1, 0.5);
	c->cd = 2 ;
}
void playskills1_10_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_10_1;
	c->id = 1101; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills1_10_2 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第10个_等级2
	print_all("@s 清除自身所有负面效果\n" , b->name);
	clear_all_debuff ( a , b->shenfen , -1 ) ;
	c->cd = 2 ;
	add_buff_xitong(a, "50%增伤" , 14, 2, 2, "struct skills", *c, "floati", 1, 0.5);
	add_buff_xitong(a, "50%加攻" , 10, 2, 2, "struct skills", *c, "floati", 1, 0.5);
	add_buff_xitong(a, "50%防御力增加" , 11, 2, 2, "struct skills", *c, "floati", 1, 0.5);
	add_buff_xitong(a, "50%法抗增加" , 12, 2, 2, "struct skills", *c, "floati", 1, 0.5);
	if( b->hp >= 0.5 ) add_buff_xitong(a, "30%生命上限增加" , 13, 2, 2, "struct skills", *c, "floati", 1, 0.3);
	else 
	{
		print_all("@s 获得生命值上限30%护盾\n" , b->name);
		add_buff_xitong(a, "切换弹夹的护盾" , 22, 3, 3, "struct skills", *c, "qingchu", 0, "floati", 1, 0.3);
	}
}
void playskills1_10_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_10_2;
	c->id = 1102; 
	play_skill_name ( c->id , c->skillsname ) ;
}
void player_skills1_10_3 (struct assemble *a , struct attribute *b , struct skills *c) { // skills1级技能_第10个_等级3
	print_all("@s 清除自身所有负面效果\n" , b->name);
	clear_all_debuff ( a , b->shenfen , -1 ) ;
	c->cd = 2 ;
	add_buff_xitong(a, "50%增伤" , 14, 2, 3, "struct skills", *c, "storeymax", 2, "floati", 1, 0.5);
	add_buff_xitong(a, "50%加攻" , 10, 2, 3, "struct skills", *c, "storeymax", 2, "floati", 1, 0.5);
	add_buff_xitong(a, "50%防御力增加" , 11, 2, 3, "struct skills", *c, "storeymax", 2, "floati", 1, 0.5);
	add_buff_xitong(a, "50%法抗增加" , 12, 2, 3, "struct skills", *c, "storeymax", 2, "floati", 1, 0.5);
	if( b->hp >= 0.5 ) add_buff_xitong(a, "30%生命上限增加" , 13, 2, 3, "struct skills", *c, "storeymax", 2, "floati", 1, 0.3);
	else 
	{
		print_all("@s 获得生命值上限30%护盾\n" , b->name);
		add_buff_xitong(a, "切换弹夹的护盾" , 22, 3, 3, "struct skills", *c, "qingchu", 0, "floati", 1, 0.3);
	}
	if ( b->hp > 0 )
	{ // 我就抄啦，咋地啦 
		int x = time_all_debuff (a , b->shenfen , 1 , time_all_debuff_minus);
//		if ( x ) 
		unit_hpmax_percentage(a , b->shenfen , x * 0.1); // 每延长一个，回10%血  
		print_all("@s 正面buff延长一回合\n" , b->name);
	}
	b->choosegoal.hanshu (a , & (b->choosegoal)); // 选择目标 
	if ( check_goal (a , b->goal , b->shenfen))  // 检测选择目标是否正确
	{
		int x = time_all_debuff (a , b->goal , -1 , time_all_debuff_minus);
		if ( x )
		{
			add_buff_xitong(a, "切换弹夹的易伤" , 15, 3, 4, 
			"struct skills", *c, "shenfen" ,b->goal , "floati", 1, 0.1 * x, "hanshu_success", add_buff_success_copy_floati0); // 有进行比较赋值 	
		}
		print_all("@s 负面buff被延长一回合\n" , a->play[b->goal].name);
	}
	print_all ("@s进入额外回合\n",b->name);
	b->additional.hanshu(a, &(b->additional)); // 进入额外回合 
//	a->play[ b->shenfen ].additional.hanshu (a , & (a->play[ b->shenfen ].additional)); // 进入额外回合 
}
void playskills1_10_3 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = player_skills1_10_3;
//	strcpy (c->skillsname , "切换弹夹");
	c->id = 1103; 
	play_skill_name ( c->id , c->skillsname ) ;
}

void playskills1_11_1 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
	c->hanshu = playskills_NULL;
	c->id = 1111; 
	play_skill_name ( c->id , c->skillsname ) ;
	
	add_buff_xitong(a, "小四的加防" , 11, -1, 4, 
	"struct skills", *c, "qingchu", 0, "floati0", 0.5, "check", 0);
	
	add_buff_xitong(a, "小四的加抗" , 12, -1, 4, 
	"struct skills", *c, "qingchu", 0, "floati0", 0.5, "check", 0);
}

//void player_skills2_6_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 造成直伤回复50%伤害量血量 position = 2000
//	b->next->hanshu (a , b->next , c);
//	if(b == NULL) return;
//	if (c->type_direct_damage && c->sum > 0) unit_hp_recover (a , b->buff.shenfen , c->sum * 0.5 );
//}
//void playskills1_11_2 (struct assemble *a , struct attribute *b , struct skills *c) { // 添加 
//	c->hanshu = playskills_NULL;
//	c->id = 1112; 
//	play_skill_name ( c->id , c->skillsname ) ;
//	
//	add_buff_xitong(a, "小四的加防" , 11, -1, 4, 
//	"struct skills", *c, "qingchu", 0, "floati0", float(1), "check", 0);
//	
//	add_buff_xitong(a, "小四的加抗" , 12, -1, 4, 
//	"struct skills", *c, "qingchu", 0, "floati0", float(1), "check", 0);
//	
//	add_buff_xitong(a, "造成直伤回复50%伤害量" , 0, -1, , 
//	"struct skills", *c, "zhengfu", 1, "position", 2000, "hanshu_buff", player_skills2_6_cause, "assemble", "cause", "check", 0);
//}




void exchange_skill_1(int choose_ch, int p_lv, int now){
	void (* p_playskills) (struct assemble *a , struct attribute *b , struct skills *c);
	switch ( choose_ch )
		{
	    	case 1: 
				if ( p_lv == 1 ) p_playskills = playskills1_1_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_1_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_1_3 ;
				break; 
	    	case 2: 
				if ( p_lv == 1 ) p_playskills = playskills1_2_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_2_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_2_3 ;
				break; 
	    	case 3: 
				if ( p_lv == 1 ) p_playskills = playskills1_3_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_3_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_3_3 ;
				break; 
	    	case 4: 
				if ( p_lv == 1 ) p_playskills = playskills1_4_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_4_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_4_3 ;
				break; 
	    	case 5: 
				if ( p_lv == 1 ) p_playskills = playskills1_5_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_5_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_5_3 ;
				break; 
	    	case 6: 
				if ( p_lv == 1 ) p_playskills = playskills1_6_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_6_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_6_3 ;
				break; 
	    	case 7: 
				if ( p_lv == 1 ) p_playskills = playskills1_7_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_7_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_7_3 ;
				break; 
	    	case 8: 
				if ( p_lv == 1 ) p_playskills = playskills1_8_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_8_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_8_3 ;
				break; 
	    	case 9: 
				if ( p_lv == 1 ) p_playskills = playskills1_9_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_9_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_9_3 ;
				break; 
	    	case 10: 
				if ( p_lv == 1 ) p_playskills = playskills1_10_1 ;
				else if ( p_lv == 2 ) p_playskills = playskills1_10_2 ;
				else if ( p_lv == 3 ) p_playskills = playskills1_10_3 ;
				break; 
		}
	playskills[ now ] = p_playskills ;
}
//-------------------------------------------- 回收站 --------------------------------------------------- 
/*

//	print_all("选择一个技能\n");
//	for ( int j = 0 ; j < b->skillsmax ; j ++ ) if ( j != c->position ) 
//		if ( b->skills[ j ].cd )
//			print_all("@d: @s (冷却中)\n", j + 1 , b->skills[ j ].skillsname);
//		else 
//			print_all("@d: @s\n", j + 1 , b->skills[ j ].skillsname);
//	int i ;
//	while(1)
//	{
//		i = getch() - 1 - 48 ;
//		if ( i >= 0 && i < b->skillsmax && i != c->position ) break ;
//		else print_all("请输入正确数字\n");
//	}
//	i = now ;
*/
