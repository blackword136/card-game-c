//struct assemble assemble; // 战斗的一个整体模板，获得藏品时，直接通过修改模板内容实现藏品功能的实现 

//--------------------------------------------------------1级藏品--------------------------------------------------------------------------

void collection_1_1_assemble_huihe (struct assemble *a , struct attribute_huihe *b) { // position = 100
	if(b->buff.inti[0])
	{
		b->buff.inti[0] = 0;
		if(a->play[0].hp <= 0.2)
		{
			add_buff_xitong(a, "屏障" , 23, -1, 2, "buff", b->buff, "storey", 5);
			add_buff_xitong(a, "护盾" , 22, -1, 2, "buff", b->buff, "floati0", float(1));
		}
	}
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next);
}
void collection_hanshu_1_1(){ // 国王套1
	add_buff_xitong(&assemble, collection1_name[1] , 0, 1, 5, 
	"id", collection_size_len + 1, "position", 100, "inti0", 1, 
	"hanshu_buff", collection_1_1_assemble_huihe, "assemble", "assemble_begin");
}

void collection_1_2_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 50%减伤 position = 1000
	if ( a->play[ b->buff.shenfen ].hp <= 0.2 ) c->reduce_damage *= 0.5 ; // 条件50%减伤
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_2(){ // 国王套2
	add_buff_xitong(&assemble, "血量低于20%时获得50%减伤" , 16, -1, 3,  
	"id", collection_size_len + 2, "qingchu", 0, "hanshu_buff", collection_1_2_cause_damage);
}

void collection_1_3_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 简化添加参数buff的系统函数 position = 500
	if (a->play[b->buff.shenfen].hp == 1) c->magnification_ride ++; // +100%
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_3(){ // 魔王套1
	add_buff_xitong(&assemble, "血满时防御力增加" , 11, -1, 3, 
	"id", collection_size_len + 3, "zhengfu", 1, "hanshu_buff", collection_1_3_parametersum);
	
	add_buff_xitong(&assemble, "血满时法抗增加" , 12, -1, 3, 
	"id", collection_size_len + 3, "zhengfu", 1, "hanshu_buff", collection_1_3_parametersum);
}

void collection_1_4_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 50%增伤 position = 2000
	if ( a->play[ b->buff.shenfen ].hp == 1 ) c->add_damage += 0.5 ;
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_4(){ // 魔王套2
	add_buff_xitong(&assemble, "血满时获得增伤" , 14, -1, 3, 
	"id", collection_size_len + 4, "zhengfu", 1, "hanshu_buff", collection_1_4_cause_damage);
}

void collection_hanshu_1_5(){ // 活木甲 
	add_buff_xitong(&assemble, "活木甲屏障" , 23, -1, 2, "id", collection_size_len + 5, "storey", 5);
}

void collection_hanshu_1_6(){ // 
	add_buff_xitong(&assemble, "物理护盾" , 22, -1, 3, "id", collection_size_len + 6, "floati0", float(1), "inti1", 0x31);// 物理护盾 
}

void collection_hanshu_1_7(){ // 
	add_buff_xitong(&assemble, "法术护盾" , 22, -1, 3, "id", collection_size_len + 7, "floati0", float(1), "inti1", 0x32); // 法术护盾 
}

void collection_1_10_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 25%增伤 position = 2000
	if ( c->type_damage == (1 + a->huihe % 2) ) c->add_damage += 0.25 ;
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_10(){ // 正向骰子 
	add_buff_xitong(&assemble, "物理或法术增伤" , 14, -1, 3, 
	"id", collection_size_len + 10, "zhengfu", 1, "hanshu_buff", collection_1_10_cause_damage);
}

void collection_1_15_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 1000
	if ( day < 5 ) c->beadd_damage += 0.12 ;
	else c->reduce_damage *= 0.8 ;
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_15(){ // 断骨剑 
	add_buff_xitong(&assemble, "易伤或减伤" , 0, -1, 4, 
	"id", collection_size_len + 15, "hanshu_buff", collection_1_15_cause_damage, 
	"assemble", "be", "position", 1000);
}

void collection_hanshu_1_18_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // position = 1800
	b->next->hanshu (a , b->next , c);
	if (c->baofa) // 爆发
		for(int i = 0 ; i < c->baofa ; i ++ ) unit_hpmax_percentage (a , 0 , 0.25);
}
void collection_hanshu_1_18(){ // 
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, "损伤爆发时玩家恢复血量" , 0, -1, 5, 
		"id", collection_size_len + 18, "hanshu_buff", collection_hanshu_1_18_bedamage, "shenfen", j, 
		"assemble", "bedamage", "position", 1800);
}

void collection_hanshu_1_22(){ // 残破合影 
	for (int j = 1; j < 6; j ++)
	{
		add_buff_xitong(&assemble, "防御力降低8%" , 11, -1, 4, 
		"id", collection_size_len + 22, "shenfen", j, "qingchu", 0, "floati0", 0.08);
		
		add_buff_xitong(&assemble, "血量上限降低4%" , 13, -1, 4, 
		"id", collection_size_len + 22, "shenfen", j, "qingchu", 0, "floati0", 0.04);
	}
}

