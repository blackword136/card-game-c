



//static int get_now_pool_id ( int *sum , int sum_i , int *p , int len_p , int *chance); // 在池子和概率池 获取池子(多个)id 具备刷新功能  用于技能和藏品 

void exchange_skill ( int ch , int choose_ch , int now ) ; // 明确更换技能 ch 要换的技能等级, choose_ch 要换的技能顺序 , now 被换的技能在玩家里的顺序


int pool_probability(int *chance, int len){ // 在概率池里选序号 在敌人随机生成也可以用到 
	int sum = 0, jieguo;
	for(int i = 0; i < len; i++) sum += chance[i];
	jieguo = rand() % sum + 1;
	sum = 0;
	for(int i = 0; i < len; i++)
	{
		sum += chance[i];
		if(jieguo <= sum) return i;
	}
	cuowu(10013);
	return len - 1;
}
void pool_add(int *num, int *num_chance, int *len, int id, int chance){ // 增加池子和概率池 的 id和概率 
	for(int i = 0; i < *len; i++) if(num[i] == id) 
	{
//		cuowu(10014);
		return;
	}
	num[*len] = id;
	num_chance[*len] = chance;
	(*len)++;
}
void pool_clear(int *num, int *num_chance, int *len, int id){ // 删除池子和概率池 的 id和概率 
	for(int i = 0; i < *len; i++) if(num[i] == id) 
	{
		num[*len - 1] += num[i];
		num[i] = num[*len - 1] - num[i];
		num[*len - 1] -= num[i];
		num_chance[*len - 1] += num_chance[i];
		num_chance[i] = num[*len - 1] - num_chance[i];
		num_chance[*len - 1] -= num_chance[i];
		(*len)--;
		return;
	}
//	cuowu(10015);
}
int pool_change(int *num, int *num_chance, int *len, int id, int chance){ // 改变已有概率的 
	for(int i = 0; i < *len; i++) if(num[i] == id) 
	{
		num_chance[i] = chance;
		return 1;
	}
	pool_add(num, num_chance, len, id, chance);
	return 0;
}

int keyboard_move_sw(char charp1, int *now, int max){ // sw上下移动，简化代码所用 返回值为0表示输入s/w 不能检测 charp1 为0的情况 
	if( charp1 >= '0' && charp1 < max + '0' && charp1 <= '9') // 根据3_10的要求 增加了输入数字选择 
	{
		int nowi = (charp1 - '0' + 9) % 10; // charp1 - '0' 原处于1~0 左移成 0~9 
		if(nowi > *now) charp1 = 's';
		else if(nowi < *now) charp1 = 'w';
		if(charp1 == 's') *now = (nowi - 1 + max) % max;
		else if(charp1 == 'w') *now = (nowi + 1) % max;
	}
	
	if ( charp1 == 'w' ) // 往上 
	{
		(*now) -- ;
		*now = ( *now + max ) % max ; 
	}
	else if ( charp1 == 's' ) // 往下 
	{
		(*now) ++ ;
		*now %= max ; 
	}
	else return charp1;
	return 0;
}
int keyboard_move_success_sw(char charp1, int *now, int max, int success_i[]){ // sw上下移动，简化代码所用 
	char charp2;
	for(int i = 0; i < max; i++) // 检测至少有一个选项可以选择 
		if(success_i[i]) break;
		else if(i == max - 1) 
		{
			cuowu(10016);
			return 0;
		}
	
	if( charp1 >= '0' && charp1 < max + '0' && charp1 <= '9' && success_i[(charp1 - '0' + 9) % 10]) // 根据3_10的要求 增加了输入数字选择 
	{
		int nowi = (charp1 - '0' + 9) % 10; // charp1 - '0' 原处于1~0 左移成 0~9 
		if(nowi > *now) charp1 = 's';
		else if(nowi < *now) charp1 = 'w';
		if(charp1 == 's') *now = (nowi - 1 + max) % max;
		else if(charp1 == 'w') *now = (nowi + 1) % max;
	}
	
	if ( charp1 == 'w' ) // 往上 
	{
		for (int i = *now - 1 + max; i > *now - 1; i--) if(success_i[i % max]) // 将for的前两项减去 *now 理解成从后到0的循环即可 
		{
			*now = i % max; 
			break;
		}
	}
	else if ( charp1 == 's' ) // 往下 
	{
		for (int i = *now + 1; i < *now + 1 + max; i++) if(success_i[i % max]) // 将for的前两项减去 *now 理解成从0到最的循环即可 
		{
			*now = i % max; 
			break;
		}
	}
	else return charp1;
	return 0;
}

static int get_now_pool_id ( int *sum , int sum_i , int *p , int len_p , int *chance){ // 在池子和概率池 获取池子(多个)id 具备刷新功能  用于技能和藏品 
// *p 为所需返回技能的数组 len_p 为所需返回技能个数 *sum为对应等级池子 sum_i为该池子长度 
	if ( !sum_i ) // 池个数为0 报错 
	{
//		print_all ("不对，@d级的储量不足", value + 1 );
//		cuowu(4);
		return -1;
	}
	else if ( p == NULL ) // 只需要返回一个
	{
		return sum[ pool_probability(chance, sum_i) ]; // 不管刷新，直接返回池id 
	}
//	else if ( len_p == 1 ) // 只需要返回一个
//	{
//		return sum[ pool_probability(chance, sum_i) ]; // 不管刷新，直接返回池id 
//	}
	else if ( sum_i <= len_p ) // 池子个数不够  池子个数小于等于需要返回的总个数 
	{
		for ( int i = 0 ; i < len_p ; i ++ ) p[ i ] = sum[ pool_probability(chance, sum_i) ];
	}
	else // 正常多选情况 
	{
		int p1[sum_i], p1_chance[sum_i], sum_p1 = sum_i; // 建立存储空间 
		for(int i = 0 ; i < sum_i ; i ++ ) p1[i] = sum[i], p1_chance[i] = chance[i]; // 赋值池子 sum 给 p1，防止修改原数据 ，通过对 p1 的数据修改实现刷新功能 
		// 现在开始不需要  sum chance sum_i  更换为 p1 p1_chance sum_p1
//		if ( p != NULL ) // 表示刷新
//		{
			for ( int j = 0 ; j < len_p ; j ++ ) // 过一遍p原有的数据 
				pool_clear(p1, p1_chance, &sum_p1, p[j]); // 寻找p已经有的数据 ，并在p1里剔除 
			if ( sum_p1 <= len_p ) // 删除后池子个数不够  池子个数小于等于需要返回的总个数 
			{
				for ( int i = 0 ; i < len_p ; i ++ ) p[ i ] = p1[ pool_probability(p1_chance, sum_p1) ];
				return p[0];
			}
//		}
//print_all("123  @d  @d  @d  @d  \n",len_p,sum_p1,p1_chance[0],p1[0]);
//getch();
		for ( int i = 0 ; i < len_p ; i ++ ) // 赋值 
		{
			int i2 = pool_probability(p1_chance, sum_p1) ;
			p[ i ] = p1[ i2 ];
			pool_clear(p1, p1_chance, &sum_p1, p1[ i2 ]);
		}
	}
	return p[0];
}
// 这个还未声明 

void event_execute_begin(){ // 事件节点函数 
	if(!event_pool_sum)
	{
		event_effect(1 + rand() % 4);
		return;
	}
	int id = event_pool[ pool_probability(event_chanse_pool, event_pool_sum) ];
	event_record[id] = 1;
	pool_clear(event_pool, event_chanse_pool, &event_pool_sum, id); // 清除池子里的 
	event_complete_sum++; // 记录完成事件次数加 1 
	event_effect(id); // 实现事件 
}

