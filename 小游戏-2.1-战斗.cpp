// 简化战斗代码所创建的函数  分为通用系统函数和 简化代码所用的函数工具 




int add_cause_damage (struct assemble *a , struct cause_damage_transfer *p , float value , float beilv , int direct , int laiyuan , int goal , int skills , int type , int dot ) { // 造成伤害 
	if (! check_goal (a , goal , laiyuan)) return 0;
	p->number = value;             //伤害数值   a1- 
	p->magnification = beilv;      //倍率  攻击的最终乘区可以在这里算   a2-
	if (type == 1) p->defense = tiqucanshu (a , goal , 1);
	else p->defense = 0;             //防御 e.defense = tiqucanshu (a , i , 1); // 手动输入防御 
	if (type == 2) p->fakang = tiqucanshu (a , goal , 2);
	else p->fakang = 0;              //法抗 e.fakang = tiqucanshu (a , i , 2); // 手动输入法抗 
	p->type_direct_damage = direct; //1.直伤，0.附伤，   a3-
	p->source_damage = laiyuan;      //伤害来源 (为-1时表示伤害无来源)   a4-
	p->target_damage = goal;      //伤害目标   a5-
	p->skills = skills;             //伤害来源的哪个技能 (为-1时表示不属于哪个技能)   a6-
	p->type_damage = type;        //1.物理，2.法术，3.真伤 4.流失   a7-
	p->dot = dot;                //是1时为dot
	p->add_damage = 1;         //增伤 
	p->beadd_damage = 1;       //易伤 
	p->reduce_damage = 1;      //减伤 
	p->sum = 0; 
	p->dead = 0;
	return 1; 
}
void add_cause_damage_max (struct assemble *a , float value , float beilv , int direct , int laiyuan , int goal , int skills , int type , int dot) { // 造成伤害 
	if (! check_goal (a , goal , laiyuan)) return;
	struct cause_damage_transfer p; 
	p.number = value;             //伤害数值   a1- 
	p.magnification = beilv;      //倍率  攻击的最终乘区可以在这里算   a2-
	if (type == 1) p.defense = tiqucanshu (a , goal , 1);
	else p.defense = 0;             //防御 e.defense = tiqucanshu (a , i , 1); // 手动输入防御 
	if (type == 2) p.fakang = tiqucanshu (a , goal , 2);
	else p.fakang = 0;              //法抗 e.fakang = tiqucanshu (a , i , 2); // 手动输入法抗 
	p.type_direct_damage = direct; //1.直伤，0.附伤，   a3-
	p.source_damage = laiyuan;      //伤害来源 (为-1时表示伤害无来源)   a4-
	p.target_damage = goal;      //伤害目标   a5-
	p.skills = skills;             //伤害来源的哪个技能 (为-1时表示不属于哪个技能)   a6-
	p.type_damage = type;        //1.物理，2.法术，3.真伤 4.流失   a7-
	p.dot = dot;                //是1时为dot
	p.add_damage = 1;         //增伤 
	p.beadd_damage = 1;       //易伤 
	p.reduce_damage = 1;      //减伤 
	p.sum = 0; 
	p.dead = 0;
//if(skills == 2) 
//{
//	print_all("@d\n",direct);
//	getch();
//}
	if (laiyuan >= 0 && laiyuan < 6) a->play[ laiyuan ].cause.hanshu (a , & (a->play[ laiyuan ].cause) , & p); 
	else a->play[ goal ].be.hanshu (a , & (a->play[ goal ].be) , & p);
}

void add_bedamage (struct assemble *a , int goal , struct bedamage_transfer *p , float value , int leixing , float magnification_ride , float magnification_add) { // 添加损伤参数 
//add_bedamage ( a , goal , struct bedamage_transfer *p , float value , int leixing , float magnification_ride , float magnification_add)
	struct bedamage_transfer b;
	if (p == NULL) p = &b; // p用来返回baofa, yichu 
	if(leixing < 0 || leixing > 4) cuowu(10004);
	p->value = value; //基础数值 b
	p->leixing = leixing; // 0,神经 1,侵蚀 2,灼燃 3,撕裂 4,凋亡 
	p->magnification_ride = 1 + magnification_ride;  // 乘算 c （初始为1）
	p->magnification_add = magnification_add;   // 加算 d  （用的少）
	a->play[ goal ].bedamage.hanshu (a , & (a->play[ goal ].bedamage) , p);
}
void bedamage_hanshu_xitong (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 简化添加损伤buff的系统函数
//  // 0,神经 1,侵蚀 2,灼燃 3,撕裂 4,凋亡 
	if(b->buff.inti[1] & (0x01 << c->leixing)) // 新增可以针对增加的特性 b->buff.inti[1] 默认为 0001 1111 = 0x1e   
	{
		if (b->buff.inti[0] == 1) c->magnification_ride += b->buff.floati[0] * b->buff.storey; // 1 : 乘算 (记得把层数乘上) 
		else if (b->buff.inti[0] == 2) c->magnification_ride *= 1 + b->buff.floati[0] * b->buff.storey;
		else if (b->buff.inti[0] == 3) c->magnification_ride *= b->buff.floati[0] * b->buff.storey;
		else if (b->buff.inti[0] == 4) c->magnification_ride *= 1 - b->buff.floati[0] * b->buff.storey;
		else c->magnification_add += b->buff.floati[0] * b->buff.storey; // 0 : 加算  
//		
//		if (b->buff.inti[0]) c->magnification_ride += b->buff.floati[0] * b->buff.storey; // 1 : 乘算 (记得把层数乘上) 
//		else c->magnification_add += b->buff.floati[0] * b->buff.storey; // 0 : 加算  
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c); // 根据 inti[0]来根据将 float[0]加在哪个参数 
}
int bedamage_cd (struct assemble *a , int goal , int *i , int *sum_i ) { // 返回一个未冷却的损伤类型，i为未冷却的数组，sum为除侵蚀外未冷却的个数 
	int i2[4] = { 0 } , sum = 0 ; // 统计没冷却的以及个数
	int success = 0 ;
	for ( int i1 = 0 ; i1 < 5 ; i1 ++ ) if ( i1 != 1 ) // 没有侵蚀冷却 
	{
		xunzhao_list (& (a->play[ goal ].list) , -10 - i1 , 0 , &success) ;
		if ( !success )  // 和提取随机目标一个统计原理 
		{
			if ( i != NULL ) i[ i1 ] = 1 ;
			i2[ sum ] = i1 , sum ++ ;
		}
	}
	if ( sum_i != NULL ) *sum_i = sum ;
	if ( !sum ) return 1 ; // 4种损伤
	else return i2[ rand() % sum ]; 
}
int bedamage_value_max (struct assemble *a , int goal , int *sum_i ) { // 返回当前一个损伤量最高,不返回处于冷却的,有相同时随机返回
//  sunshang_sum = 5 // 代表5种损伤 
	float p[sunshang_sum];
	int i1[ sunshang_sum];
	for ( int i = 0; i<sunshang_sum ; i++ ) i1[i] = i; // 赋值0到 sunshang_sum - 1
//	for(int i = 0 ; i < 5 ; i ++) p[i] = a->play[goal].bedamage_parametersum[i];
	memcpy ( p , a->play[goal].bedamage_parametersum , sizeof ( p ) ); // 复制到p 
	Quicksort_float(p, i1, 0, sunshang_sum - 1);
	int sum = 1 ;
	if ( p[ i1[0]] == 0 ) // 最高位为0 ，虽然大概率是初始还未造成损伤，但是不排除有处于冷却的存在 
	{
		int success ;
		for ( int i = 0 ; i < sunshang_sum ; i ++ ) if ( i != 1 )
		{
			xunzhao_list (& (a->play[ goal ].list) , -10 - i , 0 , &success) ;
			if ( success ) p[ i1[ i ]] = -1 ;
			else sum ++ ;
		}
		Quicksort_float(p, i1, 0, sunshang_sum - 1);
	}
	else
	{
		for ( int i = 1 ; i < sunshang_sum ; i ++ ) 
			if ( p[ i1[ i - 1 ]] == p[ i1[ i ]]) sum ++ ;
				else break;
	}
	if ( sum_i != NULL ) for ( int i = 0 ; i < sunshang_sum ; i ++ ) sum_i[ i ] = i1[ i ];
	return i1[ rand() % sum ];
}

void add_buff (struct buff *p , int time , int shenfen , int zhengfu , int qingchu , int laiyuan , int id , int position , int skills) { //简化buff函数参数添加 
	p->time = time; 
	p->shenfen = shenfen;
	p->zhengfu = zhengfu; //-1表示负面Buff 0表示中性 1表示正面
	p->qingchu = qingchu; // 0表示不能清除 
	p->laiyuan = laiyuan; //来源表示buff谁加单位的位置，例如0表示玩家 ,-1表示系统
	p->id = id; 
	p->position = position; 
	p->storey = 1; 
	p->skills = skills ; 
	p->name[0] = '\0';
	p->mark = 0;
	p->hanshu = buff_time_settlement_xitong; // 默认持续时间buff 
}
int add_buff_success (struct assemble *a , struct buff *p , int time , int shenfen , int zhengfu , int qingchu , int laiyuan , int id , int position , int leixing , int skills) {
	add_buff (p , time , shenfen , zhengfu , qingchu , laiyuan , id , position , skills);
	struct beaddbuff_transfer p1;
	p1.buff = *p;
	p1.leixing = leixing;
	a->play[ shenfen ].beaddbuff.hanshu (a , & (a->play[ shenfen ].beaddbuff) , & p1); 
	return p1.success; 
}
int add_buff_success_storey (struct assemble *a , struct buff *p ,int time,int shenfen,int zhengfu,int qingchu,int laiyuan,int id,int position,int leixing,int skills,int storey) {
	add_buff (p , time , shenfen , zhengfu , qingchu , laiyuan , id , position , skills);
	p->storey = storey;
	struct beaddbuff_transfer p1;
	p1.buff = *p;
	p1.leixing = leixing;
//	p1.sunshang = sunshang; 
	a->play[ shenfen ].beaddbuff.hanshu (a , & (a->play[ shenfen ].beaddbuff) , & p1); 
	return p1.success; 
}

int diffuse_tiqu_mubiao (struct assemble *a , int goal , int i) { // 扩撒目标提取 返回0表示找不到 玩家专用 
	if (i >= 0) 
	{
	    if (goal < 1) return 0; // 左边溢出 
		while (goal + 1 < 6) // 向右寻找
		{  
			goal ++;
			if (a->play[ goal ].die != 1) return goal;
		}
	}
	else 
	{
    	if (goal > 5) return 0; // 右边溢出 
		while (goal - 1 > 0) // 向左寻找 
		{ 
			goal --;
			if (a->play[ goal ].die != 1) return goal;
		}
	}
	return 0; 
} 
void diffuse_cause_damage_3 (struct assemble *a , int shenfen , int position , float value1 , float value2 , int direct , int goal , int type) { // 对目标打三 玩家专用 
	if (! check_goal (a , goal , shenfen)) return; // 检测选择目标是否正确
	struct cause_damage_transfer e; 
	float value = tiqucanshu (a , shenfen , 0); // 100%攻击力
	for (int diffuse = goal - 1; diffuse <= goal + 1; diffuse ++)  // 打三
	{ 
		int j = diffuse;  
		if ((j == goal) || (j = diffuse_tiqu_mubiao (a , goal , diffuse - goal))) 
		{
			add_cause_damage (a , & e , value * value2  , 1 , direct , shenfen , j , position , type , 0 );
	//		add_cause_damage (& e , value * value2 , 1 , direct , shenfen , j , position , type); 
			if (j == goal) e.number = value * value1; // 主目标特殊倍率 
	//		if (type == 1) e.defense = tiqucanshu (a , j , 1); // 手动输入防御 
	//		else if (type == 2) e.defense = tiqucanshu (a , j , 2); // 手动输入法抗 
			 a->play[ shenfen ].cause.hanshu (a , & (a->play[ shenfen ].cause) , & e);
		} 
	}
}