void collection_hanshu_1_23(){ // 黑夜呢喃 
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, "血量上限降低10%" , 13, -1, 4, 
		"id", collection_size_len + 23, "shenfen", j, "qingchu", 0, "floati0", 0.1);
}

void collection_hanshu_1_24(){ // 活玫瑰
	add_buff_xitong(&assemble, "受治疗量提升20%" , 21, -1, 3, 
	"id", collection_size_len + 24, "qingchu", 0, "floati0", 0.2);
}

void collection_hanshu_1_25(){ // 《麻木与庸俗》
	add_buff_xitong(&assemble, "法术闪避" , 0, -1, 7, 
	"id", collection_size_len + 25, "position", 500, "hanshu_buff", dodgo_xitong, "zhengfu", 1, 
	"assemble", "be", "floati0", 0.1, "inti0", 2);
	
	add_buff_xitong(&assemble, "法抗增加" , 12, -1, 4, 
	"id", collection_size_len + 25, "floati0", float(5), "inti0", 0, "qingchu", 0);
}

void collection_hanshu_1_26_dodgo (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 闪避 position = 500
	if ( c->type_damage == 1 ) // 物理
	if ( 150 > ( rand() % 1000 ) )
	{
		print_all ("@s触发闪避\n", a->play[ b->buff.shenfen ].name ); 
		cause_damage_be_block ( c );
		add_buff_xitong(a, "攻击力增加" , 10, 6, 2, "buff", b->buff, "floati0", 1, 0.3);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_26(){ // 设计师量尺
	add_buff_xitong(&assemble, "物理闪避" , 0, -1, 5, 
	"id", collection_size_len + 26, "position", 500, "hanshu_buff", collection_hanshu_1_26_dodgo, "zhengfu", 1, 
	"assemble", "be");
}

void collection_hanshu_1_27_dodgo (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 闪避 position = 500
	if ( c->type_damage == 2 ) // 法术
	if ( 150 > ( rand() % 1000 ) )
	{
		print_all ("@s触发闪避\n", a->play[ b->buff.shenfen ].name ); 
		cause_damage_be_block ( c );
		add_buff_xitong(a, "攻击力增加" , 10, 6, 2, "buff", b->buff, "floati0", 1, 0.3);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_27(){ // “法术杀手”
	add_buff_xitong(&assemble, "法术闪避" , 0, -1, 5, 
	"id", collection_size_len + 27, "position", 500, "hanshu_buff", collection_hanshu_1_27_dodgo, "zhengfu", 1, 
	"assemble", "be");
}

void collection_hanshu_1_28_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 2000
	if (b->buff.inti[0] && c->type_direct_damage == 1 && c->number > 0)
	{
		b->buff.inti[0] = 0;
		b->buff.time = 1;
		c->magnification *= 0.1; //倍率 
	}
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_28(){ // 镜中境
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, "首次造成直伤降低90%" , 0, -1, 8, 
		"id", collection_size_len + 28, "position", 2000, "hanshu_buff", collection_hanshu_1_28_cause_damage, "inti0", 1, "qingchu", 0, 
		"assemble", "cause", "shenfen", j, "zhengfu", -1);
}

void collection_hanshu_1_29_passive (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 7000
	if( a->play[b->buff.shenfen].die && b->buff.inti[0])
	{
		b->buff.inti[0] = 0 ;
		for ( int i = 1 ; i < 6 ; i ++ ) if ( i != b->buff.shenfen ) if (a->play[ i ].die != 1)
			add_buff_xitong(a, "", 3, 3, 3, "shenfen", i, "laiyuan", b->buff.laiyuan, "storey", 4); // 添加寒冷 
		b->buff.time = 1;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void collection_hanshu_1_29(){ // 留春
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, "死亡时向其他敌人添加寒冷" , 0, -1, 8, 
		"id", collection_size_len + 29, "position", 7000, "hanshu_buff", collection_hanshu_1_29_passive, "qingchu", 0, "zhengfu", -1, 
		"assemble", "be", "shenfen", j, "inti0", 1);
}

void collection_hanshu_1_32(){ // 开裂的束缚带
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, "攻击力降低" , 10, -1, 4, 
		"id", collection_size_len + 32, "qingchu", 0, "shenfen", j, "floati0", -0.07);
}

void collection_1_34_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 2000
	if ( b->buff.storey > 0 ) 
	{
		c->add_damage += 0.25;
		b->buff.storey --;
	}
	b->next->hanshu (a , b->next , c);
}
void collection_1_34_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 900
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if ( !c->dead && c->sum > 0 ) 
		add_buff_xitong(a, "增伤" , 14, -1, 5, 
		"buff", b->buff, "qingchu", 0, "shenfen", b->buff.shenfen, "storeymax", -1, 
		"hanshu_buff", collection_1_34_cause);
}
void collection_hanshu_1_34(){ // 
	add_buff_xitong(&assemble, "受伤时获得增伤" , 0, -1, 5, 
	"id", collection_size_len + 34, "position", 900, "zhengfu", 1, "hanshu_buff", collection_1_34_be, "assemble", "be");
}


//--------------------------------------------------------2级藏品--------------------------------------------------------------------------


void collection_2_1_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 1000
	b->next->hanshu (a , b->next , c);
	if ( ( c->type_damage == 1 ) && ( c->sum > 0 ) ) 
		add_bedamage ( a , c->target_damage , NULL , c->sum / 2 , 1 , 0 , 0); // 造成侵蚀损伤 
}
void collection_hanshu_2_1(){ // 侵蚀勋章
	add_buff_xitong(&assemble, "造成物伤时造成侵蚀损伤" , 0, -1, 5, 
	"id", collection_size_len * 2 + 1, "position", 1000, "zhengfu", 1, 
	"hanshu_buff", collection_2_1_cause_damage, "assemble", "cause");
}

