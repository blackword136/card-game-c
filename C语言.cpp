# include<stdio.h>
# include<stdlib.h>
# include<ctype.h>
# include<windows.h>
# include<conio.h>
# include<time.h>
//# include<stdbool.h>
# include<stdarg.h>
//# include<string.h> // 这个库似乎包含在 windows里面，不使用这个库也行？ 



# include "初始值定义.c" // define count 下面所需的全局变量  一些需要先定义的函数  现在承担.h的作用 
# include "小游戏-2.1-生成.cpp" // 打印，屏幕相关函数 一些需要先定义的函数
# include "小游戏-2.1-战斗基础函数.cpp" // 战斗相关的基础函数 
# include "小游戏-2.1-战斗.cpp" // 简化战斗函数 
// 三个技能文件的函数除了初始添加函数 也都能静态修饰呢 骗你的，现在添加函数也能用静态修饰了  下面三个主要就最后一个函数 
# include "小游戏-2.1-玩家技能1.cpp" // 存储玩家一级技能函数 
# include "小游戏-2.1-玩家技能2.cpp" // 存储玩家二级技能函数
# include "小游戏-2.1-玩家技能3.cpp" // 存储玩家三级技能函数
# include "小游戏-2.1-藏品.cpp" 
# include "小游戏-2.1-敌人技能.cpp" // 存储敌人生成函数和技能函数 一样 
# include "小游戏-2.1-事件.cpp" // 事件节点的集合 
# include "数据计算.cpp" // 全局参数的计算和修改，技能,藏品 等 