// 非必要技能id均指只有中间两位，最后一位的级别用 player_skills 获取，等级分开获取 
const char *play_skill_name ( int id , char *name ) { // 通过玩家技能id(4位) 对应的技能名字 复制到*name 并 返回对应的字符串地址 
	if ( name != NULL ) 
		strcpy (name , player_skills_name[ id / 1000 - 1 ][ ( id / 10 ) % 100 ]);
	return player_skills_name[ id / 1000 - 1 ][ ( id / 10 ) % 100 ];
}
static char replace_skill_bechoose ( int ch , int choose_ch ) { // 等级ch 顺序choose_ch  更换技能系统子界面 ， 在更换技能系统 和 获取技能后直接换 时使用 
	int now = 0 ; // 默认选第一个 
	while ( 1 )
	{
		big_broder(); // 有清屏 
		print_all("选择被换的技能。输入r可返回，输入z可详细查看技能\n");
		print_zi_toend ( -93 , -2 , -1 );
		int i_length[ play_skillsmax ] = { 0 } , i_width = width_now + 1 , i_ch[ play_skillsmax ] = { 0 } ; 
		// 由于选择只有上下，即每个选项横坐标相同，仅有纵坐标不同 所以只有纵向需要记录 
		for ( int i = 0 ; i < play_skillsmax ; i ++ ) // 遍历玩家的技能  提供选择被换技能的信息 
		{
			i_length[ i ] = length_now ; // 记录打印位置 和技能 
			print_all("    @d级技能: 级别@d : @s \n", playskills_now[i] / 1000, playskills_now[i] % 10,
			play_skill_name(playskills_now[i], NULL)) ; // playskills_now 打印玩家技能名称 
		}
		print_zi_toend ( -93 , -2 , -1 );
		int max = play_skillsmax ;
		while ( 1 )
		{
			char charp1 = jiantou ( i_width , i_length[ now ]); 
			if(!keyboard_move_sw(charp1, &now, max));
			else if ( charp1 == 13 ) // 换行 已选择完毕 退出选择 
			{
				int ch_befo = playskills_now[now] / 1000 - 1, id_befo = (playskills_now[now] / 10) % 100;
				exchange_skill ( ch , choose_ch , now ); // ch技能等级， choose_ch技能顺序， now玩家被换的技能位置 
				print_all ( "成功将技能 @s 换成 @s\n",
				player_skills_name[ ch_befo ][ id_befo ],
				player_skills_name[ ch ][ choose_ch ]) ; // 打印完成信息 
				wait_to_touch ();
				return charp1 ;
			}
			else if ( charp1 == 'z' )
			{
				play_skill_description ( playskills_now[ now ], 1 ) ;
				break; // 退出重新打印 
			}
			else if ( charp1 == 'r' || charp1 == 'x' ) return charp1 ; // r重新选技能 x退出 
		}
	}
}
void replace_skill_xitong (){ //更换技能系统 
	char charp1 ;
	while ( 1 )
	{
		big_broder(); // 有清屏 
		print_all("已进入技能更换系统。期间可输入x直接退出系统\n");
		print_all("输入ws上下，换行确定。可输入z可详细查看技能描述\n");
		int i_length[3] = { 0 } , i_width = width_now + 1, choose = 0 , now = 0 , max = 3; // i_length 记录打印位置 max = 3为技能等级最大为3  
		bool tishi = 0;
	// 由于选择只有上下，即每个选项横坐标相同，仅有纵坐标不同 所以只有纵向需要记录 
		print_zi_toend ( -93 , -2 , -1 );
		i_length[0] = length_now ; 
		print_all("    一级技能个数: @d \n", player_skills_sum[0]);
		i_length[1] = length_now ; 
		print_all("    二级技能个数: @d \n", player_skills_sum[1]);
		i_length[2] = length_now ; 
		print_all("    三级技能个数: @d \n", player_skills_sum[2]);
		print_zi_toend ( -93 , -2 , -1 );
		while ( 1 )
		{
			charp1 = jiantou ( i_width , i_length[ now ]); 
			if(!keyboard_move_sw(charp1, &now, max));
			else if ( charp1 == 13 ) // 换行
			{
				if ( player_skills_sum[ now ]) break ; // 已选择完毕 退出选择
				else if(!tishi) // 防止重复打印 
				{
					tishi = 1;
					print_all("目前没有该等级技能，不能选择\n");
				}
			}
			else if ( charp1 == 'x' ) return ; // 退出不干了 
		}
		int ch = now ; // ch 存储技能等级 上面这堆就是为了获取这个值 
		
		while ( 1 )
		{
			int choose_ch ; // 存储选择的技能 
			max = player_skills_sum[ ch ]; // 技能等级ch 的收集个数，作为数组长度 
// 由于选择只有上下，即每个选项横坐标相同，仅有纵坐标不同 所以只有纵向需要记录 
			 // ch 为0到2 数组长度，player_skills_quantity_max 为该等级技能个数 
			bool i_succes[ player_skills_quantity_max[ch] ] = { 0 } ; // i_succes 记录对应技能是否已被选 
			int i_ch[ max ] = { 0 } ; // i_ch 技能顺序 
			for ( int z = 0 ; z < play_skillsmax ; z ++ ) // 循环一下已选择技能 play_skillsmax:携带技能个数 
			{
				if ( playskills_now[ z ] / 1000 - 1 == ch ) // 找到
				{
					i_succes[ ( playskills_now[ z ] / 10 ) % 100 ] = 1 ; // i_succes 记录对应技能是否已被选 
				}
			} 
			now = 0 ; // 默认选第一个 
			int i_length[ max ] = { 0 } , i_width = width_now + 1 ; // i_length i_width 纵向横向位置 
			while ( 1 )
			{
				big_broder(); // 有清屏 
				print_all ( "目前选择 @d 级技能。输入r可返回选择技能等级\n", ch + 1 );
				if ( length - length_now < max + 1 ) // 计算纵向屏幕长度是否足够 
				{
					print_all ("警告，屏幕长度不够！");
					cuowu(10);
				}
				for ( int i = 1 , j = 0 ; j < max ; i ++ )  
				{
					if ( player_skills[ch][i]) // 如果技能 ch等级 i顺序 拥有(技能等级不为0) 
					{
						i_length[ j ] = length_now , i_ch[ j ] = i ; // 记录打印位置 和技能 
						print_all("    级别@d : @s ",player_skills[ch][i],player_skills_name[ch][i]);
						if ( i_succes[ i ]) print_all ( "(已选择)\n" );
						else open_new_line ( 0 ) ;
						j++ ;
					}
				}
				if ( length_now < length - 2 ) 
				{
					print_zi_toend ( -93 , -2 , -1 );
				}
				int jinggao = 0 ; // 选择已选择的不能重复选 
				while ( 1 )
				{
					charp1 = jiantou ( i_width , i_length[ now ]); 
					if(!keyboard_move_sw(charp1, &now, max));
					else if ( charp1 == 13 ) // 换行
					{
						if ( i_succes[ i_ch[ now ]]) 
						{
//							gotoxy ( width_now , length_now ) ;
							if ( !jinggao ) 
							{
								print_all ("该技能已选择，不能重复选择技能\n");
								jinggao = 1 ;
								wait_to_touch ();
								gotoxy ( width_now , length_now ) ;
								printf("                 ");
								gotoxy ( width_now , length_now ) ;
							}
						} 
						else break ; // 已选择完毕 退出选择 
					}
					else if ( charp1 == 'z' )
					{
						play_skill_description ( playskills_now[ now ], 1 ) ;
						break; // 退出重新打印 
					}
					else if ( charp1 == 'r' ) break ; // 重新选等级 
					else if ( charp1 == 'x' ) return ;
				}
				choose_ch = i_ch[ now ];  // ch 存储技能顺序 上面这堆就是为了获取这个值 
				if ( charp1 == 13 ) break ;
				if ( charp1 == 'r' ) break ; // 重新选等级 
			}
			if ( charp1 == 'r' ) break ; // 重新选等级 
			if ( charp1 == 13 ) // 换行 已选择完毕 开始选择被换的技能
			{
				// 将 等级ch 顺序choose_ch 的技能传递给 replace_skill_bechoose  获取被换的技能后 
				charp1 = replace_skill_bechoose ( ch , choose_ch ) ; // 开始获取要换的技能 
				if ( charp1 == 'x' ) return ;
				else if ( charp1 == 13 )
				{
					return ;
				}
			}
		}
	}
}
int get_now_skill ( int value , int *p , int len_p ) { //  *p 为所需返回技能的数组 len_p 为所需返回技能个数 value 表示0到2  获取(多个)随机技能 
//  返回对应等级的随机技能的id 选技能时的多选一 
//	int *sum = player_skills_pool[value]; // 指向技能池 
//	int sum_i = *player_skills_pool_max[value] ; // 通过value获取对应技能池的个数 
	int i = get_now_pool_id ( player_skills_pool[value] , *player_skills_pool_max[value] , p , len_p , player_skills_chance_pool[value]);
//for(int i = 0; i < len_p; i++) print_all("@d  ", p[i]);
//print_all("123123123\n");
//getch();
	if ( i == -1 ) // 技能池个数为0 报错 
	{
		print_all ("@d级技能的储量不足", value + 1 );
		cuowu(10012);
	}
	return i;
}
//void skill_pool_zijia (int value, int id){ // 在技能池里找到id将其自加(这是因为技能池与技能id顺序不一定是顺序的) 
//	player_skills[value][id] ++ ; // value 为0到2 
//	if(player_skills[value][id] == value + 1)// 是否为技能最大等级， 
//	{
//		pool_clear(player_skills_pool[value], player_skills_chance_pool[value], player_skills_pool_max[value], (value + 1) * 100 + id);
//		// 清除在池子和概率池的 
//	}
//	if ( player_skills[value][id] == 1 ) player_skills_sum[ id - 1 ] ++ ; // 新获取技能时，进行记录 // 如果是首次获得，增加获取技能个数++ 
//}
int get_skill ( int value , int id ) { // value 表示0到2 id 为顺序 两个参数需要都是有效值  获取技能的函数 
// id 为0表示随机获取，不为0表示获取对应技能 .返回获得技能的id
	id %= 100; // id只需要顺序，由于池子存储有等级，所以需要求余一下 
	int *p = &(player_skills[value][id]) ; // 获取该id的技能获取 
	if (!( id && *p < 3 - value )) // 判断等级是否已满(如果未获得，则*p=0也进入{}) 
	{
		//id为0表示随机获取技能 不为0表示获取对应技能，当对应技能升至满级时，改为获取相同等级的技能
		id = get_now_skill (value, NULL, 1) % 100;
		p = &(player_skills[value][id]);
	}
	
//	skill_pool_zijia (value, id); // 获取指定技能
	player_skills[value][id] ++ ; // value 为0到2 
	if(player_skills[value][id] == 3 - value)// 是否为技能最大等级， 
	{
		pool_clear(player_skills_pool[value], player_skills_chance_pool[value], player_skills_pool_max[value], (value + 1) * 100 + id);
		// 清除在池子和概率池的 
	}
	if ( player_skills[value][id] == 1 ) player_skills_sum[value] ++ ;
	
	int exchange = 1 ; // 表示是否更换技能，初始1表示需要 
	if ( *p != 1 )  // 不是初始获得 
	{
		for ( int i = 0 ; i < play_skillsmax ; i ++ ) // 检测玩家是否已选择该技能
		if ( ( playskills_now[ i ] / 1000 - 1 == value ) && ( ( playskills_now[ i ] / 10 ) % 100  == id ) ) // 找到了 
		{
			exchange_skill ( value , id , i ) ; // 进行玩家技能的修改
			exchange = 0 ; // 已更换技能后续不更换了 
			break ; // 退出 
		}
	}
	
	big_broder(); // 有清屏 
	if ( *p == 1 ) print_all("获得 @d 级技能 @s\n", value + 1 , player_skills_name[value][id]);
	else print_all("@d 级技能 @s 级别提升至 @d\n", value + 1 , player_skills_name[value][id], *p);
	
	// 提示是否更换新技能
	if ( exchange ) // 已更换技能后续不更换了 
	{
		int i = length_now ;
		print_all("是否更换新技能(输入换行确定，输入其他取消)\n");
		if ( length_now < i ) // 下一页了 
		{
			big_broder(); // 有清屏 
			print_all("是否更换新技能(输入换行确定，输入其他取消)\n");
		}
		if ( getch() == 13 ) replace_skill_bechoose ( value , id ) ; // p_13的又来 
	}
	else wait_to_touch ();
//	big_broder(); // 有清屏  最后清屏并打框 
	return id ;
}
void get_skill_choose ( int id[], int len ) { // 选择获得技能，兼具打印界面 一般 len = 1 或 3 .这里的id 为3位数  执行获取
	int now = 0 , value[len], j = 0;
	for(int i = 0; i < len; i++) value[i] = id[i] / 100 - 1, id[i] %= 100;
	while ( 1 )
	{
		big_broder(); // 有清屏 
		print_all("换行确定，输入z可详细查看技能\n");
		print_zi_toend ( -93 , -2 , -1 );
		
		int i_length[ len ] = { 0 } ;
		int width_begin_i = width_begin , length_now_i = length_now + 1 ; // 通过保存修改 width_begin width_end实现边框效果 
		width_begin += 4 ;
		width_now = width_begin ;
		gotoxy ( width_now , length_now ) ; 
		for ( int i = 0 ; i < len ; i ++ )
		{
			i_length[ i ] = length_now ;
			print_all ( "@d 级技能: @s", value[i] + 1 , player_skills_name[value[i]][id[i]] ) ;
			if ( player_skills[value[i]][id[i]]) // 这个技能有获得 
			{
				if ( player_skills[value[i]][id[i]] < 3 - value[ i ] ) // 未满级 
				{
					print_all ("(级别 @d)\n", player_skills[value[i]][id[i]] );
				}
				else
				{
					if ( value[ i ] == 2 ) print_all ("(该技能已获得)\n"); // 由于等级3的技能获得即满级所以不做满级提示 
					else print_all ("(该技能已满级)\n");
				}
			}
			else 
			{
				print_all (" 未获得\n"); 
			}
			
			play_skill_description ( id[i] + (value[i] + 1) * 100, j ) ; // 打印技能描述
			
			open_new_line ( -1 ) ; // 等效换行 
			open_new_line ( 0 ) ;
//			gotoxy ( width_begin_i , length_now ) ;
//			print_zi_toend ( -93 , -2 , -1 );
			if ( length_now_i > length_now )
			{
				printf("屏幕面积不足");
				cuowu(10);
			}
		}
		char charp1 ;
		while ( 1 )
		{
			charp1 = jiantou ( width_begin_i + 1 , i_length[ now ]); 
			if(!keyboard_move_sw(charp1, &now, len));
			else if ( charp1 == 13 ) // 换行
			{
				width_begin = width_begin_i ;
				get_skill ( value[ now ], id[ now ] ) ; // 获得技能 id[ now ]
				return ; // 已选择完毕 退出选择 
			}
			else if ( charp1 == 'z' )
			{
				play_skill_description ( playskills_now[ now ], 1 ) ; // 打印技能描述
				break; // 退出重新打印 
			}
		}
	}
}