void collection_hanshu_2_2_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 500
	b->next->hanshu (a , b->next , c);
	if ( ( c->type_damage == 2 ) && ( c->sum > 0 ) ) 
		add_bedamage ( a , c->target_damage , NULL , c->sum / 2 , 2 , 0 , 0); // 造成灼燃损伤 
}
void collection_hanshu_2_2(){ // 灼燃勋章
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, "受到法伤时受到灼燃损伤" , 0, -1, 6, 
		"id", collection_size_len * 2 + 2, "position", 500, "zhengfu", -1, "shenfen", j, 
		"hanshu_buff", collection_hanshu_2_2_cause_damage, "assemble", "be");
}

void collection_2_3_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 1000
	b->next->hanshu (a , b->next , c);
	if ( ( c->type_direct_damage == 1 ) && ( c->sum > 0 ) ) 
	{
		add_bedamage ( a , c->target_damage , NULL , c->sum / 2 , 3 , 0 , 0); // 造成损伤 
	}
}
void collection_hanshu_2_3(){ // 撕裂勋章
	add_buff_xitong(&assemble, "造成直伤时造成撕裂损伤" , 0, -1, 5, 
	"id", collection_size_len * 2 + 3, "position", 1000, "zhengfu", 1, 
	"hanshu_buff", collection_2_3_cause_damage, "assemble", "cause");
}

void collection_hanshu_2_4_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 500
	b->next->hanshu (a , b->next , c);
	if ( ( c->type_damage == 3 ) && ( c->sum > 0 ) ) 
		add_bedamage ( a , c->target_damage , NULL , c->sum , 0 , 0 , 0); // 造成损伤 
}
void collection_hanshu_2_4(){ // 神经勋章
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, "受到真伤时受到神经损伤", 0, -1, 6, 
		"zhengfu", -1, "id", collection_size_len * 2 + 4, "shenfen", j, "position", 500, 
		"hanshu_buff", collection_hanshu_2_4_cause_damage, "assemble", "be");
}

void collection_hanshu_2_5_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 500
	b->next->hanshu (a , b->next , c);
	if ( ( c->dot ) && ( c->sum > 0 ) ) 
		add_bedamage ( a , c->target_damage , NULL , c->sum * 2 , 4 , 0 , 0); // 造成损伤 
}
void collection_hanshu_2_5(){ // 凋亡勋章
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, "受到dot时受到凋亡损伤", 0, -1, 6, 
		"zhengfu", -1, "id", collection_size_len * 2 + 5, "shenfen", j, "position", 500, 
		"hanshu_buff", collection_hanshu_2_5_cause_damage, "assemble", "be");
}