//  cuowu(10018); //未添加 
int main(){
	
	game_produce_foundation_1 ();  // 游戏初始化 
//for (int j = 1; j < 6; j ++)
//{
//	add_buff_xitong(&assemble, "" , 13, -1, 4, 
//	"id", 114514, "shenfen", j, "qingchu", 0, "floati0", float(10));
//}
//	collection_hanshu_2_28(); 
//	collection_hanshu_2_29(); 
//	collection_hanshu_2_30(); 
getchar();
// 3_1 的死亡判定buff有两个  
playskills[0] = playskills3_8_1 ;
playskills[1] = playskills1_5_3 ;
////playskills[2] = playskills3_8_1 ;
////playskills[3] = playskills3_7_1 ;
play_skillsmax = 2 ;
//playskills_now[0] = 2062 , playskills_now[1] = 2052 , playskills_now[2] = 2072 ;
//player_skills_sum[1] = 4 ;
//player_skills2[4] = 1 ;
//player_skills2[5] = player_skills2[6] = player_skills2[ 7 ] = 2 ;
//get_skill( 2 , 204 );
//replace_skill_xitong();
//	srand(time(0));
srand(1);
	for ( day = 1 ; day <= 5 ; day ++ ) // 天数轮替 
	{
		produce_map_route ( day ); // 生成游戏路线 每 天/层 仅一次 
		produce_big_map ( 0 ) ;	// 打印地图 0 有 清屏 (初始打印地图) 
		
		
		
		while(1)
		{
			map_choose ( ) ; // 地图界面操作，aswd 进入等 
			if(game_over) return 0;
			else if(path_now_x >= path_length - 1) break; // 玩家当前探索节点等于最后节点 
		}
		
		big_broder () ; // 有清屏
		print_all ("第@d天结束\n",day);
		if(day == 3) // 23结局判断 
		{
			
		}
		
		if(collection_2[16]) get_money(money / 4); 
		
		wait_to_touch(); 
		
		for (int j = 1; j < 6; j ++)
		{
			add_buff_xitong(&assemble, "" , 13, -1, 6, 
			"id", 1919180, "shenfen", j, "qingchu", 0, "floati0", 0.2, "storey", day, "storeymax", -1);
			add_buff_xitong(&assemble, "" , 11, -1, 6, 
			"id", 1919180, "shenfen", j, "qingchu", 0, "floati0", 0.1, "storey", day, "storeymax", -1);
		}
//		getch();
	}
	
	gotoxy (0 , 27); 
//	for (int i = 0; i < width; i ++) printf ("￣"); //这玩意两字节 
	print_zi_toend ( -93 , -2 , width * 2 );
	gotoxy ( 1 , 9 ) ; 
	getchar();
}
void enemy_data_load ( int ttk_id , struct assemble *p ) { // 通过 ttk_id 进行战场数据的载入 
//	挑选具有攻击的敌人 
	int emeny_id[6] = { 1, -214};
//	int emeny_id[6] = { 4, -301, -302, -303, -306};
//	int emeny_id[6] = {0};
//	int emeny_id[6] = { 4, -208 , -209, -210, -212};
	
	if(ttk_id < 10) // 
	{
		if(ttk_id == 1) // 根据当前天数生成普通作战 
		{
			
		}
		if(ttk_id == 2) // 根据当前天数生成紧急作战 
		{
			
		}
		if(ttk_id == 9) // 根据当前天数生成boss战 
		{
			
		}
	}
	
	if(ttk_id > 100)
	{
		switch(ttk_id)
		{
			case 101:
			emeny_id[1] = -301; // 三层boss1 
			break;
			case 102:
			emeny_id[1] = -302; // 三层boss2
			emeny_id[2] = -303;
			break;
			case 103:
			emeny_id[1] = -306;  // 三层boss3
			break;
			case 104:
			emeny_id[1] = -304; // 立华奏 
			break;
			case 105:
			emeny_id[1] = -305; // 迷迭香 
			break;
			case 107:
			emeny_id[1] = -307; // 一结局 
			break;
		}
	}
	else if(ttk_id > 10)
	{
		switch(ttk_id)
		{
			case 11:
			emeny_id[1] = -304;
			break;
			case 12:
			emeny_id[1] = -305;
			break;
			case 13:
			emeny_id[1] = -306;
			break;
			case 14:
			emeny_id[1] = -301;
			break;
			
			case 21:
			emeny_id[1] = -304;
			break;
			case 22:
			emeny_id[1] = -304;
			break;
			case 23:
			emeny_id[1] = -304;
			break;
			case 24:
			emeny_id[1] = -304;
			break;
			case 25:
			emeny_id[1] = -304;
			break;
			
			case 31:
			emeny_id[1] = -304;
			break;
			case 32:
			emeny_id[1] = -304;
			break;
			case 33:
			emeny_id[1] = -304;
			break;
			case 34:
			emeny_id[1] = -304;
			break;
			case 35:
			emeny_id[1] = -304;
			break;
			case 36:
			emeny_id[1] = -304;
			break;
			
			case 41:
			emeny_id[1] = -304;
			break;
			case 42:
			emeny_id[1] = -304;
			break;
			case 43:
			emeny_id[1] = -304;
			break;
			case 44:
			emeny_id[1] = -304;
			break;
			case 45:
			emeny_id[1] = -304;
			break;
			case 46:
			emeny_id[1] = -304;
			break;
			
			case 51:
			emeny_id[1] = -304;
			break;
			case 52:
			emeny_id[1] = -304;
			break;
			case 53:
			emeny_id[1] = -304;
			break;
			case 54:
			emeny_id[1] = -304;
			break;
			case 55:
			emeny_id[1] = -304;
			break;
			case 56:
			emeny_id[1] = -304;
			break;
		}
	}
	else 
	{
		int pool_1[30] = {0}, pool_chance_1[30] = {0}, sum1 = 0;
		pool_add(pool_1, pool_chance_1, &sum1, -101, 100);
		for(int i = 3; i <= 9 ; i++) pool_add(pool_1, pool_chance_1, &sum1, -100 - i, 100);
		pool_add(pool_1, pool_chance_1, &sum1, -113, 100);
		pool_add(pool_1, pool_chance_1, &sum1, -115, 100);
		int pool_2[30] = {0}, pool_chance_2[30] = {0}, sum2 = 0;
		for(int i = 7; i <= 13 ; i++) pool_add(pool_2, pool_chance_2, &sum2, -200 - i, 100);
		
		switch(day)
		{
			case 1: 
//				emeny_id[1] = pool_1[pool_probability(pool_chance_1, sum1)];
//				if(!(rand() % (path_length - int(path_now_x)))) emeny_id[2] = pool_1[pool_probability(pool_chance_1, sum1)];
				break;
			case 2: 
				emeny_id[1] = pool_1[pool_probability(pool_chance_1, sum1)];
				emeny_id[2] = pool_1[pool_probability(pool_chance_1, sum1)];
				break;
			case 3: 
				if(rand() % 2)
				{
					emeny_id[1] = pool_1[pool_probability(pool_chance_1, sum1)];
					emeny_id[2] = pool_1[pool_probability(pool_chance_1, sum1)];
					emeny_id[3] = pool_1[pool_probability(pool_chance_1, sum1)];
				}
				else
				{
					emeny_id[1] = pool_2[pool_probability(pool_chance_2, sum2)];
				}
				break;
			case 4: 
				if(rand() % 2)
				{
					emeny_id[1] = pool_1[pool_probability(pool_chance_1, sum1)];
					emeny_id[2] = pool_1[pool_probability(pool_chance_1, sum1)];
					emeny_id[3] = pool_1[pool_probability(pool_chance_1, sum1)];
					emeny_id[4] = pool_1[pool_probability(pool_chance_1, sum1)];
					emeny_id[5] = pool_1[pool_probability(pool_chance_1, sum1)];
				}
				else
				{
					emeny_id[1] = pool_2[pool_probability(pool_chance_2, sum2)];
					emeny_id[2] = pool_2[pool_probability(pool_chance_2, sum2)];
				}
				break;
			case 5: 
				if(rand() % 2)
				{
					emeny_id[1] = pool_2[pool_probability(pool_chance_2, sum1)];
					emeny_id[2] = pool_1[pool_probability(pool_chance_1, sum1)];
					emeny_id[3] = pool_2[pool_probability(pool_chance_2, sum1)];
					emeny_id[4] = pool_1[pool_probability(pool_chance_1, sum1)];
					emeny_id[5] = pool_1[pool_probability(pool_chance_1, sum1)];
				}
				else
				{
					emeny_id[1] = pool_2[pool_probability(pool_chance_2, sum2)];
					emeny_id[2] = pool_2[pool_probability(pool_chance_2, sum2)];
					emeny_id[3] = pool_2[pool_probability(pool_chance_2, sum2)];
				}
				break;
		}
	}
	
	emeny_id[0] = 0;
	for(int i = 1; i < 6; i++) 
		if(emeny_id[i]) emeny_id[0]++;
	
	assemble_produce_foundation_1 ( p , emeny_id); // 复制战斗场地 
	
	// 紧急战斗等的场地额外效果在此时此处执行 
	
}
int ttk ( int ttk_id) { // 战斗函数  , struct assemble p , int *emeny_id
//  紧急战斗和一些特殊战斗以及boss战需要对 assemble p 进行数据修改，修改位置顺序要和数据初始生成 
	struct assemble p ;
	if(ttk_id == 1) // 普通战斗 
	{
		switch(day)
		{
			case 1:
				break;
			case 2:
				break;
			case 3:
				break;
			case 4:
				break;
			case 5:
				break;
			case 6:
				break;
			case 7:
				break;
		}
	}
	else if(ttk_id == 2) // 紧急战斗 
	{
		
	}
	else if(ttk_id == 9) // boss
	{
		if(day == 3) ttk_id = 101 + rand() % 2;
		else if(day == 5) ttk_id = 107;
	}
	enemy_data_load( ttk_id , &p ); // 战场数据的载入 
	
	
//	big_broder (); // 有清屏 
	int now = 0 , now_i = 0 ;
	char charp1 ;
while( 1 )
{
	big_broder ();
//	查看敌人信息，技能效果，有无场地额外效果
//	更换技能，嗑药 
//	逃跑？ 
 
	print_13 ( "输入T调节屏幕");
	text_interval (); 
	print_13 ( "输入C详细查看敌人");
	text_interval (); 
	print_13 ( "输入R更换技能\n");
	text_interval (); 
	print_13 ( "输入换行进入战斗\n");
	print_zi_toend ( -93 , -2 , -1 );
	int i_length[6] = { 0 } , i_width[6] = { 0 } , i_succes[6] = { 0 } ;
	for ( int j = 0 ; j < 6 ; j ++ ) 
	{
		i_length[ j ] = length_now ;
		i_width[ j ] = width_now ;
		if ( p.play[j].die && j != 0 ) i_succes[ j ] = 0 ;
		else
		{
			i_succes[ j ] = 1 ;
			print_13("    @s \n",p.play[j].name);  // 给箭头留空间 
		}
	}
	open_new_line ( -1 ) ;
	print_all(" 输入w/s更换目标\n");
	print_zi_toend ( -93 , -2 , -1 );
	print_character_toend ( '_' , -1 );
	gotoxy ( width_now , length_now ) ; 
	
//	紧急boss等特殊战斗时需要 需要打印额外信息 
	
	print_all (" @d:名称：@s | 生命值：@f | 攻击力：@f | 防御力:@f | 法抗：@f\n", now + 1, p.play[now].name, tiqucanshu (&p, now, 3) * p.play[now].hp,
	tiqucanshu (&p, now, 0) , tiqucanshu (&p, now, 1) , tiqucanshu (&p, now, 2) );
	print_all ("当前血量百分比：@f | 生命值上限：@f | 基础生命值：@f | 基础攻击力：@f | 基础防御力:@f | 基础法抗：@f\n", 
	p.play[now].hp, tiqucanshu (&p, now, 3) , p.play[now].value[3],p.play[now].value[0], p.play[now].value[1], p.play[now].value[2]);
	
	if(now > 0)
	{
		enemy_description(p.play[now].id, 0);//打印敌人简单描述 
	}
	
//	print_all (" @d:名称：@s | 当前血量百分比：@f | 生命值上限：@f | 基础生命值：@f | 基础攻击力：@f | 基础防御力:@f | 基础法抗：@f\n", now + 1, p.play[now].name,
//	p.play[now].hp, tiqucanshu (&p, now, 3) , p.play[now].value[3],p.play[now].value[0], p.play[now].value[1], p.play[now].value[2]);
	
	open_new_line ( -1 ) ; // 若打印指针不在开头，则换行 
	while (1) 
	{
		if ( now != now_i ) 
		{
			now_i = now ; 
			break ;
		}
		charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
		if(!keyboard_move_success_sw(charp1, &now, 1 + live_enemy_number(&p), i_succes));
		else
		{
			if ( charp1 == 't' ) 
			{
				screen_debug () ; // 调节屏幕
				break ;
			}
			else if ( charp1 == 'r' ) // 换技能 
			{
				game_end (&p);
				replace_skill_xitong () ;
				enemy_data_load( ttk_id , &p ); // 战场数据的载入 
				break ;
			}
			else if ( charp1 == 'c' ) 
			{
				enemy_description(p.play[now].id, 1);//打印敌人详细描述 
				break ;
			}
			else if ( charp1 == 13 ) break ; // 除了ad进入到这里后选了上面的就要清屏 
		}
	}
	if ( charp1 == 13 ) break ; // 除了ad进入到这里后选了上面的就要清屏 
}
	
	
	produce_big_broder_1 () ; //生成战斗边框 有清屏
	ttkimg = 1; 
	while (1) // 开始战斗 
	{
		p.begin.hanshu(&p , &p.begin);
		if ( p.play[0].die ) // 玩家死亡 
		{
			p.victory = 0 ; // 记录胜利归 0 
			break;
		}
		if ( p.escape == 1 ) // 选择逃跑
		{
			if ( kongzhipandaun ( &p , 0 ) == -1 ) // 且不处于控制时才能 
			{
				p.escape = 0; // 重置逃跑状态 
				print_all("受到控制效果，逃跑失败\n");
			}
			else // 成功逃跑 
			{
				p.victory = 0 ;  // 记录胜利归 0 
				break;
			} 
		}
		if ( !live_enemy_number(&p) ) break; // 敌人存活个数归0，战斗结束 
	} // 结束战斗 
	ttkimg = 0; 
	
	if ( p.victory ) 
	{
		print_all("战斗胜利\n");
		if(collection_1[17] && player_hp > 0.9) get_money(3); // 黑洞之阱
		if(collection_2[81]) player_att += 6, player_dp += 3, player_limhp += 30; // 无限续杯瓶
		if(collection_2[82]) player_att += 2, player_dp += 1, player_limhp += 10; // “应急食品”
	}
	else if ( p.escape == 1 ) 
	{
		print_all("逃跑成功\n");
	}
	player_hp = p.play[0].hp ; // 记录玩家血量 
	if(player_hp <= 0) 
	{
		print_all("玩家血量低于0，游戏失败\n");
		game_over = 1;
	}
	
//	print_all("随机获得一个藏品\n"); 
//	get_rand_collection();
	
	if ( p.victory )
	{
		float beilv = 1;
		if ( p.difficult ) beilv *= 1.5 ; // 紧急战斗数值*1.5 
		get_exp ( att_exp[ day ] * beilv ) ;
		get_potion ( att_potion[ day ] * beilv + p.potion) ;
		get_money ( att_money[ day ] * beilv + p.assemble_money) ;
		while(p.collection_num)
		{
			print_all("随机获得一件收藏品\n");
			get_rand_collection();
			p.collection_num--;
		}
	}
	game_end (&p); // 清除内存 
	
	if(ttk_id >= 100)
	{
		print_all("随机获得一个三级藏品\n"); 
		get_collection(2, get_now_collection(2, NULL, 1));
	}
	
	wait_to_touch ();
	return game_over;
}