// 开始藏品相关函数 
int get_now_collection ( int value , int *p , int len_p ) { // 获取 value(0到2)的新藏品id  获取(多个)随机藏品 
	int i = get_now_pool_id ( collection_pool[value] , *collection_pool_max[value] , p , len_p , collection_chance_pool[value]);
	if(i == -1)
	{
		print_all ("@d级藏品的储量不足", value + 1 );
		cuowu(4);
	}
	return i;
}
int get_collection ( int value , int id ) { // 获取指定藏品，内包含执行藏品的函数  获取藏品的函数 
// 获得藏品value表示等级0到2 id 为0表示随机获取，不为0表示获取对应藏品 顺序 ，返回获得藏品的id
	id %= collection_size_len; // 一样由于池子和只需要顺序 
	int *p = & collection[ value ][ id ];
	if ( !( id && ( *p ) == 0 ) ) 
	{
		//id为0表示随机获取技能 不为0表示获取对应，当对应拥有时，改为获取相同等级的
		id = get_now_collection ( value , NULL , 1 ) ; 
		p = & collection[ value ][ id ];
	}
//	collection_zijia (value, id); 
	collection[value][id] = 1 ; 
	pool_clear(collection_pool[value], collection_chance_pool[value], collection_pool_max[value], (value + 1) * collection_size_len + id);
	// 清除在池子和概率池的 
	collection_sum[value] ++ ; // 进行记录藏品 
	
	if(collection_2[19]) get_money(3); // 八三面骰
	
	print_all("获得@d级藏品：@s\n", value + 1, collection_name[ value ][ id ]);
	
	collection_effect( value , id ); // 根据 id 实现对应藏品的函数的及代码 
	
	wait_to_touch ();
//	big_broder(); // 有清屏  最后清屏并打框 
	return (value + 1) * collection_size_len + id ;
}
void get_collection_choose ( int id[], int len ) { // 选择获得藏品 已经确定好藏品了 一般 len = 1 或 3 .这里的id 为3位数  执行获取 
	int now = 0, value[len], j = 0;
	for(int i = 0; i < len; i++) value[i] = id[i] / collection_size_len - 1, id[i] %= collection_size_len ;
	while ( 1 )
	{
		big_broder(); // 有清屏 
		print_all("换行确定，输入z可详细查看藏品\n");
		print_zi_toend ( -93 , -2 , -1 );
		
		int i_length[ len ] = { 0 } ;
		int width_begin_i = width_begin , length_now_i = length_now + 1 ;
		width_begin += 4 ;
		width_now = width_begin ;
		gotoxy ( width_now , length_now ) ; 
		for ( int i = 0 ; i < len ; i ++ )
		{
			i_length[ i ] = length_now ;
			print_all ( "@d级藏品: @s", value[i] + 1, collection_name[value[i]][id[i]] ) ; // 打印藏品名字 
			
			collection_description ( id[i] + (value[i] + 1) * collection_size_len, j ) ; // 打印藏品描述
			
			open_new_line ( -1 ) ; // 等效换行 
			open_new_line ( 0 ) ;
			if ( length_now_i > length_now )
			{
				printf("屏幕面积不足");
				cuowu(10);
			}
		}
		char charp1 ;
		while ( 1 )
		{
			charp1 = jiantou ( width_begin_i + 1 , i_length[ now ]); 
			if(!keyboard_move_sw(charp1, &now, len));
			else if ( charp1 == 13 ) // 换行
			{
				width_begin = width_begin_i ;
				get_collection ( value[ now ], id[ now ] ) ; // 获得
				return ; // 已选择完毕 退出选择 
			}
			else if ( charp1 == 'z' )
			{
				collection_description ( playskills_now[ now ], 1 ) ; // 打印藏品描述
				break; // 退出重新打印 
			}
		}
	}
}
void get_rand_collection(){ // 按一定概率随机获得一个一级或二级藏品 
	if(collection_1_pool_max + collection_2_pool_max <= 0)
	{
		printf("藏品数量不足\n");
		cuowu(10017);
	}
	else
	{
		if(!collection_1_pool_max) get_collection(1, get_now_collection( 1 , NULL , 1));
		else if(!collection_2_pool_max) get_collection(0, get_now_collection( 0 , NULL , 1));
		else 
		{
			int value = !(rand() % 4);
			get_collection(value, get_now_collection(value, NULL, 1));
		}
	}
}
// 以上也在初始值声明了 

void commodity_produce(int **id, bool **buy_i, int **money_i, int len[], int sum[]){ // 商品生成或刷新 
	get_now_skill(0, id[0], len[0]);
	get_now_skill(1, id[1], len[1]);
	get_now_collection(0, id[2], len[2]);
	get_now_collection(1, id[3], len[3]);
//big_broder();
	for ( int i = 0 ; i < 4 ; i ++ ) for ( int j = 0 ; j < len[i] ; j ++ ) 
	{
		buy_i[i][j] = 0; // 初始设定未购买 
		switch(i) // 设定价格 
		{
			case 0: money_i[i][j] = 6; break;
			case 1: money_i[i][j] = 12; break;
			case 2: money_i[i][j] = 8; break;
			case 3: money_i[i][j] = 12; break;
		}
		// 可插入商店相关藏品 
//print_all("@d  @d  @d\n",i ,j, id[i][j]);
		if(collection_2[15]) money_i[i][j] /= 2; // 锈蚀的铁锤 
	}
//getch();
}
void shangdian(){ // 还在写 
	
	if(collection_1[16]) get_money(5);
	
//	如果已被打劫则文本提示后跳过 
	if(shangdian_dajie)
	{
		big_broder(); // 有清屏 生成边框 
		print_all("店主已经走了\n");
		print_all("（没有商品展示）\n");
		wait_to_touch();
		return;
	}
//	int len = 6;
//	1.消耗4块钱，恢复所有血量  之后选项递增 
//	 6块钱-1级技能 1
//	 12块钱-2级技能 2
//	 8块钱-1级藏品 3
//   12块钱-2级藏品 4
//	刷新 
//	打劫 仅限第4天及之后 
	int len[4] = {2, 1, 2, 1};
	int sum[4] = {len[0]};
	int refresh = 5; // 刷新商店所需消耗药瓶 
	for ( int i = 1 ; i < 4 ; i ++ ) sum[i] = sum[i - 1] + len[i];
	int **id = (int **)calloc(4, sizeof(int *));
	for ( int i = 0 ; i < 4 ; i ++ ) id[i] = (int *)calloc(len[i], sizeof(int));
	bool **buy_i = (bool **)calloc(4, sizeof(bool *));
	for ( int i = 0 ; i < 4 ; i ++ ) buy_i[i] = (bool *)calloc(len[i], sizeof(bool));
	int **money_i = (int **)calloc(4, sizeof(int *));
	for ( int i = 0 ; i < 4 ; i ++ ) money_i[i] = (int *)calloc(len[i], sizeof(int));
	commodity_produce(id, buy_i, money_i, len, sum);
	int i_length[20] = { 0 };
	int i_success[20]; // 为0表示已被选择 
	
	while(1) // 数据初始化已完成，开始购买界面的while循环 
	{
		for ( int i = 0 ; i < 20 ; i ++ ) i_success[i] = 1; // 是否可选，已购买或钱不足时不可选 
		int position = 0; // position 表示第几个，用于存储顺序 
		big_broder(); // 有清屏 生成边框 
		print_all("当前拥有@d块钱，@d药瓶，输入x退出，输入z可详细查看技能或藏品\n", money, potion); 
		
	if(day < 4) print_all("亲，买吗？（一个棕色头发的店员向你发出询问）\n");
	else if(day == 6) print_all("不用感到惊奇为什么我会在这里售卖，有人的地方就有交易，那个一个头戴铁桶的男人说到\n");
	else print_all("早上好中午好以及晚上好，我的朋友（一个头戴铁桶的男人向你问好）\n");
		
		print_zi_toend ( -93 , -2 , -1 );
		open_new_line ( -1 ) ; // 切换至行头 
		int width_begin_i = width_begin ; // 记录当前横向打印位置 
		int length_now_i = length_now + 1;
		width_begin += 4 ; // 使之后打印位置向右偏4格 
		width_now = width_begin ;
		gotoxy ( width_now , length_now ) ; 
		for ( int i = 0 ; i < 4 ; i ++ ) for ( int j = 0 ; j < len[i] ; j ++ ) // i = 0~3  j = len[i]迭代 
		{
			i_length[position] = length_now ;
			if(i <= 1)
			{
				int value_i = id[i][j] / 100 - 1, id_i = id[i][j] % 100;
				print_all("@d块: ",money_i[i][j]); 
//				print_all("级别@d : @s ",player_skills[value_i][id_i],player_skills_name[value_i][id_i]);
				print_all ( "@d 级技能: @s", value_i + 1 , player_skills_name[value_i][id_i] ) ;
				if ( player_skills[value_i][id_i]) // 这个技能有获得 
				{
					if ( player_skills[value_i][id_i] < 4 - value_i ) // 未满级 
					{
						print_all ("(级别 @d)", player_skills[value_i][id_i] );
					}
					else
					{
						if ( player_skills[value_i][id_i] == 2 ) print_all ("(该技能已获得)"); // 由于等级3的技能获得即满级所以不做满级提示 
						else print_all ("(该技能已满级)");
					}
				}
				else 
				{
					print_all (" 未获得"); 
				}
				if(money < money_i[i][j]) 
				{
					print_all(" 钱不足");
//					i_success[position] = 0;
				}
				else if(buy_i[i][j])
				{
					print_all(" 已购买");
					i_success[position] = 0;
				}
				open_new_line ( -1 ) ; // 切换至行头 
				play_skill_description ( (value_i + 1) * 100 + id_i, 0 ) ;
			}
			else
			{
				int value_i = id[i][j] / collection_size_len - 1, id_i = id[i][j] % collection_size_len;
				print_all("@d块: ",money_i[i][j]); 
				print_all ( "@d级藏品: @s ", value_i + 1, collection_name[value_i][id_i] ) ; // 打印藏品名字 
				if(money < money_i[i][j]) 
				{
					print_all(" 钱不足");
//					i_success[position] = 0;
				}
				else if(buy_i[i][j])
				{
					print_all(" 已购买");
					i_success[position] = 0;
				}
				open_new_line ( -1 ) ; // 切换至行头 
				collection_description ( (value_i + 1) * collection_size_len + id_i, 0 ) ; // 打印藏品描述
			}
			position++; 
			
			open_new_line ( -1 ) ; // 等效换行 
			open_new_line ( 0 ) ; // 等效换行 
//			gotoxy ( width_begin_i , length_now ) ;
//			print_zi_toend ( -93 , -2 , -1 );
			if ( length_now_i > length_now )
			{
				printf("屏幕面积不足");
				cuowu(10);
			}
		}
		i_length[position] = length_now ;
		print_all("消耗@d块钱，恢复所有血量", 4);
		if(player_hp == 1)
		{
			print_all(" 血量已满");
			i_success[position] = 0;
		}
		else if(money < 4) 
		{
			print_all(" 钱不足");
//			i_success[position] = 0;
		}
		open_new_line ( -1 ) ; // 切换至行头 
		open_new_line(0);
		position++; 
		
		i_length[position] = length_now ;
		print_all("刷新商店，需要消耗@d药瓶", refresh);
		if(potion < refresh) 
		{
			print_all(" 药瓶不足");
//			i_success[position] = 0;
		}
		open_new_line ( -1 ) ; // 切换至行头 
		open_new_line(0);
		position++; 
		
		if(day > 3)
		{
			i_length[position] = length_now ;
			print_all("尝试触摸商品?\n");
			position++; 
		}
		width_begin = width_begin_i; // 将横向打印位置置回 
		if ( length_now_i > length_now )
		{
			printf("屏幕面积不足");
			cuowu(10);
		}
//print_all("@d  123\n", position);
		// 界面和 position i_success 的初始化完成 
		int now = 0, max_i = position;
		char charp1;
		while ( 1 )
		{
			charp1 = jiantou ( width_begin_i + 1 , i_length[ now ]); 
			if(!keyboard_move_success_sw(charp1, &now, max_i, i_success));
			else if ( charp1 == 13 ) // 换行  按确定时 
			{
				if(!i_success[now]) continue; // 没钱爬 
				if(now < sum[3]) // 购买 
				{
					if(now < sum[1]) // 买技能 
					{
						int i1 = (now >= sum[0]); //表示技能等级 
						int i2 = now - i1 * sum[0]; // 顺序 
						
						if(buy_i[i1][i2]) continue; // 买过了 
						if(money >= money_i[i1][i2]) money -= money_i[i1][i2]; 
						else continue; // 没钱爬 
						
						buy_i[i1][i2] = 1;
    					get_skill ( i1, id[i1][i2] % 100 ); // 有清屏 
					}
					else // 买藏品 
					{
						int i1 = (now >= sum[2]) + 2; //表示技能等级 
						int i2 = now - sum[1] - (i1 - 2) * len[2]; // 顺序 
						
						if(buy_i[i1][i2]) continue; // 买过了 
						if(money >= money_i[i1][i2]) money -= money_i[i1][i2]; 
						else continue; // 没钱爬 
						
						buy_i[i1][i2] = 1;
    					get_collection ( i1 - 2, id[i1][i2] % collection_size_len ); // 有清屏 
						
					}
					break; // 刷新界面 
				} // 其他选项 
				else if(now == sum[3] && player_hp != 1) // 商品后第一个选项  1.回血 
				{
					if(money >= 4)
					{
						money -= 4;
						player_hp = 1;
					}
				}
				else if(now == sum[3] + 1) // 2.刷新商店 
				{
					if(potion >= refresh) 
					{
						potion -= refresh;
						refresh += 5;
						commodity_produce(id, buy_i, money_i, len, sum);
					}
					else continue; // 没钱爬 
					break; // 刷新界面 
				}
				else if(now == sum[3] + 2) // 3.大姐 
				{
					
				}
			}
			else if ( charp1 == 'z' ) // 查看详细技能或藏品 
			{
				if(now < sum[3])
				{
					if(now < sum[1]) // 技能 
					{
						int i1 = (now >= sum[0]); //表示技能等级 
						int i2 = now - i1 * sum[0]; // 顺序 
						play_skill_description ( id[i1][i2], 1 ) ;
					}
					else // 藏品 
					{
						int i1 = (now >= sum[2]); //表示藏品等级 
						int i2 = now - sum[1] - i1 * len[2]; // 顺序 
						collection_description ( id[i1 + 2][i2], 1 ) ;
					}
					break; // 刷新界面 
				}
			}
			else if ( charp1 == 'x' ) // 退出商店 
			{
				jiange(); 
				return ; 
			}
		}
	}
}