void collection_hanshu_2_6_treatment(struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position = 500 受治疗提升 
	if( a->play[b->buff.shenfen].hp <= 0.2 ) c->magnification_ride ++;
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_2_6(){ // 国王套3
	add_buff_xitong(&assemble, "血量低于20%时受治疗提升", 0, -1, 5,
	"zhengfu", 1, "id", collection_size_len * 2 + 6, "position", 500, 
	"hanshu_buff", collection_hanshu_2_6_treatment, "assemble", "treatment");
}
void collection_hanshu_2_8_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 玩家回合开始 position = 85
	if( a->play[b->buff.shenfen].hp == 1 ) 
		add_buff_xitong(a, "屏障" , 23, -1, 6, 
		"buff", b->buff, "inti0", 1, "storey", live_enemy_number(a) + 1, "storeymax", 10, "qingchu", 0, "qingchu", 0);
	b->next->hanshu (a , b->next);
}
void collection_hanshu_2_8_treatment(struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position = 500 受治疗提升 
	if( a->play[b->buff.shenfen].hp == 1 ) c->magnification_ride ++;
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_2_8(){ // 魔王套3
	add_buff_xitong(&assemble, "玩家回合开始时获得屏障", 0, -1, 5,
	"zhengfu", 1, "id", collection_size_len * 2 + 8, "position", 85, 
	"hanshu_buff", collection_hanshu_2_8_attribute_huihe, "assemble", "begin");
	
	add_buff_xitong(&assemble, "血量满时受治疗提升", 0, -1, 5,
	"zhengfu", 1, "id", collection_size_len * 2 + 8, "position", 500, 
	"hanshu_buff", collection_hanshu_2_8_treatment, "assemble", "treatment");
}

void collection_hanshu_2_10_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 玩家回合进行 position = 4000
	if( a->huihe != b->buff.inti[0] && a->play[0].choose == 5 ) // 选择嗑药 
	{
		b->buff.inti[0] = a->huihe;
		print_all ("@s进入额外回合\n",a->play[0].name);
		a->play[0].additional.hanshu(a, &(a->play[0].additional)); // 进入额外回合
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void collection_hanshu_2_10(){ // 
	add_buff_xitong(&assemble, "使用药瓶后进入额外回合", 0, -1, 6,
	"zhengfu", 1, "id", collection_size_len * 2 + 10, "position", 4000, "inti0", -1, 
	"hanshu_buff", collection_hanshu_2_10_attribute_huihe, "assemble", "img");
}

void collection_2_13_assemble_huihe (struct assemble *a , struct attribute_huihe *b) { // position = 200
	if(b->buff.inti[0])
	{
		b->buff.inti[0] = 0;
		for ( int i = 1 ; i < 6 ; i ++ ) if (a->play[ i ].die != 1)
			add_cause_damage_max (a , tiqucanshu (a , i , 3) * a->play[i].hp * 0.3 , 1 , 0 , b->buff.shenfen , i , -1 , 3 , 0); // 当前血量30%的真伤 
	}
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next);
}
void collection_hanshu_2_13(){ // 羊皮卷
	add_buff_xitong(&assemble, collection2_name[13] , 0, 1, 5, 
	"id", collection_size_len * 2 + 13, "position", 200, "inti0", 1, 
	"hanshu_buff", collection_2_13_assemble_huihe, "assemble", "assemble_begin");
}

void collection_hanshu_2_14_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // 选择技能 
	b->next->hanshu (a , b->next); // a->play[ b->buff.laiyuan ].skills[ b->buff.skills ].inti
	if(b == NULL) return;
	int choose = a->play[b->buff.laiyuan].choose ;
	if( a->huihe != b->buff.inti[0] && a->play[b->buff.shenfen].choose == 0 )
	{
		b->buff.inti[0] = a->huihe ;
		
		add_buff_xitong(a, "攻击力增加" , 10, 1, 3, "buff", b->buff, "floati", 1, 0.4, "mark", 1);
		add_buff_xitong(a, "增伤" , 14, 1, 3, "buff", b->buff, "floati", 1, 0.4, "mark", 1);
	}
	else if( a->huihe != b->buff.inti[1] && a->play[b->buff.shenfen].choose == play_skillsmax - 1 )
	{
		b->buff.inti[1] = a->huihe ;
		add_buff_xitong(a, "攻击力降低" , 10, 1, 3, "buff", b->buff, "floati", 1, -0.4, "mark", 2);
		add_buff_xitong(a, "造成伤害降低" , 14, 1, 3, "buff", b->buff, "floati", 1, -0.4, "mark", 2);
	}
}
void collection_hanshu_2_14(){ // 朋克落德的问候
	add_buff_xitong(&assemble, collection2_name[14] , 0, 1, 5, 
	"id", collection_size_len * 2 + 14, "position", 900, "inti", 2, -1, -1,
	"hanshu_buff", collection_hanshu_2_14_attribute_huihe, "assemble", "chooseskills");
}
void collection_hanshu_2_18_attribute_huihe (struct assemble *a , struct attribute_huihe *b) { // position = 450 
	if(a->play[ b->buff.shenfen ].hp < 1) unit_hpmax_percentage (a , b->buff.shenfen , (1 - a->play[ b->buff.shenfen ].hp) * 0.1); // 10%已损失血量 
	b->next->hanshu (a , b->next);
}
void collection_hanshu_2_18(){ // 虚构机兵
//	仅血量不满时生效 
	add_buff_xitong(&assemble, "回合开始时回血" , 0, -1, 5, 
	"id", collection_size_len * 2 + 18, "position", 450, "zhengfu", 1, 
	"hanshu_buff", collection_hanshu_2_18_attribute_huihe, "assemble", "begin");
}

void collection_2_26_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 1000
	if(add_buff_xitong(a, "羊刀加功" , 10, 2, 3, 
	"buff", b->buff, "floati", 1, 0.025, "storeymax", 10) == 1)
	{
		int success = 0 ;
		struct parametersum *p2 = xunzhao_parametersum (& (a->play[b->buff.shenfen].parametersum[0]) , b->buff.id , 500 , &success ); 
		if (success && p2->buff.storey >= 10) add_buff_xitong(a, "羊刀增伤" , 14, 1, 2, "buff", b->buff, "floati", 1, 0.25);
	}
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_2_26(){ // 羊刀
	add_buff_xitong(&assemble, "羊刀" , 0, -1, 5, 
	"id", collection_size_len * 2 + 26, "position", 1000, "zhengfu", 1, 
	"hanshu_buff", collection_2_26_cause_damage, "assemble", "cause");
}