int rand_tiqu_mubiao (struct assemble *a) { // 随机目标提取 返回0表示找不到 玩家专用 弹射 
    int sum = 0 , i[5]; // sum统计人头 i[]存储存活的位置 
    for (int j = 1; j < 6; j ++) if (a->play[ j ].die != 1) i[ sum ] = j , sum ++;
    if (!sum) return 0; // 表示没有目标可选 
    return i[ rand () % sum ]; // 返回活着的随机位置 
}
int ifdie_rand_mubiao (struct assemble *a , int *goal ) { // 检测目标如果死亡则将目标随机改变 
	if ( *goal < 0 || *goal > 5 || a->play[ *goal ].die ) // *goal 溢出范围 或 目标死亡 
	{
		int x = rand_tiqu_mubiao ( a ) ;
		if ( x ) 
		{
			*goal = x ;
			return 1;
		}
		return 0; // 表示没有目标可选 
	}
	return 1;
}

int clear_all_debuff (struct assemble *a , int i , int j) { // 清除一个单位所有指定buff，并返回清除个数 
	int x = 0 ; 
	if ( j != -1 && j != 1 ) cuowu(0);
	struct cause_damage *p1 = & (a->play[ i ].cause);  
	while (p1->next != NULL) 
	{
		p1 = p1->next; 
		if ( p1->buff.zhengfu == j && p1->buff.qingchu ) x ++ , clear_cause_damage (p1);   
	}
	p1 = & (a->play[ i ].be);
	while (p1->next != NULL) 
	{
		p1 = p1->next; 
		if ( p1->buff.zhengfu == j && p1->buff.qingchu ) x ++ , clear_cause_damage (p1);   
	}
	struct parametersum * p2 = & (a->play[ i ].treatment);  
	while (p2->next != NULL) 
	{
		p2 = p2->next; 
		if ( p2->buff.zhengfu == j && p2->buff.qingchu ) x ++ , clear_parametersum (p2);   
	}
	for (int a1 = 0; a1 < 4; a1 ++) 
	{
		p2 = & (a->play[ i ].parametersum[ a1 ]);  
		while (p2->next != NULL) 
		{
			p2 = p2->next; 
			if ( p2->buff.zhengfu == j && p2->buff.qingchu ) x ++ , clear_parametersum (p2);   
		}
	}
	struct beaddbuff *p3 = & (a->play[ i ].beaddbuff);  
	while (p3->next != NULL) 
	{
		p3 = p3->next; 
		if ( p3->buff.zhengfu == j && p3->buff.qingchu ) x ++ , clear_beaddbuff (p3);   
	}
	struct bedamage *p4 = & (a->play[ i ].bedamage);  
	while (p4->next != NULL) 
	{
		p4 = p4->next; 
		if ( p4->buff.zhengfu == j && p4->buff.qingchu ) x ++ , clear_bedamage (p4);   
	}
	struct attribute_huihe * p5 = & (a->play[ i ].DoT);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		if ( p5->buff.zhengfu == j && p5->buff.qingchu ) x ++ , clear_attribute_huihe (p5);   
	}
	p5 = & (a->play[ i ].begin);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		if ( p5->buff.zhengfu == j && p5->buff.qingchu ) x ++ , clear_attribute_huihe (p5);   
	}
	p5 = & (a->play[ i ].img);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		if ( p5->buff.zhengfu == j && p5->buff.qingchu ) x ++ , clear_attribute_huihe (p5);   
	}
	p5 = & (a->play[ i ].end);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		if ( p5->buff.zhengfu == j && p5->buff.qingchu ) x ++ , clear_attribute_huihe (p5);   
	}
	p5 = & (a->play[ i ].additional);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		if ( p5->buff.zhengfu == j && p5->buff.qingchu ) x ++ , clear_attribute_huihe (p5);   
	}
	p5 = & (a->play[ i ].chooseskills);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		if ( p5->buff.zhengfu == j && p5->buff.qingchu ) x ++ , clear_attribute_huihe (p5);   
	}
	p5 = & (a->play[ i ].choosegoal);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		if ( p5->buff.zhengfu == j && p5->buff.qingchu ) x ++ , clear_attribute_huihe (p5);   
	}
	struct control * p6 = & (a->play[ i ].control);  
	while (p6->next != NULL) 
	{
		p6 = p6->next; 
		if ( p6->buff.zhengfu == j && p6->buff.qingchu ) x ++ , clear_control (p6);   
	}
	struct list * p7 = & (a->play[ i ].list);  
	while (p7->next != NULL) 
	{
		p7 = p7->next; 
		if ( p5->buff.zhengfu == j && p5->buff.qingchu ) x ++ , clear_list (p7);   
	}
	return x ;
}
int time_all_debuff_minus ( struct buff *buff, int j ) { // buff_p->time ++ ;  对所有可清除的正面或负面buff延长一回合 
	if ( buff->zhengfu == j && buff->qingchu && buff->time > 0 ) 
	{
		buff->time++;
		return 1;
	}
	return 0;
	//buff->time++;
}
int time_all_debuff (struct assemble *a , int i , int j , int hanshu( struct buff *buff, int j ) ) { // 对一个单位所有指定buff进行操作，并返回操作个数 
	int x = 0 ;
	struct buff *buff_p; 
	if ( j != -1 && j != 1 ) cuowu(0);
	struct cause_damage *p1 = & (a->play[ i ].cause);  
	while (p1->next != NULL) 
	{
		p1 = p1->next; 
		buff_p = &p1->buff;
		x += hanshu ( buff_p, j ) ;
	}
	p1 = & (a->play[ i ].be);
	while (p1->next != NULL) 
	{
		p1 = p1->next; 
		buff_p = &p1->buff;
		x += hanshu ( buff_p, j ) ;
	}
	struct parametersum * p2 = & (a->play[ i ].treatment);  
	while (p2->next != NULL) 
	{
		p2 = p2->next; 
		buff_p = &p2->buff;
		x += hanshu ( buff_p, j ) ;
	}
	for (int a1 = 0; a1 < 4; a1 ++) 
	{
		p2 = & (a->play[ i ].parametersum[ a1 ]);  
		while (p2->next != NULL) 
		{
			p2 = p2->next; 
			buff_p = &p2->buff;
			x += hanshu ( buff_p, j ) ;
		}
	}
	struct beaddbuff *p3 = & (a->play[ i ].beaddbuff);  
	while (p3->next != NULL) 
	{
		p3 = p3->next; 
		buff_p = &p3->buff;
		x += hanshu ( buff_p, j ) ;
	}
	struct bedamage *p4 = & (a->play[ i ].bedamage);  
	while (p4->next != NULL) 
	{
		p4 = p4->next; 
		buff_p = &p4->buff;
		x += hanshu ( buff_p, j ) ;
	}
	struct attribute_huihe * p5 = & (a->play[ i ].DoT);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		buff_p = &p5->buff;
		x += hanshu ( buff_p, j ) ;
	}
	p5 = & (a->play[ i ].begin);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		buff_p = &p5->buff;
		x += hanshu ( buff_p, j ) ;
	}
	p5 = & (a->play[ i ].img);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		buff_p = &p5->buff;
		x += hanshu ( buff_p, j ) ;
	}
	p5 = & (a->play[ i ].end);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		buff_p = &p5->buff;
		x += hanshu ( buff_p, j ) ;
	}
	p5 = & (a->play[ i ].additional);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		buff_p = &p5->buff;
		x += hanshu ( buff_p, j ) ;
	}
	p5 = & (a->play[ i ].chooseskills);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		buff_p = &p5->buff;
		x += hanshu ( buff_p, j ) ;
	}
	p5 = & (a->play[ i ].choosegoal);  
	while (p5->next != NULL) 
	{
		p5 = p5->next; 
		buff_p = &p5->buff;
		x += hanshu ( buff_p, j ) ;
	}
	struct control * p6 = & (a->play[ i ].control);  
	while (p6->next != NULL) 
	{
		p6 = p6->next; 
		buff_p = &p6->buff;
		x += hanshu ( buff_p, j ) ;
	}
	struct list * p7 = & (a->play[ i ].list);  
	while (p7->next != NULL) 
	{
		p7 = p7->next; 
		buff_p = &p7->buff;
		x += hanshu ( buff_p, j ) ;
	}
	return x ;
}
int clear_kongzhi_debuff (struct assemble *a , int i){ // 清除一个单位的所有指定buff，并返回清除个数
	int x = 0 ;
	struct buff *buff_p; 
//	if ( j != -1 && j != 1 ) cuowu(0);
	struct control * p6 = & (a->play[ i ].control);  
	while (p6->next != NULL) 
	{
		p6 = p6->next; 
		buff_p = &p6->buff;
		if ( buff_p->qingchu ) x ++ , clear_control (p6);
	}
}
int enemy_hp_panding  (struct assemble *a) { // 返回一个级别最高，血量最高的敌人 玩家专用 
	int i1 = -1 , max = -1; 
	float maxi; 
	for (int i = 1; i < 6; i ++) 
		if (a->play[ i ].die == 0 && a->play[ i ].hp > 0) // 目标没死且血量大于0 
			if (a->play[ i ].type > i1) max = i , i1 = a->play[ i ].type , maxi = a->play[ i ].hp; // 最大等级及其位置 
			    else if (a->play[ i ].type == i1 && maxi < a->play[ i ].hp) max = i , maxi = a->play[ i ].hp; // 赋值可判断 
	return max; 
}
int ifdie_hp_mubiao (struct assemble *a , int *goal ) { // 检测目标如果死亡则将目标改为一个级别最高，血量最高的
	if ( *goal >= 0 && *goal < 6 && a->play[ *goal ].die )
	{
		int x = enemy_hp_panding ( a ) ;
		if ( x != -1 ) 
		{
			*goal = x ;
			return 1;
		}
		return 0;
	}
	return 1;
}
int check_goal (struct assemble *a , int goal , int shenfen) { // 返回0表示不能 if (check_goal (a , b->goal , b->shenfen)) // 检测选择目标是否正确 
	if (goal < 0 || goal > 5) return 0; 
	else if (goal == shenfen) 
	{
		cuowu(10002);
		return 0; // 不能自己打自己 
	}
	else if (a->play[ goal ].die) return 0;
	else if (shenfen >= 0 && shenfen <= 5 && a->play[ shenfen ].die) // 伤害来源死亡时，不造成伤害 
	{
		cuowu(10003);
		return 0;
	}
	return 1;
} 
void enemy_condition_sort(struct assemble *a, float *p1, int *p2, int skills, float hanshu(struct assemble *a, float *p1, int *p2, int j, int skills)){ // 敌人条件排序  玩家专用
// 对所有敌方单位进行 hanshu 操作后返回一个值，对所有敌人操作后对返回值排序并返回 
	float p3[6]; // 储存数值，与敌人对应  12345 对应 5个敌人，0不存储信息 
	int p4[6] = {0}; // 存储顺序的敌人位置，不与敌人对应
	if(p1 == NULL) p1 = p3;
	if(p2 == NULL) p2 = p4;
	for(int i = 1; i <= 5; i ++ )
	{
		p1[i] = hanshu(a, p1, p2, i, skills);
		p2[i] = i;
		for(int k = i - 1; k >= 1; k -- )
		{
			if(p1[p2[k]] < p1[p2[k + 1]]) // 前一位小于后一位 
				p2[k] += p2[k + 1], p2[k + 1] = p2[k] - p2[k + 1], p2[k] -= p2[k + 1]; // 交换  排序方式是从大到小 
			else break;
		}
	}
}
int live_enemy_number (struct assemble *a) { // 返回活着敌人个数 
	int sum = 0;
	for ( int j = 1 ; j < 6 ; j ++ )  if (!a->play[ j ].die) sum++ ;
	return sum;
}