void safe_house(){ // 安全屋 
//	player_hp = 1; 
	big_broder ();
	print_all("一位友善的本地人的馈赠、一箱无人认领的货物，一个半埋在土里的保险箱、一大片损坏的工业残骸......\n");
	print_all("你获得了一件补给，最重要的是，它们是免费的。\n");
	print_all("获得一件收藏品\n");
	wait_to_touch();
	print_all("随机获得一件收藏品\n");
	get_rand_collection();
	print_all("天上掉馅饼的事情是存在的，别想那么多，欣然接受吧。\n");
	wait_to_touch();
}

void play_skills_max_zijia(){
	if(play_skillsmax >= 5) return;
	play_skillsmax++;
	print_all ( "技能携带数提升至 @d\n", play_skillsmax);
}

// 以下为文本或重复内容  并且在初始值定义就声明了 
void level_upgrade () { // 等级升级效果 
	print_all ( "玩家等级升级至 @d，血量回满\n",lv + 1 );
	wait_to_touch ();
	big_broder(); // 有清屏 
//	case 1: 1 3 技能 
//	case 2: 1 3
//	case 3: 2 1 技能
//	case 4: 1 3
//	case 5: 2 1 技能
//	case 6: 2 3
//	case 7: 2 3 技能
//	case 8: 2 3
//	case 9: 3 1
//[ 10 ] = { 10, 20, 30, 35, 40, 45, 50, 60, 70, 80 }
	switch ( lv )
	{
    	case 1: 
    	{
    		play_skills_max_zijia();
    		print_all ( "可选择一个一级技能获得\n" );
			wait_to_touch ();
    		int list[3] = { 0 } ;
			get_now_skill ( 0 , list , 3 ) ;
//print_all("@d  @d  @d  \n",list[0], list[1], list[2]);
//getch();
    		get_skill_choose ( list, 3 ); // 有清屏 
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	case 2: 
    	{
    		print_all ( "可选择一个一级技能获得\n" );
			wait_to_touch ();
    		int list[3] = { 0 } ;
			get_now_skill ( 0 , list , 3 ) ;
    		get_skill_choose ( list, 3 ); // 有清屏 
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	case 3: 
    	{
    		play_skills_max_zijia();
    		print_all ( "随机获得一个二级技能\n" );
			wait_to_touch ();
//    		int list[1] = { get_now_skill( 1 , NULL , 1) } ;
//    		get_skill_choose ( list, 1 ); // 有清屏 
    		get_skill(1, get_now_skill( 1 , NULL , 1));
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	case 4: 
    	{
    		print_all ( "可选择一个二级技能获得\n" );
			wait_to_touch ();
    		int list[3] = { 0 } ;
			get_now_skill ( 1 , list , 3 ) ;
    		get_skill_choose ( list, 3 ); // 有清屏 
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	case 5: 
    	{
    		play_skills_max_zijia();
    		print_all ( "随机获得一个二级技能\n" );
			wait_to_touch ();
//    		int list[1] = { get_now_skill( 1 , NULL , 1) } ;
//    		get_skill_choose ( list, 1 ); // 有清屏 
    		get_skill(1, get_now_skill( 1 , NULL , 1));
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	case 6: 
    	{
    		print_all ( "可选择一个二级技能获得\n" );
			wait_to_touch ();
    		int list[3] = { 0 } ;
			get_now_skill ( 1 , list , 3 ) ;
    		get_skill_choose ( list, 3 ); // 有清屏 
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	case 7: 
    	{
    		play_skills_max_zijia();
    		print_all ( "可选择一个二级技能获得\n" );
			wait_to_touch ();
    		int list[3] = { 0 } ;
			get_now_skill ( 1 , list , 3 ) ;
    		get_skill_choose ( list, 3 ); // 有清屏 
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	case 8: 
    	{
    		print_all ( "可选择一个二级技能获得\n" );
			wait_to_touch ();
    		int list[3] = { 0 } ;
			get_now_skill ( 1 , list , 3 ) ;
    		get_skill_choose ( list, 3 ); // 有清屏 
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	case 9: 
    	{
    		print_all ( "随机获得一个三级技能\n" );
			wait_to_touch ();
//    		int list[1] = { get_now_skill( 2 , NULL , 1) } ;
//    		get_skill_choose ( list, 1 ); // 有清屏 
    		get_skill(2, get_now_skill( 2 , NULL , 1));
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
    	default: 
    	{
			wait_to_touch ();
			player_hp = 1 ; // 血量回满
			player_att += 20 , player_dp += 5 , player_fakang += 2 , player_limhp += 50 ; //增加玩家基础属性 
			break;
		}
	}
	lv ++ ;
}
void get_exp ( float i ) { // 获得经验 
	exp += i ;
	
	float beilv = 1;
	if(collection_1[8]) beilv += 0.25; // 维多利亚“废铁”勋章
	
    print_all ( "经验增加 @f \n",i );
	while ( exp >= lever_exp[ lv - 1 ]) // 检测是否能升级 
	{
		exp -= lever_exp[ lv - 1 ]; 
		level_upgrade (); // 有lv ++ 
	}
}
void get_money ( float i ) { // 获得钱 
	money += i ;
    print_all ( "获得 @d 块钱\n", int(i));
//getch();
}
void get_potion ( float i ) { // 获得药瓶 
	potion += i ;
    print_all ( "获得 @d 瓶药瓶\n", int(i));
}

void play_skill_description ( int id , int i ) { // 打印玩家技能id对应的技能描述，i表示是否详细描述 
	int value, sk_value;
	if(id > 1000) sk_value = id % 10, value = id / 1000 - 1, id = (id / 10) % 100; // 4位数id，一般为玩家当前选择的技能 
	else value = id / 100 - 1, id %= 100, sk_value = player_skills[value][id] + 1; // 3位数id，目前一般用于获得前的展示，所以 sk_value要加1 
	
	if(i == 0)
	{
		if(value == 0)
		{
			switch( id )
			{
				case 1: 
					switch(sk_value)
					{
						case 1:print_all("对指定目标造成物理伤害\n");break;
						case 2:print_all("被动: 选择目标时此技能会发动追加攻击。此技能攻击时会添加易伤和减防\n");break;
						case 3:print_all("发动追加攻击获得飞黄，飞黄叠加到6层时强化下次此技能\n");break;
					}
					break; 
				case 2: 
					switch(sk_value)
					{
						case 1:print_all("对三名敌人造成物理伤害\n");break;
						case 2:print_all("造成直伤时此技能获得谜底，每层谜底使此技能造成伤害提升。此技能攻击血量低于一半敌人获得增伤\n");break;
						case 3:print_all("造成直伤时为敌人叠加解读，谜底和解读层数充足时此技能会造成额外效果\n");break;
					}
					break; 
				case 3: 
					switch(sk_value)
					{
						case 1:print_all("对指定敌人添加dot\n");break;
						case 2:print_all("首次释放获得额外回合，技能变为打三\n");break;
						case 3:print_all("持有此技能dot的敌人受到伤害和添加dot会额外叠加此技能dot\n");break;
					}
					break; 
				case 4: 
					switch(sk_value)
					{
						case 1:print_all("引爆指定目标的dot\n");break;
						case 2:print_all("技能额外打三与添加dot，且为指定目标添加受到dot伤害时治疗玩家伤害量25%\n");break;
						case 3:print_all("回合开始和释放此技能获得能量，能量达到5层使下次时释放此技能攻击所有敌人，并进入额外回合\n");break;
					}
					break; 
				case 5: 
					switch(sk_value)
					{
						case 1:print_all("使用技能恢复20%已损失最大生命值\n");break;
						case 2:print_all("技能治疗倍率提升至40%，且玩家回合开始时若血量低于一半，则触发一次治疗(存在cd)\n");break;
						case 3:print_all("受到伤害后若血量低于一半，也会触发治疗(也存在cd)，此技能治疗时为玩家添加受治疗提升50%，可叠加3层\n");break;
					}
					break; 
				case 6: 
					switch(sk_value)
					{
						case 1:print_all("攻击三名敌人，造成攻击力百分比的法术伤害和灼燃损伤\n");break;
						case 2:print_all("技能倍率提升，且此技能攻击前为目标添加受到损伤提升50%\n");break;
						case 3:print_all("被动:敌人触发灼燃爆发时，此技能触发一次追加攻击，并使强化下次释放此技能，并进入额外回合\n");break;
					}
					break; 
				case 7: 
					switch(sk_value)
					{
						case 1:print_all("没有主动效果，每过一回合玩家攻击力提升5%，可叠加20层\n");break;
						case 2:print_all("可释放此技能对敌人造成物理伤害，五回合后技能进入cd，期间不会再叠加攻击力且击杀敌人会减伤一层攻击力层数\n");break;
						case 3:print_all("技能叠加的攻击力增加，造成直伤时，此技能会额外对目标造成真伤\n");break;
					}
					break; 
				case 8: 
					switch(sk_value)
					{
						case 1:print_all("没有主动效果，受到直伤时，触发反击对敌人造成物理伤害\n");break;
						case 2:print_all("可主动释放技能对三名敌人造成物理伤害，并恢复攻击力一定百分比的血量\n");break;
						case 3:print_all("拥有能量，释放技能可消耗能量进入格挡并选择目标，受到目标直伤会触发一次强化反击\n");break;
					}
					break; 
				case 9: 
					switch(sk_value)
					{
						case 1:print_all("可选择其他一个技能，使用指定的技能时获得增伤和攻击力提升一回合\n");break;
						case 2:print_all("释放技能后进入额外回合，指定的技能造成直伤会为此技能叠加层数，达到8层时会触发追加攻击\n");break;
						case 3:print_all("拥有能量，释放技能可消耗能量进入格挡并选择目标，受到目标直伤会触发一次强化反击\n");break;
					}
					break;
				case 10: 
					switch(sk_value)
					{
						case 1:print_all("释放技能获得增伤和攻击力两回合\n");break;
						case 2:print_all("释放技能额外获得双抗提升，并清除玩家负面效果，根据玩家血量是否大于一半提升生命上限或获得护盾\n");break;
						case 3:print_all("释放技能可选择指定目标，延长目标可清除负面buff并添加易伤，延长玩家可清除正面buff并恢复血量\n");break;
					}
					break;
				default: 
				print_all("还没写好哦\n");
			}
		}
		else if(value == 1)
		{
			switch( id )
			{
				case 1: 
					switch(sk_value)
					{
						case 1:print_all("可选择指定目标使其防御力降低，释放技能造成物理伤害和侵蚀损伤\n");break;
						case 2:print_all("敌人侵蚀损伤爆发时会叠加一层物理易伤，此技能攻击血量低的敌人会触发一次追加攻击\n");break;
					}
					break; 
				case 2: 
					switch(sk_value)
					{
						case 1:print_all("没有主动效果，被动:拥有物法限伤，攻击力和增伤提升\n");break;
						case 2:print_all("被动: 玩家造成法术直伤会获得法术增伤。携带技能 宇宙CQC 百式 时，此技能可主动释放\n");break;
					}
					break; 
				case 3: 
					switch(sk_value)
					{
						case 1:print_all("没有主动效果，被动:玩家回合开始时，清除负面效果并对敌人造成法术弹射伤害，并附加伤害量百分比发灼燃损伤\n");break;
						case 2:print_all("被动: 损失血量后，恢复血量，此技能攻击前为目标添加法术易伤。携带技能 宇宙CQC 增强版 时，此技能可主动释放\n");break;
					}
					break; 
				case 4: 
					switch(sk_value)
					{
						case 1:print_all("向所有敌人添加炸弹，玩家回合开始时倒计时减1，到0时爆发造成眩晕和物理伤害\n");break;
						case 2:print_all("炸弹爆发额外造成侵蚀损伤，释放技能额外为敌人添加物理易伤\n");break;
					}
					break; 
				case 5: 
					switch(sk_value)
					{
						case 1:print_all("清除玩家负面效果，根据清除个数对敌人造成基础血量的法伤，提升双抗和回血\n");break;
						case 2:print_all("被动:玩家受到物法直伤会有一部分转化为损伤。释放此技能会清除损伤，并将清除损伤个数转化为层数。\n");break;
					}
					break; 
				case 6: 
					switch(sk_value)
					{
						case 1:print_all("释放技能对所有敌人造成攻击力凋亡损伤和真伤，且10回合玩家会回血，结束后此技能进入cd\n");break;
						case 2:print_all("技能期间获得生命上限提升和攻击力提升，且回血效果提升\n");break;
					}
					break; 
				case 7: 
					switch(sk_value)
					{
						case 1:print_all("造成弹射伤害和损伤\n");break;
						case 2:print_all("敌人损伤爆发会获得受到损伤提升，叠加到一定层数额外获得揭露易伤buff\n");break;
					}
					break; 
				case 8:  
					switch(sk_value)
					{
						case 1:print_all("对指定敌人造成物理伤害，若击杀则进入额外回合\n");break;
						case 2:print_all("被动:进入额外回合获得增伤。拥有此增伤此释放技能会造成两次攻击，此技能击杀会额外释放此技能\n");break;
					}
					break; 
				case 9: 
					switch(sk_value)
					{
						case 1:print_all("玩家损失血量和受到治疗会充能，充能可转化为特殊护盾。释放技能会损失血量，也可消耗特殊护盾造成法术伤害\n");break;
						case 2:print_all("被动:玩家生命上限提升，首次死亡会复活并获得充能。拥有特殊护盾玩家造成法伤会无视一定法抗\n");break;
					}
					break; 
				case 10: 
					switch(sk_value)
					{
						case 1:print_all("玩家损失血量会获得忆质，释放技能进入额外回合并获得至暗之谜，拥有时会消耗忆质触发追击对敌人造成法伤\n");break;
						case 2:print_all("被动:玩家生命上限提升。触发追击时玩家获得增伤\n");break;
					}
					break; 
				case 11: 
					switch(sk_value)
					{
						case 1:print_all("对指定敌人造成物理伤害和添加存档，存档: 敌人血量低于20%会触发一次斩杀，并提升玩家攻击力\n");break;
						case 2:print_all("每次触发斩杀后提升斩杀线，并使玩家额外获得增伤\n");break;
					}
					break; 
				case 12:   
					switch(sk_value)
					{
						case 1:print_all("被动:玩家释放其他技能此技能会追击一次。敌人受到物法伤害此技能会存储，释放技能对指定敌人造成存储量百分比的真伤，并进入额外回合\n");break;
						case 2:print_all("触发追击时此技能cd减1，并获得增伤。释放此技能也会触发一次追击\n");break;
					}
					break; 
				case 13:  
					switch(sk_value)
					{
						case 1:print_all("被动:玩家释放技能此技能会追击并添加易伤。敌人受到伤害此技能会存储，释放技能对指定敌人造成存储量百分比的真伤，并进入额外回合\n");break;
						case 2:print_all("触发追击的易伤会为所有敌人添加，释放技能获得增伤且消耗存储量击杀时此技能不进入cd\n");break;
					}
					break; 
				case 14: 
					switch(sk_value)
					{
						case 1:print_all("被动:根据此技能位置获得不同的增伤。释放技能对所有敌人添加受到损失增加，并进入额外回合\n");break;
						case 2:print_all("被动:敌人损失爆发时，根据损伤不用，此技能会触发不同效果\n");break;
					}
					break; 
				case 15: 
					switch(sk_value)
					{
						case 1:print_all("释放技能对所有敌人添加dot(可叠加4层)，并进入额外回合。此dot触发时，玩家攻击力提升一回合\n");break;
						case 2:print_all("dot可叠加至12层，达到4，8，12层时触发额外效果\n");break;
					}
					break; 
				case 16: 
					switch(sk_value)
					{
						case 1:print_all("释放技能并进入额外回合，随后若玩家当前选择的技能不处于cd时，再次释放选择的技能\n");break;
						case 2:print_all("拥有层数军工，军工达到6层释放此技能时，此次技能期间获得大量buff\n");break;
					}
					break; 
				default: 
				print_all("还没写好哦\n");
			}
		}
		else
		{
			switch( id )
			{
				case 1: print_all("被动:敌人被添加负面时此技能获得集真赤。达到9时，此技能会消耗集真赤造成更多伤害\n");break; 
				case 2: print_all("被动:燃烧层数充足可进入燃烧状态。释放技能造成攻击力百分比法伤和灼燃损伤\n");break; 
				case 3: print_all("被动:被添加负面时随机对敌人造成一次真伤。释放技能向所有敌人添加大量负面buff\n");break; 
				case 4: print_all("可消耗弹药对所有敌人造成物理伤害和眩晕。\n");break; 
				case 5: print_all("被添加可清除正面buff获得火种，可消耗12个火种进入只能使用此技能的状态\n");break; 
				case 6: print_all("被动:累计受到若干次伤害后触发追击。释放技能造成法伤，损失血量并恢复血量\n");break; 
				case 7: print_all("被动:受到伤害会获得增伤，朔望层数充足时进入转魄状态。释放技能可获得或消耗朔望，添加寒冷并造成物理伤害\n");break; 
				case 8: print_all("拥有减伤。释放技能造成真伤和撕裂损伤\n");break; 
				case 9: print_all("释放技能可斩杀处于眩晕的敌人，有投射可释放战术装备在敌人位置上，或释放两次技能。死亡时进入第二阶段并改变此技能\n");break; 
				case 10: print_all("拥有10个天使，释放技能选择天使使用\n");break; 
				default: 
				print_all("还没写好哦\n");
			}
		}
	}
	else
	{
		big_broder(); // 有清屏 
		if(value == 0)
		{
			switch( id )
			{
				case 1: 
					switch(sk_value)
					{
						case 1:print_all("对指定目标造成物理伤害\n");break;
						case 2:print_all("被动: 选择目标时此技能会发动追加攻击。此技能攻击时会添加易伤和减防\n");break;
						case 3:print_all("发动追加攻击获得飞黄，飞黄叠加到6层时强化下次此技能\n");break;
					}
					break; 
				case 2: 
					switch(sk_value)
					{
						case 1:print_all("对三名敌人造成物理伤害\n");break;
						case 2:print_all("造成直伤时此技能获得谜底，每层谜底使此技能造成伤害提升。此技能攻击血量低于一半敌人获得增伤\n");break;
						case 3:print_all("造成直伤时为敌人叠加解读，谜底和解读层数充足时此技能会造成额外效果\n");break;
					}
					break; 
				case 3: 
					switch(sk_value)
					{
						case 1:print_all("对指定敌人添加dot\n");break;
						case 2:print_all("首次释放获得额外回合，技能变为打三\n");break;
						case 3:print_all("持有此技能dot的敌人受到伤害和添加dot会额外叠加此技能dot\n");break;
					}
					break; 
				case 4: 
					switch(sk_value)
					{
						case 1:print_all("引爆指定目标的dot\n");break;
						case 2:print_all("技能额外打三与添加dot，且为指定目标添加受到dot伤害时治疗玩家伤害量25%\n");break;
						case 3:print_all("回合开始和释放此技能获得能量，能量达到5层使下次时释放此技能攻击所有敌人，并进入额外回合\n");break;
					}
					break; 
				case 5: 
					switch(sk_value)
					{
						case 1:print_all("使用技能恢复20%已损失最大生命值\n");break;
						case 2:print_all("技能治疗倍率提升至40%，且玩家回合开始时若血量低于一半，则触发一次治疗(存在cd)\n");break;
						case 3:print_all("受到伤害后若血量低于一半，也会触发治疗(也存在cd)，此技能治疗时为玩家添加受治疗提升50%，可叠加3层\n");break;
					}
					break; 
				case 6: 
					switch(sk_value)
					{
						case 1:print_all("攻击三名敌人，造成攻击力百分比的法术伤害和灼燃损伤\n");break;
						case 2:print_all("技能倍率提升，且此技能攻击前为目标添加受到损伤提升50%\n");break;
						case 3:print_all("被动:敌人触发灼燃爆发时，此技能触发一次追加攻击，并使强化下次释放此技能，并进入额外回合\n");break;
					}
					break; 
				case 7: 
					switch(sk_value)
					{
						case 1:print_all("没有主动效果，每过一回合玩家攻击力提升5%，可叠加20层\n");break;
						case 2:print_all("可释放此技能对敌人造成物理伤害，五回合后技能进入cd，期间不会再叠加攻击力且击杀敌人会减伤一层攻击力层数\n");break;
						case 3:print_all("技能叠加的攻击力增加，造成直伤时，此技能会额外对目标造成真伤\n");break;
					}
					break; 
				case 8: 
					switch(sk_value)
					{
						case 1:print_all("没有主动效果，受到直伤时，触发反击对敌人造成物理伤害\n");break;
						case 2:print_all("可主动释放技能对三名敌人造成物理伤害，并恢复攻击力一定百分比的血量\n");break;
						case 3:print_all("拥有能量，释放技能可消耗能量进入格挡并选择目标，受到目标直伤会触发一次强化反击\n");break;
					}
					break; 
				case 9: 
					switch(sk_value)
					{
						case 1:print_all("可选择其他一个技能，使用指定的技能时获得增伤和攻击力提升一回合\n");break;
						case 2:print_all("释放技能后进入额外回合，指定的技能造成直伤会为此技能叠加层数，达到8层时会触发追加攻击\n");break;
						case 3:print_all("拥有能量，释放技能可消耗能量进入格挡并选择目标，受到目标直伤会触发一次强化反击\n");break;
					}
					break;
				case 10: 
					switch(sk_value)
					{
						case 1:print_all("释放技能获得增伤和攻击力两回合\n");break;
						case 2:print_all("释放技能额外获得双抗提升，并清除玩家负面效果，根据玩家血量是否大于一半提升生命上限或获得护盾\n");break;
						case 3:print_all("释放技能可选择指定目标，延长目标可清除负面buff并添加易伤，延长玩家可清除正面buff并恢复血量\n");break;
					}
					break;
				default: 
				print_all("还没写好哦\n");
			}
		}
		else if(value == 1)
		{
			switch( id )
			{
				case 1: 
					switch(sk_value)
					{
						case 1:print_all("可选择指定目标使其防御力降低，释放技能造成物理伤害和侵蚀损伤\n");break;
						case 2:print_all("敌人侵蚀损伤爆发时会叠加一层物理易伤，此技能攻击血量低的敌人会触发一次追加攻击\n");break;
					}
					break; 
				case 2: 
					switch(sk_value)
					{
						case 1:print_all("没有主动效果，被动:拥有物法限伤，攻击力和增伤提升\n");break;
						case 2:print_all("被动: 玩家造成法术直伤会获得法术增伤。携带技能 宇宙CQC 百式 时，此技能可主动释放\n");break;
					}
					break; 
				case 3: 
					switch(sk_value)
					{
						case 1:print_all("没有主动效果，被动:玩家回合开始时，清除负面效果并对敌人造成法术弹射伤害，并附加伤害量百分比发灼燃损伤\n");break;
						case 2:print_all("被动: 损失血量后，恢复血量，此技能攻击前为目标添加法术易伤。携带技能 宇宙CQC 增强版 时，此技能可主动释放\n");break;
					}
					break; 
				case 4: 
					switch(sk_value)
					{
						case 1:print_all("向所有敌人添加炸弹，玩家回合开始时倒计时减1，到0时爆发造成眩晕和物理伤害\n");break;
						case 2:print_all("炸弹爆发额外造成侵蚀损伤，释放技能额外为敌人添加物理易伤\n");break;
					}
					break; 
				case 5: 
					switch(sk_value)
					{
						case 1:print_all("清除玩家负面效果，根据清除个数对敌人造成基础血量的法伤，提升双抗和回血\n");break;
						case 2:print_all("被动:玩家受到物法直伤会有一部分转化为损伤。释放此技能会清除损伤，并将清除损伤个数转化为层数。\n");break;
					}
					break; 
				case 6: 
					switch(sk_value)
					{
						case 1:print_all("释放技能对所有敌人造成攻击力凋亡损伤和真伤，且10回合玩家会回血，结束后此技能进入cd\n");break;
						case 2:print_all("技能期间获得生命上限提升和攻击力提升，且回血效果提升\n");break;
					}
					break; 
				case 7: 
					switch(sk_value)
					{
						case 1:print_all("造成弹射伤害和损伤\n");break;
						case 2:print_all("敌人损伤爆发会获得受到损伤提升，叠加到一定层数额外获得揭露易伤buff\n");break;
					}
					break; 
				case 8:  
					switch(sk_value)
					{
						case 1:print_all("对指定敌人造成物理伤害，若击杀则进入额外回合\n");break;
						case 2:print_all("被动:进入额外回合获得增伤。拥有此增伤此释放技能会造成两次攻击，此技能击杀会额外释放此技能\n");break;
					}
					break; 
				case 9: 
					switch(sk_value)
					{
						case 1:print_all("玩家损失血量和受到治疗会充能，充能可转化为特殊护盾。释放技能会损失血量，也可消耗特殊护盾造成法术伤害\n");break;
						case 2:print_all("被动:玩家生命上限提升，首次死亡会复活并获得充能。拥有特殊护盾玩家造成法伤会无视一定法抗\n");break;
					}
					break; 
				case 10: 
					switch(sk_value)
					{
						case 1:print_all("玩家损失血量会获得忆质，释放技能进入额外回合并获得至暗之谜，拥有时会消耗忆质触发追击对敌人造成法伤\n");break;
						case 2:print_all("被动:玩家生命上限提升。触发追击时玩家获得增伤\n");break;
					}
					break; 
				case 11: 
					switch(sk_value)
					{
						case 1:print_all("对指定敌人造成物理伤害和添加存档，存档: 敌人血量低于20%会触发一次斩杀，并提升玩家攻击力\n");break;
						case 2:print_all("每次触发斩杀后提升斩杀线，并使玩家额外获得增伤\n");break;
					}
					break; 
				case 12:   
					switch(sk_value)
					{
						case 1:print_all("被动:玩家释放其他技能此技能会追击一次。敌人受到物法伤害此技能会存储，释放技能对指定敌人造成存储量百分比的真伤，并进入额外回合\n");break;
						case 2:print_all("触发追击时此技能cd减1，并获得增伤。释放此技能也会触发一次追击\n");break;
					}
					break; 
				case 13:  
					switch(sk_value)
					{
						case 1:print_all("被动:玩家释放技能此技能会追击并添加易伤。敌人受到伤害此技能会存储，释放技能对指定敌人造成存储量百分比的真伤，并进入额外回合\n");break;
						case 2:print_all("触发追击的易伤会为所有敌人添加，释放技能获得增伤且消耗存储量击杀时此技能不进入cd\n");break;
					}
					break; 
				case 14: 
					switch(sk_value)
					{
						case 1:print_all("被动:根据此技能位置获得不同的增伤。释放技能对所有敌人添加受到损失增加，并进入额外回合\n");break;
						case 2:print_all("被动:敌人损失爆发时，根据损伤不用，此技能会触发不同效果\n");break;
					}
					break; 
				case 15: 
					switch(sk_value)
					{
						case 1:print_all("释放技能对所有敌人添加dot(可叠加4层)，并进入额外回合。此dot触发时，玩家攻击力提升一回合\n");break;
						case 2:print_all("dot可叠加至12层，达到4，8，12层时触发额外效果\n");break;
					}
					break; 
				case 16: 
					switch(sk_value)
					{
						case 1:print_all("释放技能并进入额外回合，随后若玩家当前选择的技能不处于cd时，再次释放选择的技能\n");break;
						case 2:print_all("拥有层数军工，军工达到6层释放此技能时，此次技能期间获得大量buff\n");break;
					}
					break; 
				default: 
				print_all("还没写好哦\n");
			}
		}
		else
		{
			switch( id )
			{
				case 1: print_all("被动:敌人被添加负面时此技能获得集真赤。达到9时，此技能会消耗集真赤造成更多伤害\n");break; 
				case 2: print_all("被动:燃烧层数充足可进入燃烧状态。释放技能造成攻击力百分比法伤和灼燃损伤\n");break; 
				case 3: print_all("被动:被添加负面时随机对敌人造成一次真伤。释放技能向所有敌人添加大量负面buff\n");break; 
				case 4: print_all("可消耗弹药对所有敌人造成物理伤害和眩晕。\n");break; 
				case 5: print_all("被添加可清除正面buff获得火种，可消耗12个火种进入只能使用此技能的状态\n");break; 
				case 6: print_all("被动:累计受到若干次伤害后触发追击。释放技能造成法伤，损失血量并恢复血量\n");break; 
				case 7: print_all("被动:受到伤害会获得增伤，朔望层数充足时进入转魄状态。释放技能可获得或消耗朔望，添加寒冷并造成物理伤害\n");break; 
				case 8: print_all("拥有减伤。释放技能造成真伤和撕裂损伤\n");break; 
				case 9: print_all("释放技能可斩杀处于眩晕的敌人，有投射可释放战术装备在敌人位置上，或释放两次技能。死亡时进入第二阶段并改变此技能\n");break; 
				case 10: print_all("拥有10个天使，释放技能选择天使使用\n");break; 
				default: 
				print_all("还没写好哦\n");
			}
		}
		wait_to_touch();
	}
}

void exchange_skill ( int ch , int choose_ch , int now ) { // 明确更换技能 ch 要换的技能等级0到2, choose_ch 要换的技能顺序 , now 被换的技能在玩家里的顺序位置 
//  没写一个新技能就要在这里加一个 
//print_all("123\n");
//getch();
	int p_lv = player_skills[ ch ][ choose_ch ];
	playskills_now[ now ] = ( ch + 1 ) * 1000 + choose_ch * 10 + p_lv ;
//	void (* p_playskills) (struct assemble *a , struct attribute *b , struct skills *c);
	if ( ch == 0 ) exchange_skill_1(choose_ch, p_lv, now);
	else if ( ch == 1 ) exchange_skill_2(choose_ch, p_lv, now);
	else if ( ch == 2 ) exchange_skill_3(choose_ch, p_lv, now);
//	playskills[ now ] = p_playskills ;
}

void cope_attribute ( struct attribute *x , int i ) { // 生成一格单位 i表示生成的位置 i为0 时表示生成玩家 
	struct attribute *p = & ( assemble.play[ i ]);
	*x = *p;
	x->shenfen = i ;
	x->shunxu = i;
	x->die = 0;
	if ( !i ) 
	{
		x->hp = player_hp ; //赋值玩家血量 
		strcpy (x->name , play_name);
		x->value[0] = player_att ; 
		x->value[1] = player_dp ; 
		x->value[2] = player_fakang ; 
		x->value[3] = player_limhp ; 
		x->skillsmax = play_skillsmax ;
		for ( int j = 0 ; j < 5 ; j ++ ) // 玩家技能的cd和position预先赋值 
		{
			x->skills[j].cd = 0 ;
			x->skills[j].position = j ;
			x->skills[j].showskills = playskills_NULL ; 
			x->skills[j].shenfen = 0 ;
		}
	}
	struct cause_damage *p1 = &p->cause ;
	struct cause_damage *x1 = &x->cause ;
	*x1 = *p1;//他妈的x和p谁赋值谁看好啊啊啊啊啊 
	while (p1->next != NULL) {
		p1 = p1->next ;
		x1->next = (struct cause_damage *) malloc (sizeof (struct cause_damage)); // 下地址 
		*(x1->next) = *p1 ; // 下地址的内容赋值 
		x1->next->prev = x1 ; //下地址的上地址 
		x1 = x1->next ;  // 下一个  
	}
	struct cause_damage *p2 = &p->be ;
	struct cause_damage *x2 = &x->be ;
	*x2 = *p2;
	while (p2->next != NULL) {
		p2 = p2->next ;
		x2->next = (struct cause_damage *) malloc (sizeof (struct cause_damage)); // 下地址 
		*(x2->next) = *p2 ; // 下地址的内容赋值 
		x2->next->prev = x2 ; //下地址的上地址 
		x2 = x2->next ;  // 下一个  
	}
	for ( int i = 0 ; i < 4 ; i ++ )
	{
		struct parametersum *p3 = &p->parametersum[ i ];
		struct parametersum *x3 = &x->parametersum[ i ];
		*x3 = *p3;
		while (p3->next != NULL) {
			p3 = p3->next ;
			x3->next = (struct parametersum *) malloc (sizeof (struct parametersum)); // 下地址 
			*(x3->next) = *p3 ; // 下地址的内容赋值 
			x3->next->prev = x3 ; //下地址的上地址 
			x3 = x3->next ;  // 下一个  
		}
	}
	struct parametersum *p4 = &p->treatment ;
	struct parametersum *x4 = &x->treatment ;
	*x4 = *p4;
	while (p4->next != NULL) {
		p4 = p4->next ;
		x4->next = (struct parametersum *) malloc (sizeof (struct parametersum)); // 下地址 
		*(x4->next) = *p4 ; // 下地址的内容赋值 
		x4->next->prev = x4 ; //下地址的上地址 
		x4 = x4->next ;  // 下一个  
	}
	struct beaddbuff *p5 = &p->beaddbuff ;
	struct beaddbuff *x5 = &x->beaddbuff ;
	*x5 = *p5;
	while (p5->next != NULL) {
		p5 = p5->next ;
		x5->next = (struct beaddbuff *) malloc (sizeof (struct beaddbuff)); // 下地址 
		*(x5->next) = *p5 ; // 下地址的内容赋值 
		x5->next->prev = x5 ; //下地址的上地址 
		x5 = x5->next ;  // 下一个  
	}
	struct bedamage *p6 = &p->bedamage ;
	struct bedamage *x6 = &x->bedamage ;
	*x6 = *p6;
	while (p6->next != NULL) {
		p6 = p6->next ;
		x6->next = (struct bedamage *) malloc (sizeof (struct bedamage)); // 下地址 
		*(x6->next) = *p6 ; // 下地址的内容赋值 
		x6->next->prev = x6 ; //下地址的上地址 
		x6 = x6->next ;  // 下一个  
	}
	struct attribute_huihe *p7 = &p->DoT ;
	struct attribute_huihe *x7 = &x->DoT ;
	*x7 = *p7;
	while (p7->next != NULL) {
		p7 = p7->next ;
		x7->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x7->next) = *p7 ; // 下地址的内容赋值 
		x7->next->prev = x7 ; //下地址的上地址 
		x7 = x7->next ;  // 下一个  
	}
	struct attribute_huihe *p8 = &p->begin ;
	struct attribute_huihe *x8 = &x->begin ;
	*x8 = *p8;
	while (p8->next != NULL) {
		p8 = p8->next ;
		x8->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x8->next) = *p8 ; // 下地址的内容赋值 
		x8->next->prev = x8 ; //下地址的上地址 
		x8 = x8->next ;  // 下一个  
	}
	struct attribute_huihe *p9 = &p->img ;
	struct attribute_huihe *x9 = &x->img ;
	*x9 = *p9;
	while (p9->next != NULL) {
		p9 = p9->next ;
		x9->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x9->next) = *p9 ; // 下地址的内容赋值 
		x9->next->prev = x9 ; //下地址的上地址 
		x9 = x9->next ;  // 下一个  
	}
	struct attribute_huihe *p10 = &p->end ;
	struct attribute_huihe *x10 = &x->end ;
	*x10 = *p10;
	while (p10->next != NULL) {
		p10 = p10->next ;
		x10->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x10->next) = *p10 ; // 下地址的内容赋值 
		x10->next->prev = x10 ; //下地址的上地址 
		x10 = x10->next ;  // 下一个  
	}
	struct attribute_huihe *p11 = &p->additional ;
	struct attribute_huihe *x11 = &x->additional ;
	*x11 = *p11;
	while (p11->next != NULL) {
		p11 = p11->next ;
		x11->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x11->next) = *p11 ; // 下地址的内容赋值 
		x11->next->prev = x11 ; //下地址的上地址 
		x11 = x11->next ;  // 下一个  
	}
	struct attribute_huihe *p12 = &p->chooseskills ;
	struct attribute_huihe *x12 = &x->chooseskills ;
	*x12 = *p12;
	while (p12->next != NULL) {
		p12 = p12->next ;
		x12->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x12->next) = *p12 ; // 下地址的内容赋值 
		x12->next->prev = x12 ; //下地址的上地址 
		x12 = x12->next ;  // 下一个  
	}
	struct attribute_huihe *p13 = &p->choosegoal ;
	struct attribute_huihe *x13 = &x->choosegoal ;
	*x13 = *p13;
	while (p13->next != NULL) {
		p13 = p13->next ;
		x13->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x13->next) = *p13 ; // 下地址的内容赋值 
		x13->next->prev = x13 ; //下地址的上地址 
		x13 = x13->next ;  // 下一个  
	}
	struct control *p14 = &p->control ;
	struct control *x14 = &x->control ;
	*x14 = *p14;
	while (p14->next != NULL) {
		p14 = p14->next ;
		x14->next = (struct control *) malloc (sizeof (struct control)); // 下地址 
		*(x14->next) = *p14 ; // 下地址的内容赋值 
		x14->next->prev = x14 ; //下地址的上地址 
		x14 = x14->next ;  // 下一个  
	}
	struct list *p15 = &p->list ;
	struct list *x15 = &x->list ;
	*x15 = *p15;
	while (p15->next != NULL) {
		p15 = p15->next ;
		x15->next = (struct list *) malloc (sizeof (struct list)); // 下地址 
		*(x15->next) = *p15 ; // 下地址的内容赋值 
		x15->next->prev = x15 ; //下地址的上地址 
		x15 = x15->next ;  // 下一个  
	}
}
void assemble_produce_foundation_1 ( struct assemble *p , int *emeny_id) { // 战斗总框架参数赋值 
	p->huihe = 1 ;
	p->collection_num = 0 ;
	p->potion = 0;
//	p->skills_num[0] = 0;
	p->assemble_money = 0 ;
	p->victory = 1 ;
	struct attribute_huihe *p1 = &assemble.begin ;
	struct attribute_huihe *x1 = &p->begin ;
	*x1 = *p1;
	while (p1->next != NULL) {
		p1 = p1->next ;
		x1->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x1->next) = *p1 ; // 下地址的内容赋值 
		x1->next->prev = x1 ; //下地址的上地址 
		x1 = x1->next ;  // 下一个  
	}
	struct attribute_huihe *p2 = &assemble.end ;
	struct attribute_huihe *x2 = &p->end ;
	*x2 = *p2;
	while (p2->next != NULL) {
		p2 = p2->next ;
		x2->next = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); // 下地址 
		*(x2->next) = *p2 ; // 下地址的内容赋值 
		x2->next->prev = x2 ; //下地址的上地址 
		x2 = x2->next ;  // 下一个  
	}
	struct showenemy *p3 = &assemble.showenemy ;
	struct showenemy *x3 = &p->showenemy ;
	*x3 = *p3;
	while (p3->next != NULL) {
		p3 = p3->next ;
		x3->next = (struct showenemy *) malloc (sizeof (struct showenemy)); // 下地址 
		*(x3->next) = *p3 ; // 下地址的内容赋值 
		x3->next->prev = x3 ; //下地址的上地址 
		x3 = x3->next ;  // 下一个  
	}
	struct showenemy *p4 = &assemble.assemble_beginbeaddbuff ;
	struct showenemy *x4 = &p->assemble_beginbeaddbuff ;
	*x4 = *p4;
	while (p4->next != NULL) {
		p4 = p4->next ;
		x4->next = (struct showenemy *) malloc (sizeof (struct showenemy)); // 下地址 
		*(x4->next) = *p4 ; // 下地址的内容赋值 
		x4->next->prev = x4 ; //下地址的上地址 
		x4 = x4->next ;  // 下一个  
	}
//		struct attribute play[ 6 ]; // 六个单位 
	 //生成玩家（还未生成技能） 
	for ( int i = 0 ; i <= 5 ; i ++ ) cope_attribute ( &p->play[i], i );
//	emeny_id[表示敌人人数][1~5]表示敌人id

	if ( emeny_id[0] <= 0 || emeny_id[0] > 5 ) cuowu(0);
	for ( int j = 1 ; j <= emeny_id[0]; j ++ ) create_enemy(emeny_id[j], p, j); // 敌人生成 
	for ( int i = emeny_id[0] + 1 ; i < 6 ; i ++ ) p->play[i].die = 1 ;
	for ( int i = 0 ; i < p->play[0].skillsmax ; i ++ )
		(*playskills[i]) (p , &(p->play[0]) , & (p->play[0].skills[i]));
}