void collection_2_27_cause_damage (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 
	if(b->buff.storey > 0)
	{
		c->add_damage += 0.25 * b->buff.storey;
		b->buff.storey = 0 ;
	}
	b->next->hanshu (a , b->next , c);
}
void collection_2_27_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 1000
	b->next->hanshu (a , b->next , c);
	if(b == NULL) return;
	if(c->sum > 0)
	{ // cp2_27 系统增伤buff 
		add_buff_xitong(a, "下次造成伤害增加" , 14, 3, 4, 
		"buff", b->buff, "storeymax", -1, "hanshu_buff", collection_2_27_cause_damage, "assemble", "cause");
	}
}
void collection_hanshu_2_27(){ //  position = 1000 hou
	add_buff_xitong(&assemble, "受伤时获得增伤" , 0, -1, 5, 
	"zhengfu", 1, "id", collection_size_len * 2 + 27, "position", 1000, "hanshu_buff", collection_2_27_be, "assemble", "be");
}
void collection_2_28_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { //
	if(c->dot) c->reduce_damage *= 0.25;
	b->next->hanshu (a , b->next , c);
} // 减伤 
void collection_hanshu_2_28(){ //  position = 1000 
	add_buff_xitong(&assemble, "收到dot伤害降低" , 16, -1, 3, 
	"id", collection_size_len * 2 + 28, "hanshu_buff", collection_2_28_be, "qingchu", 0);
}
void collection_hanshu_2_29(){ // 迷迭香之拥
	for (int j = 1; j < 6; j ++)
	{
		add_buff_xitong(&assemble, collection2_name[29] , 11, -1, 4, "id", collection_size_len * 2 + 29, "qingchu", 0, "floati", 1, -0.2, "shenfen", j);
		add_buff_xitong(&assemble, collection2_name[29] , 13, -1, 4, "id", collection_size_len * 2 + 29, "qingchu", 0, "floati", 1, -0.1, "shenfen", j);
	}
}
void collection_hanshu_2_30(){ // 大静谧
	for (int j = 1; j < 6; j ++)
		add_buff_xitong(&assemble, collection2_name[30] , 13, -1, 4, "id", collection_size_len * 2 + 30, "qingchu", 0, "floati", 1, -0.2, "shenfen", j);
}

void collection_hanshu_2_31(){ // 苍白花冠
//	add_buff_xitong(&assemble, "" , 21, -1, 5, // position =
//	"zhengfu", 1, "id", collection_size_len * 2 + 31, "hanshu_buff", );
}

void collection_hanshu_2_32(){ // 遥乡之引
//	for (int j = 1; j < 6; j ++)
//	{
//		add_buff_xitong(&assemble, "" , 13, -1, , "id", collection_size_len * 2 + 30, "qingchu", 0, "floati", 1, 0.2);
//	}
}

void collection_hanshu_2_33(){ // 《拳经三问》
//	for (int j = 1; j < 6; j ++)
//	{
//		add_buff_xitong(&assemble, "" , 13, -1, , "id", collection_size_len * 2 + 30, "qingchu", 0, "floati", 1, 0.2);
//	}
}

void collection_hanshu_2_35(){
	
}

void collection_2_36_be(struct assemble *a , struct bedamage *b , struct bedamage_transfer *c){ // position = 1800
	b->next->hanshu (a , b->next , c);
	if(c->baofa) 
	add_buff_xitong(&assemble, "" , 16, 3, 4, 
	"qingchu", 0, "id", collection_size_len * 2 + 36, "floati", 1, 0.5); //减伤系统Buff 
}
void collection_hanshu_2_36(){ // 
//	add_buff_xitong(&assemble, "元素损伤爆发时获得减伤" , 0, -1, 5, // position = 1800 后检测 
//	"zhengfu", 1, "id", collection_size_len * 2 + 36, "position", 1800, "hanshu_buff", , "assemble", "bedamage");
}



void collection_3_1_assemble_huihe_end (struct assemble *a , struct attribute_huihe *b) { // position = 500
	if((a->huihe % 2) && b->buff.inti[0] != a->huihe)
	{
		b->buff.inti[0] = a->huihe;
		print_all ("蓝色档案藏品触发，@s 进入额外回合\n", a->play[b->buff.shenfen].name);
		a->play[b->buff.shenfen].additional.hanshu(a, &(a->play[b->buff.shenfen].additional)); // 进入额外回合
	}
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next);
}
void collection_hanshu_3_1(){ //
	add_buff_xitong(&assemble, collection3_name[1] , 0, -1, 5, 
	"id", collection_size_len * 3 + 1, "position", 500, "inti0", 0, 
	"hanshu_buff", collection_3_1_assemble_huihe_end, "assemble", "end");
}

void collection_hanshu_3_2(){ //
	for(int j = 1; j < 6; j++)
		add_buff_xitong(&assemble, collection3_name[2] , 15, -1, 7, 
		"id", collection_size_len * 3 + 2, "position", 1500, "inti2", 0x34, "floati0", float(2), "shenfen", j, "qingchu", 0, "inti1", 2
		); // 受到真伤*3 
}