//main(){
////	printf("Ciallo ~（∠·ω＜）⌒☆");
//	game_produce_foundation_1 ();
//	
//	getch();
//	// 将 assemble 的数据复印到 p 
//	// “手动” 输入敌人数据
//	// 输入玩家数据和技能数据  
//	// （ 输入额外参数，藏品，紧急buff等 ） 
////big_broder ();
////gotoxy ( 1 , 1 ) ;
////	for ( int i = 0 ; i < width - 1 ; i ++ ) printf ( "￣" ) ; //这玩意两字节 	
////gotoxy ( 1 , 2 ) ;
////	for( int i = 0 ; i < width * 2 - 2 ; i ++ ) printf( "_" ) ; // 这玩意一字节 
//
//	struct assemble p ;
//	int emeny_id[6] = { 5 , -106 , -106 , -101 , -103 , -105 };
//	assemble_produce_foundation_1 ( &p , emeny_id);
//	
//	
//	playskills2_2_1 (&p , &(p.play[0]) , & (p.play[0].skills[0]));
//	playskills2_5_2 (&p , &(p.play[0]) , & (p.play[0].skills[1]));
//	playskills2_8_2 (&p , &(p.play[0]) , & (p.play[0].skills[2]));
//	p.play[0].skillsmax=3;
////	printf("%d  \n",p.play[0].skills[0].id);
////	getch();
////	struct attribute_huihe * p1 = &p.play[0].begin;
////		while(p1 ->next!= NULL) {
////	printf("%d   \n",p1->buff.position );
////		p1 = p1->next;
////		if(p1 != NULL)printf("114514  %d  \n",p1->buff.skills);
////		else printf("321321321   \n");
//////	if ( p1->buff.position == 100) 
////	}
////	getch();
//	
//	produce_big_broder_1 () ; //生成战斗边框
//	while (1){
//		p.begin.hanshu(&p , &p.begin);
//		if ( p.play[0].die ) break;
//		if ( p.play[1].die + p.play[2].die + p.play[3].die + p.play[4].die + p.play[5].die == 5 ) break;
//	}
//	print_all("战斗胜利\n");
//}  