float tiqucanshu (struct assemble *a , int shenfen , int leixing) { // 提取参数 简化代码的函数 j 为位置，0即为玩家 i : 0.攻击力 1.防御力 2.法抗 3.生命上限 
	if(shenfen < 0 || shenfen > 5 || leixing < 0 || leixing > 3) cuowu(10008);
    struct parametersum_transfer p; //
	struct parametersum *p1 = & (a->play[ shenfen ].parametersum[ leixing ]); // i即为类型 
    p1->hanshu (a , p1 , &p); // 提取数值到p.sum 
	return p.sum;
}
void parametersum_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 简化添加参数buff的系统函数 position = 500
	if (b->buff.inti[0] == 1) c->magnification_ride += b->buff.floati[0] * b->buff.storey; // 1 : 乘算 (记得把层数乘上) 
	else if (b->buff.inti[0] == 2) c->magnification_ride *= 1 + b->buff.floati[0] * b->buff.storey;
	else if (b->buff.inti[0] == 3) c->magnification_ride *= b->buff.floati[0] * b->buff.storey;
	else if (b->buff.inti[0] == 4) c->magnification_ride *= 1 - b->buff.floati[0] * b->buff.storey;
	else c->magnification_add += b->buff.floati[0] * b->buff.storey; // 0 : 加算  
	if(b->next != NULL) b->next->hanshu (a , b->next , c); // 根据 inti[0]来根据将 float[0]加在哪个参数 
}
void parametersum_beilv_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 倍率参数的系统函数 position = 900
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	c->sum *= 1 - b->buff.floati[0] * b->buff.storey; // 采用 1 - 和乘层数的方式，需要与其他的隔开 
}
void treatment_beilv_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 倍率治疗的系统函数 position = 1500
	c->sum *= 1 - b->buff.floati[0] * b->buff.storey; // 采用 1 - 和乘层数的方式，需要与其他的隔开 
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void player_skills_dot_xitong (struct assemble *a , struct attribute_huihe *b) {  // 简化添加简单dot的系统函数
// 层数(b->buff.storey)*攻击力*倍率(b->buff.floati[0])的dot 
//	if (a->play[ b->buff.shenfen ].die == 1) return; // 都死了不用走后续程序了
// 改成无来源伤害了   b->buff.inti[0] 为伤害类型，默认为2 法伤 
	add_cause_damage_max (a , tiqucanshu (a , b->buff.laiyuan , 0) * b->buff.floati[0], b->buff.storey , 0 , 
	-1 , b->buff.shenfen , b->buff.skills , b->buff.inti[0] , 1);
//print_all("@f  @d  @d  @d  @d  @d\n",b->buff.floati[0],b->buff.storey,b->buff.laiyuan,b->buff.shenfen,b->buff.skills,b->buff.inti[0]);
//getch();
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void cause_damage_hanshu_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 简化增减伤buff的系统函数 
//	float magnification;    //倍率  攻击的最终乘区可以在这里算 a2                                    1
//	float add_damage;       //增伤  初始为1，计算均为加算    不需要赋值且仅有来源伤害有效            2
//	float beadd_damage;     //易伤  初始为1，计算均为加算    不需要赋值                              3
//	float reduce_damage;    //减伤  初始为1，计算均为乘算    不需要赋值                              4
//	float number;           //伤害数值 a1                     
//	type_direct_damage; //1.直伤，0.附伤， a3  inti[2] 0x00 ~ 0x30
//  type_damage;        //1.物理，2.法术，3.真伤 4.流失 a7                inti[2] 0x00 ~ 0x0f
//  新增可以针对增加的特性 b->buff.inti[2] 默认为 0011 0111 = 0x37   
	if(damage_test_transfer(c, b->buff.inti[2])) // 针对伤害类型 
	{
		float *p; 
		if (b->buff.inti[0] == 1) p = & (c->magnification);     //倍率 1
		else if (b->buff.inti[0] == 2) p = & (c->add_damage);   //增伤 2
		else if (b->buff.inti[0] == 3) p = & (c->beadd_damage); //易伤 3
		else if (b->buff.inti[0] == 4) p = & (c->reduce_damage);//减伤 4
		else p = & (c->number);                                        //伤害数值
		if (b->buff.inti[1] == 1) (*p) += b->buff.floati[0] * b->buff.storey; // 加算 
		else if (b->buff.inti[1] == 2) (*p) *= 1 + b->buff.floati[0] * b->buff.storey;
		else if (b->buff.inti[1] == 3) (*p) *= 1 - b->buff.floati[0] * b->buff.storey;
		else if (b->buff.inti[1] == 4) 
		{
			for ( int i = 0 ; i < b->buff.storey ; i ++ ) (*p) *= b->buff.floati[0]; // 乘算 
		}
		else (*p) *= b->buff.floati[0] * b->buff.storey; // 乘算  乘算修改 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c); // 根据 inti[0]来根据将 float[0]加在哪个参数 
}
void shield_cause_damage_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 系统根据生命上限的护盾 
// b->buff.inti[0] 表示生命值上限 
//print_all("@d  @d  @d  123\n", c->type_damage, c->type_direct_damage, b->buff.inti[1]);
//getch();
	if(damage_test_transfer(c, b->buff.inti[1])) // 针对伤害类型 
	if ( c->sum > 0 && b->buff.floati[0] > 0 && check_goal (a , c->target_damage , c->source_damage) ) 
	{
		float sum = 0 ; // 最终为抵消伤害 
		if ( b->buff.inti[0] == 1 ) // 生命上限百分比 
		{
			int f1 = tiqucanshu (a , b->buff.shenfen , 3) ;
			sum = b->buff.floati[0] * f1 ; // 计算当前护盾存储量 
			if ( sum > c->sum ) // 护盾量充足 
			{
				sum = c->sum; // 记录抵挡伤害值 
				b->buff.floati[0] -= c->sum / f1 ;
				c->sum = 0 ;  
			}
			else // 护盾量不足
			{
				c->sum -= sum ;
				b->buff.floati[0] = 0 ; // 护盾没啦
				if (b->buff.inti[2]) b->buff.time = 1 ;
			}
		}
		else if ( b->buff.inti[0] == 0 ) // 固定值 
		{
			if ( b->buff.floati[0] > c->sum ) // 护盾量充足 
			{
				sum = c->sum; // 记录抵挡伤害值 
				b->buff.floati[0] -= c->sum ;
				c->sum = 0 ;  
			}
			else // 护盾量不足
			{
				c->sum -= b->buff.floati[0];
				b->buff.floati[0] = 0 ; // 护盾没啦
				if (b->buff.inti[2]) b->buff.time = 1 ;
			}
		}
//		else if ( b->buff.inti[0] == 2 ) // 基础生命上限百分比 
//		{
//			sum = b->buff.floati[0] * a->play[b->buff.shenfen].value[3]; // 计算当前护盾存储量 
//			if ( sum > c->sum ) // 护盾量充足 
//			{
//				b->buff.floati[0] -= c->sum / a->play[b->buff.shenfen].value[3];
//				c->sum = 0 ;  
//			}
//			else // 护盾量不足
//			{
//				c->sum -= sum ;
//				b->buff.floati[0] = 0 ; // 护盾没啦
//				if ( b->buff.time > 0 ) 
//					b->buff.time = 1 ;
//			}
//		}
		print_all("玩家护盾抵消了 @f 伤害\n" , sum);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
int damage_test_transfer(struct cause_damage_transfer *c, int i){ // 伤害结构体检测 
	return (i & (0x01 << (c->type_damage - 1))) && (i & (0x10 << c->type_direct_damage));
}
void cause_damage_block_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 屏障的系统函数 
	if(damage_test_transfer(c, b->buff.inti[1])) // 针对伤害类型 
	if ( b->buff.storey > 0 && c->type_direct_damage ) // 仅能格挡直伤，目前包括直伤 (没有判断流失，因为目标没有将流失能做直伤的想法) 
	{
		b->buff.storey -- ;
		cause_damage_be_block ( c ) ;
		if( !b->buff.storey && b->buff.inti[0] ) b->buff.time = 1;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}

int kongzhipandaun (struct assemble *a , int i) { // 处于眩晕或冰冻时返回-1 
	struct control_transfer c;
	a->play[ i ].control.hanshu (a , & (a->play[ i ].control) , & c);
	if (c.frost == 1 || c.vertigo == 1) return -1; 
	else return 0;
}
int beaddbuff_kongzhi_success ( struct beaddbuff_transfer *c ) { // 结构体有控制时返回 1
	if (c->leixing == 1 || c->leixing == 2 ) return 1;
	else return 0 ;
}

void cause_damage_be_block ( struct cause_damage_transfer *c ) { // 格挡，目前与屏障，闪避通用 
	c->magnification = c->number = 0 ; // 倍率数值归0 
}
int dead_jiance (struct assemble *a , int i) { // 粗略的检测一个单位是否死亡  方便改 
	if(i < 0 || i > 5) return -1;
	if ( a->play[i].hp <= 0 && a->play[i].die == 1) return 1 ;
	else return 0; // 表示活着 
}
void unit_hpmax_percentage (struct assemble *a , int shenfen , float i){ // shenfen 最大百分比 回血 
	unit_hp_recover (a , shenfen , tiqucanshu (a , shenfen , 3) * i);
}
void unit_hp_recover (struct assemble *a , int shenfen , float i) { // shenfen 回i点血 
	if(i < 0) return;
	struct parametersum_transfer addhp; 
	addhp.value = i; 
	a->play[ shenfen ].treatment.hanshu (a , & (a->play[ shenfen ].treatment) , & addhp); // 回血 
}
void dodgo_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 闪避buff的系统函数 position = 500
//	b->buff.inti[0] 1,2表示对应物理或法术闪避。0表示两个都有  b->buff.f[0] 表示闪避概率 
	if ( c->type_damage <= 2 ) // 闪避仅针对物理法术 
	if ( (c->type_damage == b->buff.inti[0]) || (!b->buff.inti[0]) ) // 
	if ( ( b->buff.floati[0] * 1000 ) > ( rand() % 1000 ) )
	{
		print_all ("@s触发闪避\n", a->play[ b->buff.shenfen ].name ); 
		cause_damage_be_block ( c ) ;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void invincible_cause_be_xitong(struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 无敌  position = 1500
	c->magnification = 0;
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void beaddbuff_immunity_control_xitong (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // 免控 position = 1000
	if (beaddbuff_kongzhi_success ( c )) c->success = 0 ; 
	if ( b->next != NULL ) b->next->hanshu (a , b->next , c);
}

void parametersum_cold (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position = 900 与凋亡的乘算一样 "id", -20
	b->next->hanshu (a , b->next , c); 
	if(b == NULL) return;
	if ( b->buff.storey <= 10 ) c->sum *= 1 - b->buff.storey * 0.1 ; 
	else c->sum *= 0 ;
}
void parametersum_frozen (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position = 900 攻击力后结算为0 "id", -21 
	b->next->hanshu (a , b->next , c); 
	if(b == NULL) return;
	c->sum *= 0 ;
}
void control_frozen (struct assemble *a , struct control * b , struct control_transfer * c) { // position = 500 冰冻 
	c->frost = 1; 
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}


void Quicksort_float ( float *r, int *p,  int frist , int end ) { // r的类型可以修改, p必须为整形且为递增 
	if ( frist >= end ) return; // 必须要做一次大于检测，原文是再循环里检测，这里改在递归函数里 
	int i , f = frist , e = end ;
	while ( f < e )
	{
		while ( f < e && r[ p[ f ]] >= r[ p[ e ]]) e-- ;  // <= 改为 >= 就是从大到小了 
		if ( f < e ) p[ f ] += p[ e ], p[ e ] = p[ f ] - p[ e ], p[ f ] -= p[ e ], f++ ;
		while ( f < e && r[ p[ f ]] >= r[ p[ e ]]) f++ ;
		if ( f < e ) p[ f ] += p[ e ], p[ e ] = p[ f ] - p[ e ], p[ f ] -= p[ e ], e-- ;
	}
	Quicksort_float( r,p,frist,f - 1 ); 
	Quicksort_float( r,p,f + 1,end );
}

int buff_time_settlement_xitong (struct assemble *a , struct buff *c){ // 系统默认buff持续时间结算方式 
	c->time --;
	if(!c->time) return 1;
	return 0;
}
int buff_time_settlement_storey (struct assemble *a , struct buff *c){ // 层数大于1结算方式 
	c->time --;
	if(!c->time) 
	{
		if(c->storey > 1)
		{
			c->storey --;
			c->time = c->inti[4];
		}
		else return 1;
	}
	return 0;
}

void add_buff_jianhua1(bool *confirm, struct beaddbuff_transfer *p1, int position, int qingchu){
	if(!confirm[9] && position) p1->buff.position = position; // position 默认为 500 
	if(!confirm[4] && qingchu) p1->buff.qingchu = qingchu; // 没说默认可清除 
}
void add_buff_ifsuccess(struct assemble *a, struct beaddbuff_transfer *p1, struct buff *p2, int *timemax, int *storeymax){ // 
//	p1 添加buff的数据。 p2为已找到的buff 
	if(p2->time >= 0 && (p1->buff.time < 0 || p2->time < p1->buff.time)) p2->time = p1->buff.time;
	if(*storeymax == -1) p2->storey += p1->buff.storey;
	else if(p2->storey < *storeymax) 
	{
		p2->storey += p1->buff.storey;
		if(p2->storey > *storeymax) p2->storey = *storeymax;
	}
}
void add_buff_success_copy_floati0(struct assemble *a, struct buff p1, struct buff *p2, int timemax , int storeymax){ // 继承上面的同时，对 floati0 进行比较赋值 
//	p1 添加buff的数据。 p2为已找到的buff 
	if(p2->time >= 0 && (p1.time < 0 || p2->time < p1.time)) p2->time = p1.time;
	if(storeymax == -1) p2->storey += p1.storey;
	else if(p2->storey < storeymax) 
	{
		p2->storey += p1.storey;
		if(p2->storey > storeymax) p2->storey = storeymax;
	}
	if(p2->floati[0] < p1.floati[0]) p2->floati[0] = p1.floati[0];
}
void add_buff_success_floati0_add(struct assemble *a, struct buff p1, struct buff *p2, int timemax , int storeymax){ // 对 floati0 进行增加 
//	p1 添加buff的数据。 p2为已找到的buff 
	if(p2->time >= 0 && (p1.time < 0 || p2->time < p1.time)) p2->time = p1.time;
	if(storeymax == -1) p2->storey += p1.storey;
	else if(p2->storey < storeymax) 
	{
		p2->storey += p1.storey;
		if(p2->storey > storeymax) p2->storey = storeymax;
	}
	p2->floati[0] += p1.floati[0];
}
static void damage_name_transfer(char *name, int i, int max){ // 根据类型对buff名修改 
	if((i & max) != max) // 不是都有效
	{
		if(i & 0x01) strcat (name , "物理");
		if(i & 0x02) strcat (name , "法术");
		if(i & 0x04) strcat (name , "真实");
		if(i & 0x08) strcat (name , "流失");
	}
	if((i & 0x30) != 0x30) // 不是直伤附伤都有效
	{
		if(i & 0x10) strcat (name , "直伤");
		if(i & 0x20) strcat (name , "附伤");
	}
//	if((p1.buff.inti[1] & 0xc0) != 0xc0) // 不是直伤附伤都有效
//	{
//		if(i & 0x40) strcat (name , "非dot");
//		if(i & 0x80) strcat (name , "dot");
//	}
}
int add_buff_xitong(struct assemble *a, const char *name , int leixing, int time, int i , ...){ // 通用buff集合 
	// 0.其他 1.眩晕 2.冰冻 3.寒冷 4.5.6.7.8. (起到类似于id的作用，用于分别buff作用) 
	// 10.攻击力 11.防御力 12.法抗 13.生命上限 14.增伤 15.易伤 16.减伤 17. 18.dot 19.损伤增减  
	// 21.回血增加 22.护盾 23.屏障 24.无视护甲 25.无视法抗 26.数值增加 
	// 31.无敌 1500 32.免控 1000 (用于简化buff带入，一般不会在检测这个) 
	
//  此函数的  leixing 在强制添加(即 check = 0) 时，起到筛选是否选择添加常规buff 
//	可能输入的参数 0 time 1 timemax  2 shenfen  3 zhengfu  4 qingchu  5 laiyuan  6 id  7 storey 8 storeymax  9 position  10 skills
//  11~15 inti(数组)  16~20 floati(数组)  21 mark  22 hanshu_time(struct assemble *a , struct buff *c)  
//  23 hanshu_buff(添加的函数用于赋值)  24 hanshu_success(已添加)  25 hanshu_failure(未添加) 
//  26 check  27 assemble(char_assemble)
	
//	add_buff_xitong(a, "", 0, -1, ,
//	"struct skills", "shenfen", "zhengfu", "qingchu", "laiyuan", "id", "storey", "storeymax", 
//	"position", "skills", "inti", "floati", "mark", "hanshu_time", 
//	"hanshu_buff", "check", "assemble")
	
//	add_buff_xitong(a, "初始添加Buff" , 0, -1, 4, 
//	"struct skills", *c, "hanshu_buff", hanshu, "check", 0, "assemble", "assemble_beginbeaddbuff");
//	add_buff_xitong(a, "展示" , 0, -1, 5, 
//	"struct skills", *c, "position", 1000, "hanshu_buff", hanshu, "check", 0, "assemble", "showenemy");
	
	struct beaddbuff_transfer p1;
	add_buff (&(p1.buff) , time , 0 , 0 , 0 , -1 , -1 , 0 , -1); // 默认值，若需要的值就是这个，请不要手动赋值 可以跳转查看一些默认值 
	bool confirm[27 + 1] = {0}; // 是否手动赋值过 
	int timemax = time, storeymax = 1, check = 1; // timemax 目前没用原因在于time是覆盖型不是叠加 
	p1.leixing = leixing, p1.success = 1;
	strcpy (p1.buff.name , name);
	void (*hanshu_buff)() = NULL;
	void (*hanshu_success)(struct assemble *a, struct buff p1, struct buff *p2, int timemax , int storeymax) = NULL; // 添加时 若目标已经有buff , 则执行该函数 
	void (*hanshu_failure)() = NULL;
	char *char_assemble = NULL; 
	char char_name[100]; // 这地址长度不可能不够吧 
	// 提取 手动输入的参数  支持顺序不同(可能影响选取效率) 
	va_list args;
	va_start( args, i );
	while( i > 0 )
	{
		char *p2 = va_arg(args, char *);
		i--;
		if(!strcmp(p2, "buff")) // 简化带入所用 
		{
			struct buff p2 = va_arg(args, struct buff); // 复制  laiyuan  id  skills
			p1.buff.laiyuan = p2.laiyuan;
			p1.buff.id = p2.id;
			p1.buff.skills = p2.skills;
			confirm[5] = confirm[6] = confirm[10] = 1;
//			else // 完全复制 
//			{
//				p1.buff = p2;
//				confirm[0] = 1;
//				for(int j = 2 ; j <= 7 ; j ++ ) confirm[j] = 1;
//				for(int j = 9 ; j <= 22 ; j ++ ) confirm[j] = 1;
//			}
		}
		else if(!strcmp(p2, "struct skills"))  // 简化带入所用 
		{
			struct skills p2 = va_arg(args, struct skills); // 简单复制  laiyuan  id  skills
			p1.buff.laiyuan = p2.shenfen;
			p1.buff.id = p2.id;
			p1.buff.skills = p2.position;
			confirm[5] = confirm[6] = confirm[10] = 1;
		}
//		else if(!strcmp(p2, "time")) // 强制手动赋值 
//		{
//			p1.buff.time = va_arg(args, int);
//			confirm[0] = 1;
//		}
		else if(!strcmp(p2, "timemax")) // 默认值为添加时的 time
		{
			timemax = va_arg(args, int);
			confirm[1] = 1;
		}
		else if(!strcmp(p2, "shenfen")) // 默认玩家，所以非玩家时手动添加即可 
		{
			p1.buff.shenfen = va_arg(args, int);
			confirm[2] = 1;
		}
		else if(!strcmp(p2, "zhengfu")) // 默认中性，一些系统buff可自动添加正负 
		{
			p1.buff.zhengfu = va_arg(args, int);
			confirm[3] = 1;
		}
		else if(!strcmp(p2, "qingchu")) // 默认不可，大多系统buff的默认是可清除 
		{
			p1.buff.qingchu = va_arg(args, int);
			confirm[4] = 1;
		}
		else if(!strcmp(p2, "laiyuan")) // 可由buff, structskills带入 
		{
			p1.buff.laiyuan = va_arg(args, int);
			confirm[5] = 1;
		}
		else if(!strcmp(p2, "id")) // 可由buff, structskills带入，也可由 laiyuan 和 skills 找出来 
		{
			p1.buff.id = va_arg(args, int);
			confirm[6] = 1;
		}
		else if(!strcmp(p2, "storey")) // 默认为1，默认用不到 
		{
			p1.buff.storey = va_arg(args, int);
			confirm[7] = 1;
		}
		else if(!strcmp(p2, "storeymax")) // 默认值为添加时的 storey
		{
			storeymax = va_arg(args, int);
			confirm[8] = 1;
		}
		else if(!strcmp(p2, "position")) // 一些系统buff可自动添加对应一般值 
		{
			p1.buff.position = va_arg(args, int);
			confirm[9] = 1;
		}
		else if(!strcmp(p2, "skills")) // 可由buff, structskills带入 
		{
			p1.buff.skills = va_arg(args, int);
			confirm[10] = 1;
		}
		else if(strstr(p2, "int")) // 有 "int"
		{
			if(!strcmp(p2, "inti")) 
			{
				int j = va_arg(args, int), x = 0;
				while(j > 0)
				{
					p1.buff.inti[x] = va_arg(args, int);
					confirm[11 + x] = 1;
					j--, x++;
				}
			}
			else if(p2[4] >= 48 && p2[4] <= 52) // "inti1"等 
			{
				p1.buff.inti[p2[4] - 48] = va_arg(args, int);
				confirm[11 + p2[4] - 48] = 1;
			}
			else 
			{
				print_all("buff 字符串赋值错误\n");
				cuowu(10007);
			}
		}
		else if(strstr(p2, "float")) // 有 "float"
		{
			if(!strcmp(p2, "floati")) 
			{
				int j = va_arg(args, int), x = 0;
				while(j > 0)
				{
					p1.buff.floati[x] = va_arg(args, double);
					confirm[16 + x] = 1;
					j--, x++;
				}
			}
			else if(p2[6] >= 48 && p2[6] <= 52) // "floati1"等 
			{
				p1.buff.floati[p2[6] - 48] = va_arg(args, double);
				confirm[16 + p2[6] - 48] = 1;
			}
			else 
			{
				print_all("buff 字符串赋值错误\n");
				cuowu(10006);
			}
		}
		else if(!strcmp(p2, "mark")) // 默认为0，默认用不到 
		{
			p1.buff.mark = va_arg(args, int);
			confirm[21] = 1;
		}
		else if(!strcmp(p2, "hanshu_time")) 
		{
			p1.buff.hanshu = va_arg(args, int(*)(struct assemble *a , struct buff *c));
			confirm[22] = 1;
		}
		else if(!strcmp(p2, "hanshu_buff")) 
		{
			hanshu_buff = va_arg(args, void(*)());
			confirm[23] = 1;
		}
		else if(!strcmp(p2, "hanshu_success")) 
		{
			hanshu_success = va_arg(args, void (*)(struct assemble *a, struct buff p1, struct buff *p2, int timemax , int storeymax));
			confirm[24] = 1;
		}
		else if(!strcmp(p2, "hanshu_failure")) 
		{
			hanshu_failure = va_arg(args, void (*)());
			confirm[25] = 1;
		}
		else if(!strcmp(p2, "check")) // 可由buff, structskills带入 
		{
			check = va_arg(args, int);
			confirm[26] = 1;
		}
		else if(!strcmp(p2, "assemble")) // 可由buff, structskills带入 
		{
			char_assemble = va_arg(args, char *);
			confirm[27] = 1;
//print_all("@s\n",char_assemble);
//getch();
		}
		else
		{
			print_all("buff 字符串赋值错误\n");
//			print_all("buff 字符串赋值错误 @s\n",name);
			cuowu(10005);
		}
	}
	va_end(args);	// 结束 提取手动输入的参数 

//	实际上 对于非首次添加的buff，只需要 id mark position 相同，然后添加需要修改的属性即可(如time和storey) 
//	对于持续时间大于0的，如果只想叠层时，只需要添加1回合的同buff即可 
	
//	if(!confirm[1]) timemax = time; // 重复添加时修改buff持续时间 其默认为初始添加的持续时间
//	由于默认指向玩家，所以 shenfen 自动赋值时，只考虑1~5时指向自己的时候 
//	if(!confirm[2]) p1.buff.shenfen = 0; // 默认buff添加给玩家 
//	if(!confirm[3]) p1.buff.zhengfu = 0; // 默认中性buff 
//	if(!confirm[4]) p1.buff.qingchu = 0; // 默认不可清除 
//	if(!confirm[7]) p1.buff.storey = 1; // 层数默认为1 
	if(!confirm[8]) storeymax = p1.buff.storey; // 重复添加时增加buff层数最大值 其默认为初始添加的层数 
	if(confirm[10] && p1.buff.laiyuan >= 0 && p1.buff.laiyuan < 6 && p1.buff.skills >= 0 && p1.buff.skills < a->play[p1.buff.laiyuan].skillsmax)
	{ // 有手动添加技能，有有效来源 
		if(!confirm[6]) p1.buff.id = a->play[p1.buff.laiyuan].skills[p1.buff.skills].id; // 未手动添加id时，自动根据来源与技能添加 id 
	}
	if(a == &assemble) check = 0; // 对战场模板操作时，强制 check = 0  这样子藏品就不用赋值 check了 
	if(p1.buff.laiyuan > 0 && p1.buff.zhengfu == 1 && confirm[5] && !confirm[2]) p1.buff.shenfen = p1.buff.laiyuan; 
	
//	所有 类型为以下值时，均执行add_buff_jianhua1，qingchu默认为1 和 有其独特的position 
	
	if(leixing == 1) // 眩晕 500  if(!confirm[3])  p1.buff.zhengfu = -1;
	{
		if(!confirm[3]) p1.buff.zhengfu = -1;
		add_buff_jianhua1(confirm, &p1, 500, 1); // 眩晕 position 默认为 500
		strcpy (char_name , "control");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23]) hanshu_buff = (void (*)())bedamage_shenjing; 
		if(name[0] == '\0') strcpy (p1.buff.name , "眩晕");
	}
	else if(leixing == 2) // 冰冻  500  if(!confirm[3]) p1.buff.zhengfu = -1;
	{
		if(!confirm[3]) p1.buff.zhengfu = -1;
		if(!confirm[6]) p1.buff.id = -21;
		add_buff_jianhua1(confirm, &p1, 500, 1); // 冰冻 position 默认为 500
		strcpy (char_name , "control");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23]) hanshu_buff = (void (*)())control_frozen; 
		if(name[0] == '\0') strcpy (p1.buff.name , "冰冻");
	}
	else if(leixing == 3) // 寒冷  900  强系统性buff 
	{
//add_buff_xitong(a, "", 3, 3, 2, "shenfen", goal, "laiyuan", b->shenfen)
		add_buff_success_storey (a , &p1.buff , 3 , p1.buff.shenfen , -1 , 1 , p1.buff.laiyuan , -20 , 900 , 3 , -1 , p1.buff.storey);
		a->play[ p1.buff.shenfen ].beaddbuff.hanshu (a , & (a->play[ p1.buff.shenfen ].beaddbuff) , & p1);
		if(p1.success)
		{
			struct parametersum *p2 ;
			p2 = xunzhao_mark_parametersum (& (a->play[ p1.buff.shenfen ].parametersum[0]), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
			if (p1.success && check)   // 目标初始有
			{
				p2->buff.storey += p1.buff.storey; // 增加层数 
				p2->buff.laiyuan = p1.buff.laiyuan; // 修改来源 
				if(p2->buff.time < 3) p2->buff.time = 3;
			}
			else
			{
				struct parametersum *p3 = (struct parametersum*) malloc (sizeof (struct parametersum));
				p3->hanshu = parametersum_cold; 
				p3->buff = p1.buff;
				hanshu_parametersum (p2 , p3);
				strcpy (p3->buff.name , "寒冷");
				p2 = p3;
			}
			while ( p2->buff.storey >= 10 )
			{
				p2->buff.storey -= 10;
				add_buff_xitong(a, "冰冻的100%减攻" , 10, 1, 6, 
				"shenfen", p2->buff.shenfen, "id", -21, "position", 900, "zhengfu", -1, "qingchu", 0, 
				"hanshu_buff", parametersum_frozen);
				add_buff_xitong(a, "冰冻" , 2, 1, 1, "shenfen", p2->buff.shenfen);
			}
			if (p1.success && check) return 1;
			else  return 2;
		}
		else return 0;
	}
	else if(leixing >= 10 && leixing <= 13) // 四维系统函数  500
	{
//		配合 parametersum_hanshu_xitong 使用 
		if(!confirm[23]) // 没有手动赋值函数 
		{
//if (b->buff.inti[0] == 1) c->magnification_ride += b->buff.floati[0] * b->buff.storey; // 1 : 乘算 (记得把层数乘上) 
//else if (b->buff.inti[0] == 2) c->magnification_ride *= 1 + b->buff.floati[0] * b->buff.storey;
//else if (b->buff.inti[0] == 3) c->magnification_ride *= b->buff.floati[0] * b->buff.storey;
//else if (b->buff.inti[0] == 4) c->magnification_ride *= 1 - b->buff.floati[0] * b->buff.storey;
//else c->magnification_add += b->buff.floati[0] * b->buff.storey; // 0 : 加算 
			if(!confirm[11]) p1.buff.inti[0] = 1; // 默认为1  乘算   
			if(!confirm[3] && confirm[16]) // 属性类buff正负 默认由数值决定 
			{
				if(p1.buff.inti[0] == 4) 
				{
					if(p1.buff.floati[0] < 0) p1.buff.zhengfu = 1;
					else if(p1.buff.floati[0] > 0) p1.buff.zhengfu = -1;
				}
				else 
				{
					if(p1.buff.floati[0] > 0) p1.buff.zhengfu = 1;
					else if(p1.buff.floati[0] < 0) p1.buff.zhengfu = -1;
					else if(p1.buff.inti[0] == 3) p1.buff.zhengfu = -1;
				}
			}
		}
		add_buff_jianhua1(confirm, &p1, 500, 1);// position 默认为 500 
		strcpy (char_name , "parametersum[0]");
		char_assemble = char_name; 
		char_assemble[13] += leixing - 10;
		confirm[27] = 1;
		if(!confirm[23])
		{
			hanshu_buff = (void (*)())parametersum_hanshu_xitong; 
			if(!confirm[16]) cuowu(1); // 使用默认函数时，需要有手动赋值floati[0]
		}
		if(name[0] == '\0') // 当用""带入 const char *name 时，等式成立 
		{
			if(leixing == 10) strcpy (p1.buff.name , "攻击力");
			else if(leixing == 11) strcpy (p1.buff.name , "防御力");
			else if(leixing == 12) strcpy (p1.buff.name , "法抗");
			else if(leixing == 13) strcpy (p1.buff.name , "生命上限");
			if(p1.buff.zhengfu == 1) strcat(p1.buff.name , "增加");
			else if(p1.buff.zhengfu == -1) strcat(p1.buff.name , "降低");
			else strcat(p1.buff.name , "改变");
		}
	}
	else if(leixing == 14) // 增伤  2000  else if(!confirm[3]) p1.buff.zhengfu = 1;   cause_damage_hanshu_xitong
	{ 
//		配合 cause_damage_hanshu_xitong 使用 
		if(!confirm[23]) // 没有手动赋值函数 
		{
			if(!confirm[11]) p1.buff.inti[0] = 2; // 设定为增伤 
			if(!confirm[12]) p1.buff.inti[1] = 1; // 默认为加算 
			if(!confirm[13]) p1.buff.inti[2] = 0x37; // 默认除流失所有伤害类型都生效 
//	if (b->buff.inti[0] == 1) p = & (c->magnification);     //倍率 1
//	else if (b->buff.inti[0] == 2) p = & (c->add_damage);   //增伤 2
//	else if (b->buff.inti[0] == 3) p = & (c->beadd_damage); //易伤 3
//	else if (b->buff.inti[0] == 4) p = & (c->reduce_damage);//减伤 4
//	else p = & (c->number);                                        //伤害数值

//	if (b->buff.inti[1] == 1) (*p) += b->buff.floati[0] * b->buff.storey; // 加算 
//	else if (b->buff.inti[1] == 2) (*p) *= 1 + b->buff.floati[0] * b->buff.storey;
//	else if (b->buff.inti[1] == 3) (*p) *= 1 - b->buff.floati[0] * b->buff.storey;
//	else if (b->buff.inti[1] == 4) 
//	{
//		for ( int i = 0 ; i < b->buff.storey ; i ++ ) (*p) *= b->buff.floati[0]; // 乘算 
//	}
//	else (*p) *= b->buff.floati[0] * b->buff.storey; // 乘算  乘算修改 
			if(!confirm[3] && confirm[16])// 属性类buff正负 默认由数值决定 
			{
//  减伤和易伤是一样的，增伤和倍率一样且和它两反过来  
				if(p1.buff.inti[1] == 1 || p1.buff.inti[1] == 2) // 两个正比例 
				{
					if(p1.buff.floati[0] > 0) p1.buff.zhengfu = 1;
					else if(p1.buff.floati[0] < 0) p1.buff.zhengfu = -1;
				}
				else if(p1.buff.inti[1] == 3) // 反比例 
				{
					if(p1.buff.floati[0] < 0) p1.buff.zhengfu = 1;
					else if(p1.buff.floati[0] > 0) p1.buff.zhengfu = -1;
				}
				else // 4 和 0 两个乘算 
				{
					if(p1.buff.floati[0] < 1) p1.buff.zhengfu = -1;
					else if(p1.buff.floati[0] > 1) p1.buff.zhengfu = 1;
				}
				if(p1.buff.inti[0] == 3 || p1.buff.inti[0] == 4) p1.buff.zhengfu *= -1;
			}
		}
		else if(!confirm[3]) p1.buff.zhengfu = 1;
		add_buff_jianhua1(confirm, &p1, 2000, 1); // 增伤 position 默认为 2000 
		strcpy (char_name , "cause");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23])
		{
			hanshu_buff = (void (*)())cause_damage_hanshu_xitong; 
			if(!confirm[16]) cuowu(1); // 使用默认函数时，需要有手动赋值floati[0]
		}
		if(name[0] == '\0') // 当用""带入 const char *name 时，等式成立 
		{
			if(!confirm[23] && confirm[13]) // 是系统函数，并且是手动添加 i[2]
			{
				strcpy (p1.buff.name , "造成");
				damage_name_transfer(p1.buff.name, p1.buff.inti[2], 0x07);
				strcat (p1.buff.name , "伤害");
			}
			else strcpy (p1.buff.name , "造成伤害");
			if(p1.buff.zhengfu == 1) strcat(p1.buff.name , "增加");
			else if(p1.buff.zhengfu == -1) strcat(p1.buff.name , "降低");
			else strcat(p1.buff.name , "改变");
		}
	}
	else if(leixing == 15 || leixing == 16) // 易伤 / 减伤  1000  else if(!confirm[3]) p1.buff.zhengfu = -1 / 1;
	{
//		配合 cause_damage_hanshu_xitong 使用 
		if(!confirm[23]) // 没有手动赋值函数 
		{
			if(!confirm[11]) p1.buff.inti[0] = leixing - 12; // 设定为 易伤 / 减伤 
			if(!confirm[12]) p1.buff.inti[1] = (leixing == 15); // 默认为 易伤 0 加算 / 减伤 1 乘算 
			if(!confirm[13]) 
			{
				if(leixing == 15) p1.buff.inti[2] = 0x37; // 易伤 默认除流失所有伤害类型都生效 
				else p1.buff.inti[2] = 0x33; // 减伤 默认除流失真伤所有伤害类型都生效 
			}
			if(!confirm[3] && confirm[16])// 属性类buff正负 默认由数值决定 
			{
				if(p1.buff.inti[1] == 1 || p1.buff.inti[1] == 2) // 两个正比例 
				{
					if(p1.buff.floati[0] > 0) p1.buff.zhengfu = 1;
					else if(p1.buff.floati[0] < 0) p1.buff.zhengfu = -1;
				}
				else if(p1.buff.inti[1] == 3) // 反比例 
				{
					if(p1.buff.floati[0] < 0) p1.buff.zhengfu = 1;
					else if(p1.buff.floati[0] > 0) p1.buff.zhengfu = -1;
				}
				else // 4 和 0 两个乘算 
				{
					if(p1.buff.floati[0] < 1) p1.buff.zhengfu = -1;
					else if(p1.buff.floati[0] > 1) p1.buff.zhengfu = 1;
				}
				if(p1.buff.inti[0] == 3 || p1.buff.inti[0] == 4) p1.buff.zhengfu *= -1;
			}
		}
		else if(!confirm[3]) p1.buff.zhengfu = (leixing - 15.5) * 2; -1 / 1; // 易伤 -1 / 减伤 1 
		add_buff_jianhua1(confirm, &p1, 1000, 1);// position 默认为 1000 
		strcpy (char_name , "be");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23])
		{
			hanshu_buff = (void (*)())cause_damage_hanshu_xitong; 
			if(!confirm[16]) cuowu(1); // 使用默认函数时，需要有手动赋值floati[0]
		}
		if(name[0] == '\0') // 当用""带入 const char *name 时，等式成立 
		{
			if(!confirm[23] && confirm[13]) // 是系统函数，并且是手动添加 i[2]
			{
				strcpy (p1.buff.name , "受到");
				damage_name_transfer(p1.buff.name, p1.buff.inti[2], (leixing == 15) ? 0x07 : 0x03);
				strcat (p1.buff.name , "伤害");
			}
			else strcpy (p1.buff.name , "受到伤害");
			if(p1.buff.zhengfu == -1) strcat(p1.buff.name , "增加");
			else if(p1.buff.zhengfu == 1) strcat(p1.buff.name , "降低");
			else strcat(p1.buff.name , "改变");
		}
	}
	else if(leixing == 18) // dot 500  if(!confirm[3]) p1.buff.zhengfu = -1; 
	{
//		配合 player_skills_dot_xitong 使用  
		if(!confirm[3]) p1.buff.zhengfu = -1; // 默认负面 
//		if(!confirm[16]) p1.buff.floati[0] = 1; // 默认倍率100% 
		if(!confirm[23]) // 没有手动赋值函数 
		{
			if(!confirm[11]) p1.buff.inti[0] = 2; // 默认为法伤 
		}
		add_buff_jianhua1(confirm, &p1, 500, 1);// position 默认为 500 
		strcpy (char_name , "DoT");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23])
		{
			hanshu_buff = (void (*)())player_skills_dot_xitong; 
			if(!confirm[16]) cuowu(1); // 使用默认函数时，需要有手动赋值floati[0]
		}
		if(name[0] == '\0') strcpy (p1.buff.name , "dot");
	}
	else if(leixing == 19) // 损伤增减 500  else if(!confirm[3]) p1.buff.zhengfu = -1;
	{
//		配合 bedamage_hanshu_xitong 使用 
		if(!confirm[23]) // 没有手动赋值函数 
		{
//if (b->buff.inti[0] == 1) c->magnification_ride += b->buff.floati[0] * b->buff.storey; // 1 : 乘算 (记得把层数乘上) 
//else if (b->buff.inti[0] == 2) c->magnification_ride *= 1 + b->buff.floati[0] * b->buff.storey;
//else if (b->buff.inti[0] == 3) c->magnification_ride *= b->buff.floati[0] * b->buff.storey;
//else if (b->buff.inti[0] == 4) c->magnification_ride *= 1 - b->buff.floati[0] * b->buff.storey;
//else c->magnification_add += b->buff.floati[0] * b->buff.storey; // 0 : 加算 
			if(!confirm[11]) p1.buff.inti[0] = 1; // 默认为1  乘算   
			if(!confirm[12]) p1.buff.inti[1] = 0x1e; // 默认所有损伤都生效 
			if(!confirm[3] && confirm[16]) // 属性类buff正负 默认由数值决定 
			{
				if(p1.buff.inti[0] == 4) 
				{
					if(p1.buff.floati[0] < 0) p1.buff.zhengfu = -1;
					else if(p1.buff.floati[0] > 0) p1.buff.zhengfu = 1;
				}
				else 
				{
					if(p1.buff.floati[0] > 0) p1.buff.zhengfu = -1;
					else if(p1.buff.floati[0] < 0) p1.buff.zhengfu = 1;
					else if(p1.buff.inti[0] == 3) p1.buff.zhengfu = 1;
				}
			}
//			if(!confirm[11]) p1.buff.inti[0] = 1; // 默认为乘算 
//			if(!confirm[3] && confirm[16])// 属性类buff正负 默认由数值决定 
//			{
//				if(p1.buff.floati[0] > 0) p1.buff.zhengfu = -1;
//				else if(p1.buff.floati[0] < 0) p1.buff.zhengfu = 1;
//			}
		}
		else if(!confirm[3]) p1.buff.zhengfu = -1;
		add_buff_jianhua1(confirm, &p1, 500, 1);// position 默认为 500 
		strcpy (char_name , "bedamage");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23])
		{
			hanshu_buff = (void (*)())bedamage_hanshu_xitong; 
			if(!confirm[16]) cuowu(1); // 使用默认函数时，需要有手动赋值floati[0]
		}
		if(name[0] == '\0') // 当用""带入 const char *name 时，等式成立 
		{
			if(!confirm[23] && confirm[12] && p1.buff.inti[1] != 0x1e) // 是系统函数，并且是手动添加 i[1]
			{
				strcpy (p1.buff.name , "受到");
				if(p1.buff.inti[1] & 0x01) strcat (p1.buff.name , "神经");
				if(p1.buff.inti[1] & 0x02) strcat (p1.buff.name , "侵蚀");
				if(p1.buff.inti[1] & 0x04) strcat (p1.buff.name , "灼燃");
				if(p1.buff.inti[1] & 0x08) strcat (p1.buff.name , "撕裂");
				if(p1.buff.inti[1] & 0x10) strcat (p1.buff.name , "凋亡");
				strcat(p1.buff.name , "损伤");
			}
			else strcpy (p1.buff.name , "受到损伤");
			if(p1.buff.zhengfu == -1) strcat(p1.buff.name , "增加");
			else if(p1.buff.zhengfu == 1) strcat(p1.buff.name , "降低");
			else strcat(p1.buff.name , "改变");
		}
	}
	else if(leixing == 21) // 治疗 500  else if(!confirm[3]) p1.buff.zhengfu = 1;
	{
//		配合 parametersum_hanshu_xitong 使用 
		if(!confirm[23]) // 没有手动赋值函数 
		{
			if(!confirm[11]) p1.buff.inti[0] = 1; // 默认为乘算  
			if(!confirm[3] && confirm[16])// 属性类buff正负 默认由数值决定 
			{
				if(p1.buff.floati[0] > 0) p1.buff.zhengfu = 1;
				else if(p1.buff.floati[0] < 0) p1.buff.zhengfu = -1;
			}
		}
		else if(!confirm[3]) p1.buff.zhengfu = 1;
		add_buff_jianhua1(confirm, &p1, 500, 1);// position 默认为 500 
		strcpy (char_name , "treatment");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23])
		{
			hanshu_buff = (void (*)())parametersum_hanshu_xitong; 
			if(!confirm[16]) cuowu(1); // 使用默认函数时，需要有手动赋值floati[0]
		}
		if(name[0] == '\0') // 当用""带入 const char *name 时，等式成立 
		{
			strcpy (p1.buff.name , "受治疗量");
			if(p1.buff.zhengfu == -1) strcat(p1.buff.name , "增加");
			else if(p1.buff.zhengfu == 1) strcat(p1.buff.name , "降低");
			else strcat(p1.buff.name , "改变");
		}
	}
	else if(leixing == 22) // 护盾  3000  if(!confirm[3]) p1.buff.zhengfu = 1;
	{
//		配合 shield_cause_damage_xitong 使用 
		if(!confirm[23]) // 没有手动赋值函数 
		{
			if(!confirm[16]) p1.buff.floati[0] = 1; // 默认为数值为1 
			if(!confirm[11]) p1.buff.inti[0] = 1; // 默认为上限百分比
			if(!confirm[12]) p1.buff.inti[1] = 0x3f; // 默认所有伤害类型都生效 
			if(!confirm[13]) p1.buff.inti[2] = 1;  // 默认自毁 
		}
		if(!confirm[3]) p1.buff.zhengfu = 1; // 默认正面 
		add_buff_jianhua1(confirm, &p1, 3000, 1);// 护盾 position 默认为 3000 
		strcpy (char_name , "be");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23])
		{
			hanshu_buff = (void (*)())shield_cause_damage_xitong; 
			if(!confirm[24]) hanshu_success = add_buff_success_copy_floati0;
			// 没想到护盾如何使用 storey
		}
		if(name[0] == '\0') 
		{
			if(!confirm[23] && confirm[12]) // 是系统函数，并且是手动添加 i[1]
			{
				damage_name_transfer(p1.buff.name, p1.buff.inti[1], 0x0f);
			}
			strcpy (p1.buff.name , "护盾");
		}
	}
	else if(leixing == 23) // 屏障  700  if(!confirm[3]) p1.buff.zhengfu = 1; 
	{
//		配合 cause_damage_block_xitong 使用 
		if(!confirm[23]) // 没有手动赋值函数 
		{
			if(!confirm[11]) p1.buff.inti[0] = 1; // 默认自毁 
			if(!confirm[12]) p1.buff.inti[1] = 0x37; // 默认除流失所有伤害类型都生效 
		}
		if(!confirm[3]) p1.buff.zhengfu = 1; // 默认正面 
		add_buff_jianhua1(confirm, &p1, 700, 1);// 屏障 position 默认为 700 
		strcpy (char_name , "be");
		char_assemble = char_name; 
		confirm[27] = 1;
		if(!confirm[23]) hanshu_buff = (void (*)())cause_damage_block_xitong;
		if(name[0] == '\0') 
		{
			if(!confirm[23] && confirm[12]) // 是系统函数，并且是手动添加 i[1]
			{
				damage_name_transfer(p1.buff.name, p1.buff.inti[1], 0x07);
			}
			strcpy (p1.buff.name , "屏障");
		}
	}
	else if(leixing == 24 || leixing == 25) // 24.无视护甲 25.无视法抗  3000  else if(!confirm[3]) p1.buff.zhengfu = 1;
	{ 
		if(!confirm[3]) p1.buff.zhengfu = 1;
		add_buff_jianhua1(confirm, &p1, 3000, 1); // position 默认为 3000 
		strcpy (char_name , "cause");
		char_assemble = char_name;
		confirm[27] = 1;
	}
	else if(leixing == 26) // 数值增加  1000  if(!confirm[3]) p1.buff.zhengfu = -1;
	{
		if(!confirm[3]) p1.buff.zhengfu = -1;
		add_buff_jianhua1(confirm, &p1, 1000, 1); // position 默认为 1000 
		strcpy (char_name , "be");
		char_assemble = char_name;
		confirm[27] = 1;
		if(name[0] == '\0') // 当用""带入 const char *name 时，等式成立 
		{
			strcpy (p1.buff.name , "受到伤害");
			if(p1.buff.zhengfu == -1) strcat(p1.buff.name , "增加");
			else if(p1.buff.zhengfu == 1) strcat(p1.buff.name , "降低");
			else strcat(p1.buff.name , "改变");
		}
	}
	else if(leixing == 31) // 无敌  1500  if(!confirm[3]) p1.buff.zhengfu = -1;
	{
//		配合 invincible_cause_be_xitong 使用 
		p1.buff.zhengfu = 1;
		p1.buff.qingchu = 0;
		p1.buff.position = 1500;
		if(!confirm[6]) p1.buff.id = -2; // 如果是-1的话就显示不了了 
		strcpy (char_name , "be");
		check = 0;
		char_assemble = char_name;
		confirm[27] = 1;
		hanshu_buff = (void (*)())invincible_cause_be_xitong;
		if(name[0] == '\0') strcpy (p1.buff.name , "无敌");
	}
	else if(leixing == 32) // 免控  1000 
	{
//		配合 beaddbuff_immunity_control_xitong 使用 
		p1.buff.zhengfu = 1;
		p1.buff.qingchu = 0;
		p1.buff.position = 1000;
		if(!confirm[6]) p1.buff.id = -2; // 如果是-1的话就显示不了了 
		strcpy (char_name , "beaddbuff");
		check = 0;
		char_assemble = char_name;
		confirm[27] = 1;
		hanshu_buff = (void (*)())beaddbuff_immunity_control_xitong;
		if(name[0] == '\0') strcpy (p1.buff.name , "免控");
	}