void collection_hanshu_3_5_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // position = 2000
	if ( money > 0 ) c->add_damage += 0.07 * money / 5;
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_3_5(){ //
	add_buff_xitong(&assemble, collection3_name[5] , 14, -1, 3, 
	"id", collection_size_len * 2 + 5, "zhengfu", 1, "hanshu_buff", collection_hanshu_3_5_cause);
}

void collection_3_8_assemble_huihe_end (struct assemble *a , struct attribute_huihe *b) { // position = 4500
	for(int i = 0; i < a->play[b->buff.shenfen].skillsmax; i++) // 使cd大于0的技能减1cd 
		if(a->play[b->buff.shenfen].skills[i].cd > 0) a->play[b->buff.shenfen].skills[i].cd--;
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next);
}
void collection_3_8_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position = 500
	for(int i = 0; i < a->play[b->buff.shenfen].skillsmax; i++) 
		if(!a->play[b->buff.shenfen].skills[i].cd) c->magnification_ride += 0.2;
	b->next->hanshu (a , b->next , c);
}
void collection_hanshu_3_8(){ //
	add_buff_xitong(&assemble, collection3_name[8] , 0, -1, 4, 
	"id", collection_size_len * 3 + 8, "position", 4500, 
	"hanshu_buff", collection_3_8_assemble_huihe_end, "assemble", "end");
	
	add_buff_xitong(&assemble, collection3_name[8] , 13, -1, 3, 
	"id", collection_size_len * 3 + 8, "zhengfu", 1, "hanshu_buff", collection_3_8_parametersum);
}