//int * get_play_skill_level ( int id ) { // 通过id 返回玩家对应技能的获取等级 的数值 的地址 
////	if ( id < 1000 || id > 10000 || )
//	return & ( player_skills[ id / 1000 - 1 ][ ( id / 10 ) % 100 ]) ;
//}

// 花了周一周二(+周三周四)两+2天才写完沟槽的print 

//int map_jiantou_x ( int weizhix ) {
//	return ( length_now + 2 + weizhix * 20 ) ;
//}
//int map_jiantou_y ( int weizhix , int weizhiy ) {
//	return ( (length_now + 2 + 2 + (4 - zongxiang[weizhix]) * (4 - zongxiang[weizhix])) + (6 + 2 * ( 4 - zongxiang[weizhix])) * weizhiy ) ;
//}
//int menu_produce_map ( char charp1 ) {
//
//}

	
	//struct assemble p = assemble ;
	// 将 assemble 的数据复印到 p 
	// “手动” 输入敌人数据
	// 输入玩家数据和技能数据  
	// （ 输入额外参数，藏品，紧急buff等 ） 
//	while ( 0 ) {
//		// 展示回合
//		// 玩家回合
//		// 判定游戏结束
//		// 五个敌人回合
//		// 判定游戏结束 
//	}

//void hanshu_1 (  ) {
//	for ( int i = 0 ; i < width + 2 ; i ++ ) {
//		screen[0][ i ] = 1 ;
//		screen[ length + 1 ][ i ] = 1 ;
//	}
//	for ( int i = 0 ; i < length + 2 ; i ++ ) {
//		screen[ i ][0] = 1 ;
//		screen[ i ][ width + 1 ] = 1 ;
//	}
//	
//} 
//void hanshu_2 ( ) {
//	for ( int i = 0 ; i < width*2 ; i ++ ) printf("_") ; 
//}
//	printf ( "  __________  " ) ;
//	printf ( " /          \ " ) ; 
//	printf ( "|   111111   |" ) ; 
//	printf ( " \          / " ) ; 
//	printf ( "  ￣￣￣￣￣  " ) ;