//	如果可以的话，将这些纯文本(不用参数)存入txt，使用文件函数提取呢 
void jiange() { /*游戏间隔水的*/
//printf("\n当前玩家状态 血量%.2f%%，药瓶%d，等级%d，经验%.0f,钱%d" , player_hp * 1000 , potion , lv , exp , money);
//	展示成分 
    switch (1 + rand () % 34) 
	{
    	case 1: print_all ("\ntip:无聊的并不是这个世界!\n而是你变成了无聊的人啊!\n\n"); break; //3.56
    	case 2: print_all ("\ntip:不管是多么徒劳无功的事!\n它也会作为经验让人稳步成长的!\n\n"); break; //3.52
    	case 3: print_all ("\ntip:人生想要重来永远都不会太晚!\n\n"); break; //0.00
    	case 4: print_all ("\ntip:只要有心 无论何时人们都能改变!\n\n"); break; //21.50
    	case 5: print_all ("\ntip:重要的事有张有弛!\n跌宕起伏才是人生!\n\n"); break; //4.25
    	case 6: print_all ("\ntip:漫不经心的生活是无法缔造出回忆的!\n\n"); break; //2.52
    	case 7: print_all ("\ntip:正是一个夏天的回忆让人成长!\n\n"); break; //0.15
    	case 8: print_all ("\ntip:温柔有时候也是很残酷的!\n\n"); break; //2.47 最喜欢这一句 
    	case 9: print_all ("\ntip:正因为继承了先人的智慧!\n我们才能开拓美好的未来!\n\n"); break; //3.08
    	case 10: print_all ("\ntip:只有读过感人肺腑的故事!\n孩子们才能得到成长!\n\n"); break; //2.43
    	case 11: print_all ("\ntip:为了保证身体健康!每天都不能忘记漱口洗手!\n\n"); break; //3.48
    	case 12: print_all ("\ntip:我们人类身上 是有着无限可能性的!\n\n"); break; //3.58 第0找不到 
    	case 13: print_all ("\ntip:攻击是最好的防御!\n\n"); break; //0.02
    	case 14: print_all ("\ntip:相互信任之心才是这个世界上最宝贵的东西啊!\n\n"); break; //0.04
    	case 15: print_all ("\ntip:艺多不压身!\n\n"); break; //0.01
    	case 16: print_all ("\ntip:能够接受他人建议的人才能称之为真正的贤者!\n\n"); break; //0.06
    	case 17: print_all ("\ntip:有些事是不管再怎么徒劳都必须要去做的啊!\n\n"); break; //0.05
    	case 18: print_all ("\ntip:没有努力争取的人 是无法得到幸福的!\n\n"); break; //0.03
    	case 19: print_all ("\ntip:要给配角做特写!\n\n"); break; //2.24 第8也找不到喵 
    	case 20: print_all ("\ntip:人只有留下什么东西 才能成为永恒!\n\n"); break; //0.04
    	case 21: print_all ("\ntip:不要用脑子去书写!\n而是用心去描绘啊!\n\n"); break; 
    	case 22: print_all ("\ntip:回想起来\n每天只无所事事的活着!这样根本不算活着啊!\n\n"); break; 
    	case 23: print_all ("\ntip:人能够幻想的事情!其实全部都是有可能实现的啊!\n\n"); break; 
    	case 24: print_all ("\ntip:想要表达思念的话!不用言语是不行的啊!\n\n"); break; 
    	case 25: print_all ("\ntip:有时也要去追求一下沉默的美学吧~\n\n"); break; 
    	case 26: print_all ("\ntip:真正可怕的不是幽灵或怪物!而是人类本身啊!\n\n"); break; 
    	case 27: print_all ("\ntip:迷惑的时候,回头看看也是可以的哦.\n\n"); break; 
    	case 28: print_all ("\ntip:卷 卷 蛋糕卷\n\n"); break; 
    	case 29: print_all ("\ntip:重要的不是胜与败!而是是否努力过了!\n\n"); break; 
    	case 30: print_all ("\ntip:最喜欢起司蛋糕~草莓松饼蛋糕~\n\n"); break; 
    	case 31: print_all ("\ntip:没有力量伴随的正义!不能被称之为真正的正义!\n\n"); break; 
    	case 32: print_all ("\ntip:钱.是.在.世界上到处循环的东西啊!\n\n"); break; 
    	case 33: print_all ("\ntip:生活的基础就是吃吃吃~买东西也是超级重要的~!\n\n"); break; 
    	case 34: print_all ("\ntip:绝对评论飞过~会长评论飞过~!\n\n"); break; 
//    	case 35: print_all ("\ntip:!\n\n"); break;
//    	case 36: print_all ("\ntip:!\n\n"); break; 
//    	case 37: print_all ("\ntip:!\n\n"); break; 
//    	case 38: print_all ("\ntip:!\n\n"); break; 
	}
//	printf("战斗中点击t可进入菜单") ; 
	//有时候层数会提示一些信息 
	//触发amy结局后加点prts的语句 
	//某些情况下特定敌人出现频率会比较高 
//	Ciallo~(<·) 
//	Ciallo～（∠·ω＜ ）⌒☆
//	Ciallo ~（∠·ω＜）⌒☆
//	switch(1+rand()%13){
//		case 1:print_all("\ntip:持续伤害和真实伤害不受防御增伤减伤影响\n\n");break;
//		case 2:print_all("\ntip:防御力其实可以被减成负数（只要数值够的话）\n\n");break;
//		case 3:print_all("\ntip:战斗时基础属性增加或减少类型buff持续时间无限，且一般无法驱散（应该）\n\n");break;
//		case 4:print_all("\ntip:升级到2，4，7级时，可携带技能数会加1\n\n");break;
//		case 5:print_all("\ntip:每过一天，所有敌人的面板数据会增加\n\n");break;
//		case 6:print_all("\ntip:法术伤害不受防御力影响但仍受减伤和增伤影响\n\n");break;
//		case 7:print_all("\ntip:你知道吗，ASCLL码里可以用48表示字符'0'\n\n");break;
//		case 8:print_all("\ntip:一般情况下，每天第一个节点都只有战斗\n\n");break;
//		case 9:print_all("\ntip:‘tip’的意思是提示\n\n");break;
//		case 10:print_all("\ntip:一些事件需要消耗东西，如果没有仍选了会什么都没有输出或者选另一个\n\n");break;
//		case 11:print_all("\ntip:为什么一些数值的百分号是写在数字前的，因为我懒得改了\n\n");break;
//		case 12:print_all("\ntip:紧急作战敌人属性会增加，且更容易出现精英怪，不过报酬也更高哦\n\n");break;
//		case 13:print_all("\ntip:一般战斗可以逃跑，但是逃跑不是一种好选择哦，特别是没得跑的情况下\n\n");break;
//		/*case 14:print_all("\ntip:\n\n");break;*/
//		/*case 15:print_all("\ntip:\n\n");break;*/
//	}
	wait_to_touch();
}