//	可能输入的参数 0 time 1 timemax  2 shenfen  3 zhengfu  4 qingchu  5 laiyuan  6 id  7 storey 8 storeymax  9 position  10 skills
//  11~15 inti(数组)  16~20 floati(数组)  21 mark  22 hanshu_time(struct assemble *a , struct buff *c)  
//  23 hanshu_buff(添加的函数用于赋值)  24 hanshu_success(已添加)  25 hanshu_failure(未添加) 
//  26 check  27 assemble(char_assemble)
	if(confirm[27]) // 需要手动赋值许多值 
	{
		if(check) a->play[ p1.buff.shenfen ].beaddbuff.hanshu (a , & (a->play[ p1.buff.shenfen ].beaddbuff) , & p1);
		if(p1.success || !check)
		{
			if(!strcmp(char_assemble, "cause"))
			{
				struct cause_damage *p2 ;
				p2 = xunzhao_mark_cause_damage (& (a->play[ p1.buff.shenfen ].cause), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success);
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct cause_damage * p3 = (struct cause_damage *) malloc (sizeof (struct parametersum));
					p3->hanshu = (void(*)(struct assemble * , struct cause_damage * , struct cause_damage_transfer *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_cause_damage (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "be"))
			{
				struct cause_damage *p2 ;
				p2 = xunzhao_mark_cause_damage (& (a->play[ p1.buff.shenfen ].be), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct cause_damage * p3 = (struct cause_damage *) malloc (sizeof (struct parametersum));
					p3->hanshu = (void(*)(struct assemble * , struct cause_damage * , struct cause_damage_transfer *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_cause_damage (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "parametersum[0]") || !strcmp(char_assemble, "parametersum[1]") || !strcmp(char_assemble, "parametersum[2]") || !strcmp(char_assemble, "parametersum[3]"))
			{
				struct parametersum *p2 ;
				p2 = xunzhao_mark_parametersum (& (a->play[ p1.buff.shenfen ].parametersum[char_assemble[13] - 48]), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				} 
				else
				{
					struct parametersum * p3 = (struct parametersum *) malloc (sizeof (struct parametersum));
					p3->hanshu = (void(*)(struct assemble * , struct parametersum * , struct parametersum_transfer *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_parametersum (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "treatment"))
			{
				struct parametersum *p2 ;
				p2 = xunzhao_mark_parametersum (& (a->play[ p1.buff.shenfen ].treatment), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check)
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct parametersum * p3 = (struct parametersum *) malloc (sizeof (struct parametersum));
					p3->hanshu = (void(*)(struct assemble * , struct parametersum * , struct parametersum_transfer *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_parametersum (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "beaddbuff"))
			{
				struct beaddbuff *p2 ;
				p2 = xunzhao_mark_beaddbuff (& (a->play[ p1.buff.shenfen ].beaddbuff), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct beaddbuff * p3 = (struct beaddbuff *) malloc (sizeof (struct beaddbuff));
					p3->hanshu = (void(*)(struct assemble * , struct beaddbuff * , struct beaddbuff_transfer *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_beaddbuff (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "bedamage"))
			{
				struct bedamage *p2 ;
				p2 = xunzhao_mark_bedamage (& (a->play[ p1.buff.shenfen ].bedamage), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				} 
				else
				{
					struct bedamage * p3 = (struct bedamage *) malloc (sizeof (struct bedamage));
					p3->hanshu = (void(*)(struct assemble * , struct bedamage * , struct bedamage_transfer *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_bedamage (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "DoT"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->play[ p1.buff.shenfen ].DoT), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "begin"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->play[ p1.buff.shenfen ].begin), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "img"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->play[ p1.buff.shenfen ].img), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "end"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->play[ p1.buff.shenfen ].end), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				} 
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "additional"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->play[ p1.buff.shenfen ].additional), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "chooseskills"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->play[ p1.buff.shenfen ].chooseskills), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "choosegoal"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->play[ p1.buff.shenfen ].choosegoal), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "control"))
			{
				struct control *p2 ;
				p2 = xunzhao_mark_control (& (a->play[ p1.buff.shenfen ].control), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct control * p3 = (struct control *) malloc (sizeof (struct control));
					p3->hanshu = (void(*)(struct assemble * , struct control * , struct control_transfer *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_control (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "list"))
			{
				struct list *p2 ;
				p2 = xunzhao_mark_list (& (a->play[ p1.buff.shenfen ].list), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct list * p3 = (struct list *) malloc (sizeof (struct list));
					p3->buff = p1.buff;
					hanshu_list (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "assemble_begin"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->begin), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "assemble_end"))
			{
				struct attribute_huihe *p2 ;
				p2 = xunzhao_mark_attribute_huihe (& (a->end), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct attribute_huihe * p3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
					p3->hanshu = (void(*)(struct assemble * , struct attribute_huihe *))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_attribute_huihe (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "showenemy"))
			{
				struct showenemy *p2 ;
				p2 = xunzhao_mark_showenemy (& (a->showenemy), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct showenemy * p3 = (struct showenemy *) malloc (sizeof (struct showenemy));
					p3->hanshu = (void(*)(struct assemble * , struct showenemy *, int))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_showenemy (p2 , p3);
					return 2;
				}
			}
			else if(!strcmp(char_assemble, "assemble_beginbeaddbuff"))
			{
				struct showenemy *p2 ;
				p2 = xunzhao_mark_showenemy (& (a->assemble_beginbeaddbuff), p1.buff.id, p1.buff.mark, p1.buff.position , &p1.success); 
				if (p1.success && check) 
				{
					if(confirm[24]) hanshu_success(a, p1.buff, &p2->buff, timemax, storeymax);
					else add_buff_ifsuccess(a, &p1, &p2->buff, &timemax, &storeymax); // time和storey 会根据 max 进行叠加 
					return 1;
				}
				else
				{
					struct showenemy * p3 = (struct showenemy *) malloc (sizeof (struct showenemy));
					p3->hanshu = (void(*)(struct assemble * , struct showenemy *, int))hanshu_buff ;
					p3->buff = p1.buff;
					hanshu_showenemy (p2 , p3);
					return 2;
				}
			}
			else 
			{
				cuowu(0);
			}
			return 1;
		}
		else return 0;
	}
	cuowu(1);
	return -1;
// 为添加这个函数，虽然需要修改很多技能的初始带入，但是简化和同一了几乎所有buff的添加 
}



void enemy_skills_load_xitong(struct attribute *b, struct skills *c, int position){ // 敌人技能简单初始化  
	c->cd = 0;
	c->shenfen = b->shenfen;
	c->position = position;
	c->id = b->id * 10 - position - 1;
	c->showskills = playskills_NULL;
}

void clear_attribute ( struct attribute *x ) { // 清除一格单位 i表示位置 
	x->die = 1;
	struct cause_damage *p1 = x->cause.next;
	while (p1 != NULL) {
		clear_cause_damage(p1);
		p1 = x->cause.next;
	}
	p1 = x->be.next;
	while (p1 != NULL) {
		clear_cause_damage(p1);
		p1 = x->be.next;
	}
	for ( int i = 0 ; i < 4 ; i ++ )
	{
		struct parametersum *p3 = x->parametersum[ i ].next;
		while (p3 != NULL) {
			clear_parametersum(p3);
			p3 = x->parametersum[ i ].next;
		}
	}
	struct parametersum *p4 = x->treatment.next;
	while (p4 != NULL) {
		clear_parametersum(p4);
		p4 = x->treatment.next;
	}
	struct beaddbuff *p5 = x->beaddbuff.next;
	while (p5 != NULL) {
		clear_beaddbuff(p5);
		p5 = x->beaddbuff.next;
	}
	struct bedamage *p6 = x->bedamage.next;
	while (p6 != NULL) {
		clear_bedamage(p6);
		p6 = x->bedamage.next;
	}
	struct attribute_huihe *p7 = x->DoT.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = x->DoT.next;
	}
	p7 = x->begin.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = x->begin.next;
	}
	p7 = x->img.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = x->img.next;
	}
	p7 = x->end.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = x->end.next;
	}
	p7 = x->additional.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = x->additional.next;
	}
	p7 = x->chooseskills.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = x->chooseskills.next;
	}
	p7 = x->choosegoal.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = x->choosegoal.next;
	}
	struct control *p14 = x->control.next;
	while (p14 != NULL) {
		clear_control(p14);
		p14 = x->control.next;
	}
	struct list *p15 = x->list.next;
	while (p15 != NULL) {
		clear_list(p15);
		p15 = x->list.next;
	}
}
void game_end (struct assemble *p) { // 一场战斗结束时打扫战场 
	struct attribute_huihe *p7 = p->begin.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = p->begin.next;
	}
	p7 = p->end.next;
	while (p7 != NULL) {
		clear_attribute_huihe(p7);
		p7 = p->end.next;
	}
	struct showenemy *p3 = p->showenemy.next;
	while (p3 != NULL) {
		clear_showenemy(p3);
		p3 = p->showenemy.next;
	}
	p3 = p->assemble_beginbeaddbuff.next;
	while (p3 != NULL) {
		clear_showenemy(p3);
		p3 = p->assemble_beginbeaddbuff.next;
	}
	for ( int i = 0 ; i <= 5 ; i ++ ) clear_attribute ( &p->play[i]);
}

//-------------------------------------回收站--------------------------
/*

void hanshu_all(const char *char_assemble, void (*hanshu)(), int shenfen, int id, int position, int mark){ // 超级添加插入 
	if(!strcmp(char_assemble, "begin"))
	{
	}
	else if(!strcmp(char_assemble, "end"))
	{
	}
	else if(!strcmp(char_assemble, "showenemy"))
	{
	}
	else if(!strcmp(char_assemble, "assemble_beginbeaddbuff"))
	{
	}
	else 
	{
		if(shenfen > 5 || shenfen < 0) cuowu(0);
		if(!strcmp(char_assemble, "cause"))
		{
		}
		else if(!strcmp(char_assemble, "be"))
		{
		}
		else if(!strcmp(char_assemble, "parametersum[0]"))
		{
		}
		else if(!strcmp(char_assemble, "parametersum[1]"))
		{
		}
		else if(!strcmp(char_assemble, "parametersum[2]"))
		{
		}
		else if(!strcmp(char_assemble, "parametersum[3]"))
		{
		}
		else if(!strcmp(char_assemble, "treatment"))
		{
		}
		else if(!strcmp(char_assemble, "beaddbuff"))
		{
		}
		else if(!strcmp(char_assemble, "bedamage"))
		{
		}
		else if(!strcmp(char_assemble, "DoT"))
		{
		}
		else if(!strcmp(char_assemble, "begin"))
		{
		}
		else if(!strcmp(char_assemble, "img"))
		{
		}
		else if(!strcmp(char_assemble, "end"))
		{
		}
		else if(!strcmp(char_assemble, "additional"))
		{
		}
		else if(!strcmp(char_assemble, "chooseskills"))
		{
		}
		else if(!strcmp(char_assemble, "choosegoal"))
		{
		}
		else if(!strcmp(char_assemble, "control"))
		{
		}
		else if(!strcmp(char_assemble, "list"))
		{
		} 
		else cuowu(0);
	}
	
}

//struct playskills { // 玩家的技能 
//	char * skillsname; //技能名字
//	void  (* hanshu) (struct assemble *a , struct attribute *b , struct skills *c); // 技能函数 （参数为 总 和 单位属性） 
//	int id; 
//	int position; // 该技能在第几个 
//	
//};
	for ( int j = 0 ; j < a->play[ b->buff.shenfen ].skillsmax ; j ++ ) 
	{
		if ( a->play[ b->buff.shenfen ].skills[ j ].cd ) // cd中 
		{
			color(8);
			print_all("@d: @s (冷却中)\n", j + 1 , a->play[ b->buff.shenfen ].skills[ j ].skillsname);
			color( color_now );
		}
		else print_all("@d: @s\n", j + 1 , a->play[ b->buff.shenfen ].skills[ j ].skillsname);
	}
	int leng = length_now ;
    print_all("输入选择的技能\n");
    a->play[ b->buff.shenfen ].choose = getch() - 48 - 1;
    while ( a->play[ b->buff.shenfen ].choose < 0 || a->play[ b->buff.shenfen ].choose > 9 ) 
    {
    	length_now = leng ; 
    	gotoxy ( width_begin , length_now ) ;
    	print_all("请输入正确的技能\n");
    	a->play[ b->buff.shenfen ].choose = getch() - 48 - 1;
	}

//void attribute_huihe_chooseskills_playend (struct assemble *a , struct attribute_huihe *b) { // 玩家选完技能后清屏  position = 2000 还未完工
//	if ( b->buff.inti[0] != a->huihe ) {
//		b->buff.inti[0] = a->huihe ;
//		open_new_page_fight () ; // 下一页 
//	}
//	
//	if(b->next != NULL) b->next->hanshu (a , b->next);
//}
//		if ( !i ){
//		struct attribute_huihe * chooseskills_end = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
//		chooseskills_end->hanshu = attribute_huihe_chooseskills_playend; 
//		chooseskills_end->buff = xitong_buff;
//		chooseskills_end->buff.shenfen = i;
//		chooseskills_end->buff.position = 2000;
//		hanshu_attribute_huihe (chooseskills_1 , chooseskills_end); 
////		chooseskills_end->buff.position = 2000;
//		}

//int damage_jiance_goal (struct assemble *a , int goal) { // 检测选择目标是否正确  
//	if (goal < 0) return 0; // 失败 
//	else  if (goal > 6) return 0; // 失败 
//	else if ( a->play[ goal ].die == 1) return 0; // 失败 
//	else return 1; 
//}

// 对于一个buff，首先检测是否能添加，如果不能直接返回不能，否则寻找该buff，找到返回该位置，没则返回应当添加的位置 
// int jiance_beaddbuff (struct assemble *a , struct beaddbuff_transfer *p1 , int shenfen , int position);
//int jiance_parametersum (struct assemble *a , struct beaddbuff_transfer *p1 , struct parametersum * p2) { // 对 p1 进行添加检测 
//	//int position = p1->buff.position; 
//    a->play[ p1->buff.shenfen ].beaddbuff.hanshu (a , & (a->play[ p1->buff.shenfen ].beaddbuff) , p1); 
//    if (! p1->success) return 0; // 返回 0 表示不能添加 
//    p2 = & (a->play[ p1->buff.shenfen ].parametersum[ p1->leixing - 10 ]); // 10.攻击力 11.防御力 12.法抗 13.生命上限
////    while (p2->next != NULL) 
////    if (p2->next->buff.position > position) p2 = p2->next; 
////    else { // 找到大致位置 
////    	p2 = p2->next; 
////		int id = p1->buff.id; 
////    	while (p2->buff.position == position) {
////		if (p2->buff.id == id) return 2; // 找到了
////        else {
////        	p2 = p2->next;
////        	if ( p2->next == NULL) return 1; // 空了，没有添加 
////		}
////	    }
////    return 1; 
////	}
////    return 1; // 空了，没有添加 
//    return xunzhao_parametersum (p2 , p1->buff.id , p1->buff.position) + 1; // 2 表示有且返回所在位置，1 表示没有但可添加 返回 position最后位置 
//}

//int jiance_cause_damage (struct assemble *a , struct beaddbuff_transfer *p1 , struct cause_damage *p2) { // 对 p1 进行添加检测 
//    a->play[ p1->buff.shenfen ].beaddbuff.hanshu (a , & (a->play[ p1->buff.shenfen ].beaddbuff) , p1); 
//    if (! p1->success) return 0; // 返回 0 表示不能添加
//    p2 = & (a->play[ p1->buff.shenfen ].cause_damage); 
//    return xunzhao_cause_damage (p2 , p1->buff.id , p1->buff.position) + 1; // 2 表示有且返回所在位置，1 表示没有但可添加 返回 position最后位置 
//}

int xunzhao_list (struct list * p2 , int id , int position) { // p2 需要提前赋值目标链表头地址 铭记参数指针不会被函数改变的点 
	while (p2->next != NULL) 
    if (p2->next->buff.position > position) p2 = p2->next; 
    else { // 找到大致位置 
    	p2 = p2->next; 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) return 1; // 找到了
        else {
        	p2 = p2->next;
        	if ( p2->next == NULL) return 0; // 空了，没有添加 
		}
    return 0; 
	}
    return 0; // 空了，没有添加 
}

*/ 