void collection_description ( int id , int i ) { // 打印藏品id对应的技能描述，i表示是否详细描述 
	int value = id / collection_size_len - 1;
	id %= collection_size_len;
	
	if(i) big_broder();
	
	if(value == 0)
	{
		switch( id )
		{
			case 1: print_all("战斗开始时，若血量低于20%,则获得护盾和屏障\n");break; 
			case 2: print_all("血量低于20%,则获得50%减伤\n");break; 
			case 3: print_all("血量满时,提升50%双抗\n");break; 
			case 4: print_all("血量满时,拥有50%增伤\n");break; 
			case 5: print_all("战斗开始时，获得5层屏障\n");break; 
			case 6: print_all("战斗开始时，获得一个物理护盾\n");break; 
			case 7: print_all("战斗开始时，获得一个法术护盾\n");break; 
			case 8: print_all("经验获取效率增加25%\n");break; 
			case 9: print_all("战斗外使用药瓶时，回血效果翻倍\n");break; 
			case 10: print_all("根据回合数的奇偶性，拥有物理或法术增伤\n");break; 
			case 11: print_all("使技能携带数增加1，不能超过上限\n");break; 
//			case 12: print_all("血量低于50%,则获得50%减伤\n");break; 
//			case 13: print_all("血量满时,提升50%双抗\n");break; 
//			case 14: print_all("血量满时,拥有50%增伤\n");break; 
			case 15: print_all("第五天之前玩家获得易伤，之后获得减伤\n");break; 
			case 16: print_all("进入商店时，获得5块钱\n");break; 
			case 17: print_all("战斗结束后，若血量大于90%，则获得3块钱\n");break; 
			case 18: print_all("敌人触发元素损伤爆发时，玩家恢复血量\n");break; 
//			case 19: print_all("战斗外使用药瓶时，回血效果翻倍\n");break; 
//			case 20: print_all("根据回合数的奇偶性，拥有物理或法术增伤\n");break; 
//			case 21: print_all("战斗开始时，若血量低于20%,则获得护盾和屏障\n");break; 
			case 22: print_all("敌人血量降低4%，防御力降低8%\n");break; 
			case 23: print_all("敌人血量降低10%\n");break; 
			case 24: print_all("玩家受治疗效果提升20%\n");break; 
			case 25: print_all("玩家法抗增加5点，获得10%法术闪避\n");break; 
			case 26: print_all("获得15%物理闪避，触发时攻击力增加\n");break; 
			case 27: print_all("获得15%法术闪避，触发时攻击力增加\n");break; 
			case 28: print_all("敌人首次造成直伤降低90%\n");break; 
			case 29: print_all("敌人死亡时，其他获得4层寒冷\n");break; 
//			case 30: print_all("根据回合数的奇偶性，拥有物理或法术增伤\n");break; 
//			case 31: print_all("战斗开始时，若血量低于20%,则获得护盾和屏障\n");break; 
			case 32: print_all("敌人攻击力降低7%\n");break; 
//			case 33: print_all("血量满时,提升50%双抗\n");break; 
			case 34: print_all("玩家受到伤害后获得增伤\n");break; 
//			case 35: print_all("战斗开始时，获得5层屏障\n");break; 
//			case 36: print_all("战斗开始时，获得一个物理护盾\n");break; 
//			case 37: print_all("战斗开始时，获得一个法术护盾\n");break; 
//			case 38: print_all("经验获取效率增加25%\n");break; 
//			case 39: print_all("战斗外使用药瓶时，回血效果翻倍\n");break; 
			default: 
			print_all("还没写好哦\n");
		}
	}
	else if(value == 1)
	{
		switch( id )
		{
			case 1: print_all("玩家造成物理伤害时，附加50%伤害量的侵蚀损伤\n");break; 
			case 2: print_all("敌人受到法术伤害时，受到50%伤害量的灼燃损伤\n");break; 
			case 3: print_all("玩家造成直伤时，附加50%伤害量的撕裂损伤\n");break; 
			case 4: print_all("敌人受到真伤时，受到100%伤害量的神经损伤\n");break; 
			case 5: print_all("敌人受到dot伤害时，受到200%伤害量的凋亡损伤\n");break; 
			case 6: print_all("血量低于20%,受治疗量提升100%\n");break; 
			case 7: print_all("每次进入节点时，消耗血量并获得5块钱\n");break; 
			case 8: print_all("玩家回合开始时，若血满则获得屏障和受治疗提升\n");break; 
			case 9: print_all("每次进入节点时，若为满血，则获得3个药瓶\n");break; 
			case 10: print_all("每回合首次使用药瓶时，进入额外回合\n");break; 
			case 11: print_all("获得时，获得当前拥有藏品数量3倍的钱\n");break; 
			case 12: print_all("获得时，获得一半的钱\n");break; 
			case 13: print_all("进入战斗时，敌人受到30%血量的真伤\n");break; 
			case 14: print_all("使用第一个技能获得增伤和攻击力，使用最后一个则造成伤害降低和减功\n");break; 
			case 15: print_all("商店商品售价降低50%\n");break; 
			case 16: print_all("进入新的一天时，获得当前25%的钱\n");break; 
//			case 17: print_all("战斗结束后，若血量大于90%，则获得3块钱\n");break; 
			case 18: print_all("玩家回合开始时，恢复10已损失血量\n");break; 
			case 19: print_all("每次获得藏品时，获得3块钱\n");break; 
//			case 20: print_all("根据回合数的奇偶性，拥有物理或法术增伤\n");break; 
//			case 21: print_all("玩家造成物理伤害时，附加50%伤害量的侵蚀损伤\n");break; 
//			case 22: print_all("敌人受到法术伤害时，受到50%伤害量的灼燃损伤\n");break; 
//			case 23: print_all("玩家造成直伤时，附加50%伤害量的撕裂损伤\n");break; 
			case 24: print_all("进入非战斗节点时，获得3块钱\n");break; 
//			case 25: print_all("敌人受到dot伤害时，受到200%伤害量的凋亡损伤\n");break; 
			case 26: print_all("造成伤害时攻击力提升，叠加至最高10层获得增伤\n");break; 
			case 27: print_all("受到伤害后，下一次造成伤害增加\n");break; 
			case 28: print_all("玩家受到的dot伤害降低75%\n");break; 
			case 29: print_all("敌人生命上限降低10%，防御力降低20%\n");break; 
			case 30: print_all("敌人生命上限降低20%\n");break; 
			case 31: print_all("玩家受治疗效果提升，且每回合前几次额外提升\n");break; 
			case 32: print_all("战斗开始时随机选择一个技能，使用此技能时玩家恢复血量\n");break; 
			case 33: print_all("玩家每次释放技能后攻击力提升5%，可叠加20层\n");break; 
//			case 34: print_all("敌人受到真伤时，受到100%伤害量的神经损伤\n");break; 
			case 35: print_all("玩家回合结束时，使技能cd为1的技能cd归0\n");break; 
			case 36: print_all("玩家元素损伤爆发时，获得三回合50%减伤\n");break; 
//			case 37: print_all("战斗开始时，获得一个法术护盾\n");break; 
//			case 38: print_all("玩家回合开始时，若血满则获得屏障和受治疗提升\n");break; 
//			case 39: print_all("战斗外使用药瓶时，回血效果翻倍\n");break; 
			default: 
			print_all("还没写好哦\n");
		}
	}
	else
	{
		switch( id )
		{
			case 1: print_all("玩家奇数回合结束时，进入额外回合\n");break; 
			case 2: print_all("敌人受到真实伤害最终提升200%\n");break; 
//			case 3: print_all("玩家造成直伤时，附加50%伤害量的撕裂损伤\n");break; 
//			case 4: print_all("敌人受到真伤时，受到100%伤害量的神经损伤\n");break; 
			case 5: print_all("每玩家有一个冷却为0的技能玩家提升20%生命上限。玩家回合结束时，减少所有技能1cd\n");break; 
//			case 6: print_all("血量低于20%,受治疗量提升100%\n");break; 
//			case 7: print_all("每次进入节点时，消耗血量并获得5块钱\n");break; 
			case 8: print_all("每拥有5块钱，玩家获得7%增伤。进入非战斗节点时，获得当前10%的钱\n");break; 
//			case 9: print_all("每次进入节点时，若为满血，则获得3个药瓶\n");break; 
//			case 10: print_all("每回合首次使用药瓶时，进入额外回合\n");break; 
			default: 
			print_all("还没写好哦\n");
		}
	}
	
	
	if(i)wait_to_touch(); 
}
void collection_effect ( int value , int id ) { // 实现藏品效果  这样子上面的函数都可以设置为静态的  甚至可以直接将上面的函数去掉函数框直接丢进下面对应的 
	if(value == 0)
	{
//			case 1: collection_hanshu_1_1();break; 
//			case 2: collection_hanshu_1_2();break; 
//			case 3: collection_hanshu_1_3();break; 
//			case 4: collection_hanshu_1_4();break; 
//			case 5: collection_hanshu_1_5();break; 
//			case 6: collection_hanshu_1_6();break; 
//			case 7: collection_hanshu_1_7();break; 
//			case 8: collection_hanshu_1_8();break; 
//			case 9: collection_hanshu_1_9();break; 
//			case 10: collection_hanshu_1_10();break; 
		switch( id )
		{
			case 1: collection_hanshu_1_1();break; 
			case 2: collection_hanshu_1_2();break; 
			case 3: collection_hanshu_1_3();break; 
			case 4: collection_hanshu_1_4();break; 
			case 5: collection_hanshu_1_5();break; 
			case 6: collection_hanshu_1_6();break; 
			case 7: collection_hanshu_1_7();break; 
			case 8: break; 
			case 9: break; 
			case 10: collection_hanshu_1_10();break; 
			case 11: play_skills_max_zijia();break; 
			
			
			
			case 15: collection_hanshu_1_15();break; 
			case 16: break; 
			case 17: break; 
			case 18: collection_hanshu_1_18();break; 
			
			
			
			case 22: collection_hanshu_1_22();break; 
			case 23: collection_hanshu_1_23();break; 
			case 24: collection_hanshu_1_24();break; 
			case 25: collection_hanshu_1_25();break; 
			case 26: collection_hanshu_1_26();break; 
			case 27: collection_hanshu_1_27();break; 
			case 28: collection_hanshu_1_28();break; 
			case 29: collection_hanshu_1_29();break; 
			
			
			case 32: collection_hanshu_1_32();break; 
			
			case 34: collection_hanshu_1_34();break; 
			default: 
			print_all("还没写好哦\n");
		}
	}
	else if(value == 1)
	{
		switch( id )
		{
			case 1: collection_hanshu_2_1();break; 
			case 2: collection_hanshu_2_2();break; 
			case 3: collection_hanshu_2_3();break; 
			case 4: collection_hanshu_2_4();break; 
			case 5: collection_hanshu_2_5();break; 
			case 6: collection_hanshu_2_6();break; 
			case 7: break; 
			case 8: collection_hanshu_2_8();break; 
			case 9: break; 
			case 10: collection_hanshu_2_10();break; 
			case 11: 
				get_money((collection_sum[0] + collection_sum[1] + collection_sum[2]) * 3);
				break; 
			case 12: get_money(money / 2);break; 
			case 13: collection_hanshu_2_13();break; 
			case 14: collection_hanshu_2_14();break; 
			case 15: break; 
			case 16: break; 
//			case 17: collection_hanshu_2_17();break; 
			case 18: collection_hanshu_2_18();break; 
			case 19: break; 
//			case 20: collection_hanshu_2_20();break; 
//			case 21: collection_hanshu_2_21();break; 
//			case 22: collection_hanshu_2_22();break; 
//			case 23: collection_hanshu_2_23();break; 
			case 24: break; 
//			case 25: collection_hanshu_2_25();break; 
			case 26: collection_hanshu_2_26();break; 
			case 27: collection_hanshu_2_27();break; 
			case 28: collection_hanshu_2_28();break; 
			case 29: collection_hanshu_2_29();break; 
			case 30: collection_hanshu_2_30();break; 
			case 31: collection_hanshu_2_31();break; 
			case 32: collection_hanshu_2_32();break; 
			case 33: collection_hanshu_2_33();break; 
//			case 34: collection_hanshu_2_34();break; 
			case 35: collection_hanshu_2_35();break; 
			case 36: collection_hanshu_2_36();break; 
			
			
			default: 
			print_all("还没写好哦\n");
		}
	}
	else
	{
		switch( id )
		{
			case 1: collection_hanshu_3_1();break; 
			case 2: collection_hanshu_3_2();break; 
//			case 3: collection_hanshu_3_3();break; 
//			case 4: collection_hanshu_3_4();break; 
			case 5: collection_hanshu_3_5();break; 
//			case 6: collection_hanshu_3_6();break; 
//			case 7: collection_hanshu_3_7();break; 
			case 8: collection_hanshu_3_8();break; 
//			case 9: collection_hanshu_3_9();break; 
//			case 10: collection_hanshu_3_10();break; 
			
//	case 1: collection_hanshu_3_1();break; 
//	case 2: collection_hanshu_3_2();break; 
//	case 3: collection_hanshu_3_3();break; 
//	case 4: collection_hanshu_3_4();break; 
//	case 5: collection_hanshu_3_5();break; 
//	case 6: collection_hanshu_3_6();break; 
//	case 7: collection_hanshu_3_7();break; 
//	case 8: collection_hanshu_3_8();break; 
//	case 9: collection_hanshu_3_9();break; 
//	case 10: collection_hanshu_3_10();break;
			default: 
			print_all("还没写好哦\n");
		}
	}
}