//----------------------------------------------回收站--------------------------------------------------
/*
	else if ( len_p == 1 ) // 只需要返回一个
	{
		return sum[ rand() % sum_i ]; // 不管刷新，直接返回技能池id 
	}
	else if ( sum_i <= len_p ) // 技能池个数不够 
	{
		for ( int i = 0 ; i < len_p ; i ++ ) p[ i ] = sum[ i % sum_i ];
	}
	else
	{
		int p1[sum_i] , sum_p1 = sum_i; // 赋值技能池 sum 给 p1
		for(int i = 0 ; i < sum_i ; i ++ ) p1[i] = sum[i];
		
		if ( p != NULL ) // 表示刷新
		{
			for ( int j = 0 ; j < len_p ; j ++ ) // 踢出给的 *p 的数据
			for ( int i = 0 ; i < sum_p1 ; i ++ ) 
			{
				if( p1[i] == p[j] )
				{
					p1[ i ] += p1[ sum_p1 - 1 ], p1[ sum_p1 - 1 ] = p1[ i ] - p1[ sum_p1 - 1 ], p1[ i ] -= p1[ sum_p1 - 1 ]; // 将i换到最后 
					sum_p1 -- ; // 将总个数减1实现剔除
					break;
				}
			}
			if ( sum_i <= len_p ) // 技能池个数不够 
			{
				for ( int i = 0 ; i < len_p ; i ++ ) p[ i ] = sum[ i % sum_i ];
				return p[0];
			}
		}
		for ( int i = 0 ; i < len_p ; i ++ ) // 将多个赋值 
		{
			int i2 = rand() % sum_p1 ;
			p[ i ] = p1[ i2 ]; 
			p1[ i2 ] += p1[ sum_p1 - 1 ], p1[ sum_p1 - 1 ] = p1[ i2 ] - p1[ sum_p1 - 1 ], p1[ i2 ] -= p1[ sum_p1 - 1 ]; // 将i2换到最后 
			sum_p1 -- ; // 将总个数减1实现剔除已经被选的 
		}
	}
	return p[0];
*/
