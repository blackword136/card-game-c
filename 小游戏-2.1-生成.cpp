// 血量:100% 药瓶:100 钱:10000 等级:10 经验:100/100 输入M进入菜单(63个字节)  
//// 游戏屏幕宽度最大 78*2=156 ，最小 ？ 每次打印输出最多附带5个参数 
//int width_begin = 0 , width_end = 156 ; // 下一行新开始打印位置，最大打印位置的下一个 
//float exp = 0 , lv = 1 ; // 当前经验 , 等级(初始为1) 
//char play_name[40] = {"玩家"}; 
//int day = 1 , yaoping = 10 , money = 0 , play_skillsmax = 1 ; // 天数，药瓶 钱 

void gotoxy(int x,int y){
	COORD pos;
	pos.X =x;
	pos.Y =y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),pos);
}
void color(int c){
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),c);
}
//static float cpmpare_float ( const void *a, const void *b ) { // 这是啥 
//	return (*(float *) a - *(float *) b);
//}
void cuowu(int i){ printf(" %d出错\n",i); getchar();} // 检测代码错误工具 
char wait_to_touch() {
	print_all("输入任意键继续\n");
	return getch();
}
//void print_character_toend ( char c ) { // 从当前位置横向打印 'c' 到底线 最后换行 一般c=_ 下划线 
////	print_character_toend ( '_' );
//	int sum = width_end - width_now ;
//	char p[ sum + 1 ];
//	for ( int i = 0 ; i < sum ; i ++ ) p[ i ] = c;
//	p[ sum ] = '\0'; // 记得加 
//	print_s ( p , 0 , sum ) ; // 直接调用_s,用_all也行随便 
//}
//void print_zi_toend ( int i1 , int i2 ) { // 从当前位置横向打印 "i1i2"到底线 最后换行 "i1i2"为一个汉字，为负数。一般为-93 -2 即上划线 
//	int sum = width_end - width_now ;
//	char p[ sum + 1 ];
//	for ( int i = 0 ; i < sum ; i += 2 ) p[ i ] = i1 , p[ i ] = i2 ;
//	if ( sum % 2 ) p[ sum - 1 ] = '\0';
//	else p[ sum ] = '\0'; // 记得加 
//	print_s ( p , 0 , sum ) ; // 直接调用_s,用_all也行随便 
//}
void print_character_toend ( char c , int sum ) { // 从当前位置横向打印 'c' 
// sum为打印长度，为-1使用width_end - width_now为长度至底线 一般c=_ 下划线 
//	print_character_toend ( '_' );
	if( sum == -1 ) sum = width_end - width_now ;
	for ( int i = 0 ; i < sum ; i ++ ) printf( "%c",c ) ;
	if ( length_now < length - 2 )  
	{
		length_now ++ , width_now = width_begin ;
		gotoxy ( width_now , length_now ) ;
	}
//	gotoxy ( width_now , length_now ) ; 
}
void print_zi_toend ( int i1 , int i2 , int sum) { // 从当前位置横向打印 "i1i2"
// sum为打印长度，为-1使用width_end - width_now为长度至底线 最后换行 "i1i2"为一个汉字，为负数。一般为-93 -2 即上划线 
//	print_zi_toend ( -93 , -2 );
	if( sum == -1 ) sum = width_end - width_now ;
	char p[3] = { i1 , i2 };
	for ( int i = 0 ; i < sum ; i += 2 ) printf("%s",p);
	 
	if ( length_now < length - 2 )  
	{
		length_now ++ , width_now = width_begin ;
		gotoxy ( width_now , length_now ) ;
	}
//	p[ i ] = i1 , p[ i ] = i2 ;
//	if ( sum % 2 ) p[ sum - 1 ] = '\0';
//	else p[ sum ] = '\0'; // 记得加 
//	printf ( "%s",p ) ; // 直接调用_s,用_all也行随便 
}
void big_broder () { // 生成边框 
//getch();
	system("cls"); //清屏
//	Sleep(10); // 试图防止短按被视为长按 
	gotoxy ( 0 , 0 ) ;
//	for( int i = 0 ; i < width * 2 ; i ++ ) printf( "_" ) ; // 这玩意一字节 
	print_character_toend ( '_' , width * 2 );
	for ( int i = 1 ; i < length ; i ++ ) 
	{
	gotoxy ( 0 , i ) ; 
	printf("|");
	gotoxy ( width * 2 - 1 , i ) ; 
	printf("|");
	}
	gotoxy ( 0 , length - 1 ) ; 
	print_zi_toend ( -93 , -2 , width * 2 );
//	for ( int i = 0 ; i < width ; i ++ ) printf ( "￣" ) ; //这玩意两字节 
	length_now = width_now = width_begin = 1 , width_end = width * 2 - 1 ; // 左右上各缩短一格 
	gotoxy ( width_now , length_now ) ; 
}

void text_interval () { // 大方框上方的  |  
	if ( width_now != width_begin ) print_13 ("  |  ");
}
void produce_big_broder () { // 生成总边框
//	system("cls"); //清屏
//	gotoxy ( 0 , 0 ) ;
//	for( int i = 0 ; i < width * 2 ; i ++ ) printf( "_" ) ; // 这玩意一字节 
//	for ( int i = 1 ; i < length ; i ++ ) 
//	{
//	gotoxy ( 0 , i ) ; 
//	printf("|");
//	gotoxy ( width * 2 - 1 , i ) ; 
//	printf("|");
//	}
//	gotoxy ( 0 , length - 1 ) ; 
//	for ( int i = 0 ; i < width ; i ++ ) printf ( "￣" ) ; //这玩意两字节 
	big_broder ();
//	length_now = width_now = width_begin = 1 , width_end = width * 2 - 1 ; // 左右各缩短一格 
	
//	int leng = 
//	gotoxy ( 1 , 1 ) ;
	print_13 ( " 血量: @f%" , player_hp ) ;
	text_interval (); 
	print_13 ( "药瓶: @d" , potion ) ;
	text_interval (); 
	print_13 ( "钱: @d" , money ) ;
	text_interval (); 
	print_13 ( "等级: @d" , lv ) ;
	text_interval (); 
	print_13 ( "经验: @f" , exp ) ;
	text_interval (); 
	print_13 ( "距离下一级所需经验: @f" , lever_exp[(lv < 10) ? lv : 9] - exp ) ;
	text_interval (); 
	print_13 ( "第 @d 天" , day ) ;
	text_interval (); 
//	char ps[ 10 ][ 40 ]; 
	print_13 ( "输入E使用药瓶");
	text_interval (); 
	print_13 ( "输入R更换技能");
	text_interval (); 
	print_13 ( "输入T进入菜单");
	text_interval (); 
	print_13 ( "输入换行查看节点");
//	if ( (lv > 1 && play_skillsmax < 2) || (lv > 2 && play_skillsmax < 3) || (lv > 4 && play_skillsmax < 4) || (lv > 6 && play_skillsmax < 5) )
//	{
//		text_interval (); 
//		print_13 ("可额外携带技能！");
//	}
	open_new_line ( -1 ) ; // 换行 
	print_zi_toend ( -93 , -2 , -1 );
}
// 调节屏幕 自动换页 查看藏品 查看当前技能 关闭菜单
// 展示玩家血量 展示药瓶数 使用药瓶 换技能 查看地图 进入菜单 选择关卡   ||  menu_produce_map
// 打印敌人数据 展示敌人损伤 查看敌人技能 查看双方buff 关闭菜单 
// 进入关卡 刷新关卡 关闭菜单
void produce_big_broder_1 () { // 战斗边框 有清屏 
//	system("cls"); //清屏
//	width_begin = 1 , width_end = width * 2 - 1 ; // 左右各缩短一格 
//	length_now = 1 ; //页面往下一格 
//	gotoxy ( 0 , 0 ) ;
//	for( int i = 0 ; i < width * 2 ; i ++ ) printf( "_" ) ; // 这玩意一字节 
//	for ( int i = 1 ; i < length ; i ++ ) 
//	{
//		gotoxy ( 0 , i ) ; 
//		printf("|");
//		gotoxy ( width * 2 - 1 , i ) ; 
//		printf("|");
//	}
//	gotoxy ( 0 , length - 1 ) ; 
//	for ( int i = 0 ; i < width ; i ++ ) printf ( "￣" ) ; //这玩意两字节 
	big_broder (); // 有清屏
	gotoxy ( width_begin , length_now ) ; 
//	width_now = width_begin = length_now = 1 ; 
}
char jiantou ( int x , int y ) { // x y 左边 - 的坐标 
	int time_p1 = 0 ; 
	int ppppp1 = 1 ; // 大抵是有点不正常了 
	while ( 1 )   // 直至检测到输出时退出
	{ 
		if ( !time_p1 ) 
		{
			time_p1 = 500 ; // 箭头停顿时间
			gotoxy ( x , y ) ; 
			if ( ppppp1 ) 
			{
				printf ( "->" ) ;
				ppppp1 = 0 ; 
			}
			else 
			{
				printf ( "  " ) ;
				ppppp1 = 1 ; 
			}
			gotoxy ( 0 , 0 ) ; 
		}
		Sleep(50); // 停顿时间 
		time_p1 -= 50 ;
		if ( kbhit() ) 
		{
			gotoxy ( x , y ) ;
			printf ( "  " ) ; // 清除留痕 
			gotoxy ( width_now , length_now ) ; 
			return getch() ;
		} 
	}
} 

static void produce_node ( int x , int y , int i) { // x y 方框左上角的坐标 使用 width_end
//void xiaofangkuang ( int x , int y , int i) { // 方框左上角的坐标 使用 width_end
//	if ( !i ) return;
	if ( y + 4 >= length - 1 ) 
	{
		printf ("地图纵向长度不够\n");
		cuowu(2); 
		return;
	}
	if ( x + 13 >= width_end - 1 ) cuowu(2); 
	if ( y + 4 >= length - 1 ) cuowu(2);
	char p[10];
	// 0.没有 1.战斗 2.紧急战斗 3.事件 4.安全屋 5.商店 6.委托 7.命运所指 8.误入奇境 9.boss 10.空(填入，使得位置不会留空)
	switch(i)
	{
		case 0: strcpy (p , "");     color( 8 ); break; 
		case 1: strcpy (p , "战斗");     color( 7 ); break; 
    	case 2: strcpy (p , "紧急战斗"); color( 12 ); break;
    	case 3: strcpy (p , "事件");     color( 11 ); break;
    	case 4: strcpy (p , "安全屋");   color( 9 ); break; 
    	case 5: strcpy (p , "商店");     color( 2 ); break; 
    	case 6: strcpy (p , "委托");     color( 11 ); break;
    	case 7: strcpy (p , "命运所指"); color( 13 ); break;
    	case 8: strcpy (p , "误入奇境"); color( 11 ); break;
    	case 9: strcpy (p , "boss");     color( 12 ); break;
	}
	gotoxy ( x , y ) ;
	printf ( "______________" ) ;
	gotoxy ( x , y + 1 ) ;
	printf ( "|            |" ) ; 
	gotoxy ( x , y + 2 ) ;
	printf ( "|            |" ) ; 
	gotoxy ( x , y + 3 ) ;
	printf ( "|            |" ) ; 
	gotoxy ( x , y + 4 ) ;
	printf ( "￣￣￣￣￣￣￣" ) ;
	gotoxy ( x + (12 - strlen(p))/2 + 1 , y + 2 ) ;
	printf ( "%s" , p) ; 
	color( color_now );
}
void produce_big_map ( int j ) { // 使用 width_end 生成地图  j为0表示重新打印地图 1和-1表示向右和向左 初始生成需要自行修改玩家所在位置 
	int leng_max = ( width * 2 - 2 - width_begin - 6 ) / 20 ; // 计算地图显示最大关卡单位 
	if ( leng_max <= 3 ) // 地图显示最大关卡单位太小 
	{
		printf ("地图横向长度不够\n");
		cuowu(2); 
		return;
	} // 如果所在位置小于等于20%或大于等于80%的显示位置 或达到最后一个或第一个 则尝试向前或向后 
	
	if ( leng_max > path_length - int(path_now_x) ) // 显示长度大于剩余长度 
	{
//		if ( !j ) j = path_now_x ;
//		else return ; // j!=0不是初始生成， leng_max > path_length - path_now_x表示屏幕够用 
		if ( j ) return ;
		leng_max = path_length - int(path_now_x) ;  
	}
	else // 显示长度不足，可能需要修改偏差值，以此实现打印地图的正确 
	{
//		if ( !j ) j = path_now_x ; // 初始生成，直接位置定为 
//		else 
		if ( j > 0 ) // 向右移动 
		{
			if ( weizhix - ( int(path_now_x) + path_bias ) > 0.8 * leng_max && ( path_length - ( int(path_now_x) + path_bias ) ) > leng_max ) // 大于等于80%
			{
				path_bias ++ ; // 使偏差值增加 
			}
			else return ;
		}
		else if ( j < 0 ) // 向左移动 
		{
			if ( path_bias && weizhix - ( int(path_now_x) + path_bias ) < 0.2 * leng_max ) // 小于等于20%
			{
				path_bias -- ; // 使偏差值减少 
			}
			else return ;
		}
	}
	j = path_now_x + path_bias ; // 借 j 存储第一个打印节点的横向位置  path_now_x 玩家当前所在的横向位置 + path_bias 偏差值 
	// 能执行到这 说明由于某种原因(清屏，移动)需要重新生成地图 ( 若 j == 0 则必定执行到这里 )
	produce_big_broder (); // 有清屏 有重新定义 length_now 的值 打印边框和上方信息 
	for ( int i1 = j ; i1 < j + leng_max ; i1 ++ ) // 打印节点 
	{
//		int i2 = length_now ;
		int begin_long = length_now + ( 4 - zongxiang[ i1 ]) * ( 4 - zongxiang[ i1 ]) ; // 纵向初始长度 通过该纵向的节点个数计算出来 
		int begin_leng = width_begin + 6 + ( i1 - j ) * 20 ; // ( 3 + 2 + 3 + 14 ) ; 横向初始长度 22 = 7*2 + 6 每个单位长度20 
//		if ( begin_leng + 13 >= width_end - 1 ) return; // 防止横向溢出 纵向先不考虑 
		int tolerance = 5 + 1 + 2 * ( 4 - zongxiang[ i1 ]) ; // 纵向每个节点之间的距离 纵向检测长度在小方框里 
		for ( int i4 = 0 ; i4 < zongxiang[ i1 ]; i4 ++ ) 
			produce_node ( begin_leng ,  begin_long + tolerance * i4 , path[ i1 ][ i4 ]); 
	}
	gotoxy ( 1 , length_now + 23 + 1 ) ; // 地图最短纵向长度23 
	print_zi_toend ( -93 , -2 , -1 ); // 有导致 length_now ++
	length_now -- ; // 抵消上面的自加 
}

//int width = 78 , length = 41 , color_now = 7 , width_now = 0 ; // 宽度/2 高度 现在的字体颜色 0<=现在的宽度<= width*2 - 1 ;

void open_new_page_fight () { // 战斗时下一页 
//	Sleep(5000);
    wait_to_touch ();
//	print_all("输入任意键继续\n");
//	getch();
	produce_big_broder_1 ();
}
void open_new_line ( int i ) { // if(i) 添加i个以及检测换行 else 换行 
	if ( i > 0 ) // 
	{
		width_now += i ;
		if ( width_now > width_end ) cuowu(10);
		else if ( width_end - width_now < 2 ) // 具有剩余长度小于2时自动换行 
		{
			width_now = width_begin , length_now ++ ;
			gotoxy ( width_begin , length_now ) ;
			if ( length_now == length - 2 ) open_new_page_fight () ; 
		}
	}
	else if ( !i ) // 执行换行 
	{
		width_now = width_begin , length_now ++ ;
		gotoxy ( width_begin , length_now ) ;
		if ( length_now == length - 2 ) open_new_page_fight () ; 
	}
	else if ( i == -1 ) // 若打印指针不在开头，则换行 
	{
		if ( width_now != width_begin ) 
		{
			width_now = width_begin , length_now ++ ;
			gotoxy ( width_begin , length_now ) ;
			if ( length_now == length - 2 ) open_new_page_fight () ; 
		}
	}
	else cuowu(10);
	
}
void print_s ( const char *p , int p_begin , int p_end ) { // 将没有参数p字符串打印输出 其中p_end类似长度(有加一) 使用 width_begin width_end length_now
	int strlen_p = p_end - p_begin ; // 打印长度
	if ( strlen_p <= 0 ) cuowu(10);
	int i5 = 0 ; 
	while ( 1 ) // 没有参数 
		{
			if ( strlen_p - i5 <= width_end - width_now ) //剩余长度足够 
			{
				char p2[157];
//				int i3 = p_begin + i5 ;
				for ( int x = 0 ; x < strlen_p - i5 ; x ++ ) p2[ x ] = p[ p_begin + i5 + x ];
				p2[ strlen_p - i5 ] = '\0' ;
//    				printf("%d",strlen_p - i5);
				printf ("%s", p2 ) ; 
				open_new_line ( strlen_p - i5 ) ; // 具有剩余长度小于2时自动换行
				break; // 打印完毕 
			}
			else // 剩余长度不足 
			{
				int i6 = p_begin + i5 ;
//				gotoxy ( 0 , 20 ) ;
//				printf ("%d %d %d %d ", width_end - width_now , strlen_p - i5 , p[i6 + width_end - width_now - 1], p[i6 + width_end - width_now - 3]) ; 
				char p2[157];
				if ( p[ i6 + width_end - width_now - 1 ] < 0 && p[ i6 + width_end - width_now ] < 0 ) //最后一个是字
				{ 
					int x;
					for ( x = i6 + width_end - width_now - 2 ; x >= i6 ; x -- ) // 虽然这里是从倒数第二位开始判断 
						if ( p[ x ] > 0 )                                          // 但是有x >= i5 不会发生下溢 
						{
//							printf ("%d ", i6 + width_end - width_now - x + 1 ) ; 
							if ( ( i6 + width_end - width_now - x + 1 ) % 2 ) width_now ++ ; // 奇数  当前这个数大于0，所以要加一跳过这个数 tanaianidsqiuyubuschu
							break; // 找到非汉字个体 
						}
					if ( x == i6 - 1 && ( width_end - width_now ) % 2 ) width_now ++ ; // 未找到非汉字个体 
				}
				for ( int x = 0 ; x < width_end - width_now ; x ++ ) p2[ x ] = p[ p_begin + i5 + x ];
				p2[ width_end - width_now ] = '\0' ;
//				printf ("%d , %d", width_end - width_now , i5 ) ; 
//				gotoxy ( width_now , length_now ) ;
				i5 += width_end - width_now ;
				printf("%s\n" , p2 );
				open_new_line ( 0 ) ; // 开启新的一行 
			}
		}
}
void print_all (const char *p, ...){ // 使用 width_begin width_end length_now
	int  i1 = 0 ; // i1:打印到哪个位置 
	int strlen_p = strlen(p); // 输入的字符串长度 
	va_list args;
	va_start( args, p );
	for ( int i = 0 ; i < strlen_p ; i ++ )  // 查找输入参数列表 
	{
		if( p[i] == '@' && ( p[i + 1] == 's' || p[i + 1] == 'f' || p[i + 1] == 'd' || p[i + 1] == 'c' ) ) // @s @f @d @c
		{
			if ( i1 != i ) print_s ( p , i1 , i ) ; // 从i1(包含i1)开始打印到i(不包含i) 
			switch ( p[i + 1]) 
			{
    			case 's': 
				{
    				char *p2 = va_arg(args, char *) ;
    				print_s ( p2 , 0 , strlen(p2) );
					break;
				}
    			case 'f': 
				{
    				double p2 = va_arg(args, double) ;
//    				操蛋的va_arg不反回float,仅支持double 
    				int i6 = 10 , i7 = 4 ; // i6为参数，i7为长度 
    				while ( p2 / i6 >= 1 ) i6 *= 10 , i7 ++ ; // 0.00 4+i7 算一下有多少行 
    				if ( width_end - width_now <= i7 ) 
					{
					    open_new_line (0); // 开启新的一行 
					    if ( width_end - width_now < i7 ) cuowu(10); // 溢出 
				    }
    				printf("%.2f",p2);
    				open_new_line ( i7 ) ;
					break;
				}
    			case 'd':  
				{
    				int p2 = va_arg(args, int) ;
    				int i6 = 10 , i7 = 1 ; // i6为参数，i7为长度 
    				while ( p2 / i6 >= 1 ) i6 *= 10 , i7 ++ ; // 0.00 4+i7 算一下有多少行 
    				if ( width_end - width_now <= i7 ) 
					{
					    open_new_line (0); // 开启新的一行 
					    if ( width_end - width_now < i7 ) cuowu(10); // 溢出 
				    }
    				printf("%d",p2);
    				open_new_line ( i7 ) ;
					break;
				}
				case 'c':
				{
					int p2 = va_arg(args, int) ;
//    				tama的va_arg不反回char,仅支持int 
					printf("%c",p2);
					open_new_line ( 1 ) ;
					break;
				} 
				default: cuowu(10);
			}
			i ++ ;
			i1 = i + 1 ;
		}
		else if( p[i] == '\n' ) 
		{
			if ( i1 != i ) print_s ( p , i1 , i ) ;
			open_new_line ( 0 ) ; // 开启新的一行 
			i1 = i + 1 ;
		//	printf 在打印到末尾时溢出导致下一行如果刚好是\n该\n会在下一行开头再下一行。如果这里 open_new_line ( 0 ) 0改-1就不会开头换行了 
		}
	}
	if ( i1 != strlen_p ) print_s ( p , i1 , strlen_p ) ; 
	va_end(args);
}
int print_13 (const char *p, ...){ // 使用 width_begin width_end length_now
	int  i1 = 0 , leng = 0 , shibai = 0 ; // i1:打印到哪个位置 
	int strlen_p = strlen(p); // 输入的字符串长度 
	va_list args;
	va_start( args, p );
	for ( int i = 0 ; i < strlen_p ; i ++ )  // 查找输入参数列表 
	{
		if( p[i] == '@' && ( p[i + 1] == 's' || p[i + 1] == 'f' || p[i + 1] == 'd' || p[i + 1] == 'c' ) ) // @s @f @d @c
		{
			if ( i1 != i ) 
			{
				leng += i - i1 ; // 从i1(包含i1)开始打印到i(不包含i)
				if ( width_end - width_now <= leng ) 
				{
					shibai = 1 ;
					break ;
				}
			}
			switch ( p[i + 1]) 
			{
    			case 's': 
				{
    				char *p2 = va_arg(args, char *) ;
    				leng += strlen(p2) ; 
					break;
				}
    			case 'f': 
				{
    				double p2 = va_arg(args, double) ;
//    				操蛋的va_arg不反回float,仅支持double 
    				int i6 = 10 , i7 = 4 ; // i6为参数，i7为长度 
    				while ( p2 / i6 >= 1 ) i6 *= 10 , i7 ++ ; // 0.00 4+i7 算一下有多少行 
    				if ( width_end - width_now <= i7 ) 
					{
//					    open_new_line (0); // 开启新的一行 
					    shibai = 1 ;
						if ( width_end - width_now < i7 ) cuowu(10); // 溢出 
				    }
				    leng += i7 ; 
//    				open_new_line ( i7 ) ;
					break;
				}
    			case 'd':  
				{
    				int p2 = va_arg(args, int) ;
    				int i6 = 10 , i7 = 1 ; // i6为参数，i7为长度 
    				while ( p2 / i6 >= 1 ) i6 *= 10 , i7 ++ ; // 0.00 4+i7 算一下有多少行 
    				if ( width_end - width_now <= i7 ) 
					{
//					    open_new_line (0); // 开启新的一行 
					    shibai = 1 ;
					    if ( width_end - width_now < i7 ) cuowu(10); // 溢出 
				    }
				    leng += i7 ; 
//printf("%d",i7);
//    				printf("%d",p2);
//    				open_new_line ( i7 ) ;
					break;
				}
				case 'c':
				{
					int p2 = va_arg(args, int) ;
//					printf("%c",p2);
					leng++;
//					open_new_line ( 1 ) ;
					break;
				} 
				default: cuowu(10);
			}
			if ( shibai ) break ;
			i ++ ;
			i1 = i + 1 ;
		}
	}
	if ( !shibai && i1 != strlen_p ) 
	{
		leng += strlen_p - i1 ; 
		if ( width_end - width_now <= leng ) shibai = 1 ;
	}
//	print_s ( p , i1 , strlen_p ) ; 
	va_end(args);
	int jieguo = 0 ;
	if( shibai ) open_new_line (0); // 开启新的一行 
	else jieguo = 1 ;
//	else {
//		gotoxy ( width_now - 1 , length_now ) ;
//		printf("Z");
//	}
//	printf("\n %d %d \n",width_now,leng);
	i1 = 0 ; 
	va_start( args, p );
	for ( int i = 0 ; i < strlen_p ; i ++ )  // 查找输入参数列表 
	{
		if( p[i] == '@' && ( p[i + 1] == 's' || p[i + 1] == 'f' || p[i + 1] == 'd' || p[i + 1] == 'c' ) ) // @s @f @d @c
		{
			if ( i1 != i ) print_s ( p , i1 , i ) ; // 从i1(包含i1)开始打印到i(不包含i) 
			switch ( p[i + 1]) 
			{
    			case 's': 
				{
    				char *p2 = va_arg(args, char *) ;
    				print_s ( p2 , 0 , strlen(p2) );
					break;
				}
    			case 'f': 
				{
    				double p2 = va_arg(args, double) ;
//    				操蛋的va_arg不反回float,仅支持double 
    				int i6 = 10 , i7 = 4 ; // i6为参数，i7为长度 
    				while ( p2 / i6 >= 1 ) i6 *= 10 , i7 ++ ; // 0.00 4+i7 算一下有多少行 
    				if ( width_end - width_now <= i7 ) 
					{
					    open_new_line (0); // 开启新的一行 
					    if ( width_end - width_now < i7 ) cuowu(10); // 溢出 
				    }
    				printf("%.2f",p2);
    				open_new_line ( i7 ) ;
					break;
				}
    			case 'd':  
				{
    				int p2 = va_arg(args, int) ;
    				int i6 = 10 , i7 = 1 ; // i6为参数，i7为长度 
    				while ( p2 / i6 >= 1 ) i6 *= 10 , i7 ++ ; // 0.00 4+i7 算一下有多少行 
    				if ( width_end - width_now <= i7 ) 
					{
					    open_new_line (0); // 开启新的一行 
					    if ( width_end - width_now < i7 ) cuowu(10); // 溢出 
				    }
    				printf("%d",p2);
    				open_new_line ( i7 ) ;
					break;
				}
				case 'c':
				{
					int p2 = va_arg(args, int) ;
//    				tama的va_arg不反回char,仅支持int 
					printf("%c",p2);
					open_new_line ( 1 ) ;
					break;
				} 
				default: cuowu(10);
			}
			i ++ ;
			i1 = i + 1 ;
		}
		else if( p[i] == '\n' ) 
		{
			if ( i1 != i ) print_s ( p , i1 , i ) ;
			open_new_line ( 0 ) ; // 开启新的一行 
			i1 = i + 1 ;
//			cuowu(10) ; 
		//	printf 在打印到末尾时溢出导致下一行如果刚好是\n该\n会在下一行开头再下一行。如果这里 open_new_line ( 0 ) 0改-1就不会开头换行了 
		}
	}
	if ( i1 != strlen_p ) print_s ( p , i1 , strlen_p ) ; 
	va_end(args);
	return jieguo ;
}

static void screen_width () {
	int j = 10 ;
	char ch ; 
		printf("开始测试屏幕宽度，当X为第二行的第一个时，输入任意键\n");
	while (1){
		Sleep(10 + j/3);
//		for(int i = 0 ; i < j ; i ++ ) printf(" ");
		printf("X");
		if( kbhit() )
		{
			if ( getch () == 'x' ) 
			{
				system("cls"); //清屏 
				return;
			}
			system("cls"); //清屏 
			while (1)
			{
				printf("输入a(向左)或d(向右)控制位置(可以长按)，当X为第二行的第一个时(注意输入法以及小写)，输入换行\n");
				for(int i = 0 ; i < j ; i ++ ) printf(" ");
				printf("X");
				ch = getch () ;
				system("cls"); //清屏 
				if ( ch == 'a' ) j -- ;
				else if ( ch == 'd' ) j ++ ;
				else if ( ch == 13 )
				{
					if ( j < 40 ) printf("屏幕宽度太小，建议调大屏幕宽度\n"); 
					else
					{
						system("cls"); //清屏 
						width = j ;
						break;
					}
				}
				else if ( ch < 0 ) printf("请切换输入法\n");
				else if ( ch >= 65 && ch <= 90 ) printf("请切换大小写\n");
				else if ( ch == 'x' ) return;
				else printf("请输入正确字符\n");
			}
			break ;
		}
		j ++ ;
//		system("cls"); //清屏 
	}
	width = j / 2 ;
	system("cls"); //清屏 
//	gotoxy ( j - 1 , 5 ) ;
//	printf("2");
}
static void screen_length () {
	int j = 1 ;
	char ch ; 
	printf("开始测试屏幕长度，当这行为第一行时，输入任意键\n");
	printf("开始------------\n");
	while (1)
	{
		Sleep(50 + j);
		printf("XXX\n");
		if ( kbhit() )
		{
			if ( getch () == 'x' ) 
			{
				system("cls"); //清屏 
				return;
			}
			system("cls"); //清屏 
			while(1)
			{
				printf("输入w(上)或s(下)控制位置(可以长按)\n当这为第一行时输入换行\n");
				for(int i = 0 ; i < j - 2 ; i ++ ) printf("XXX\n");
				ch = getch () ;
				system("cls"); //清屏 
				if ( ch == 'w' ) j -- ;
				else if ( ch == 's' ) j ++ ;
				else if ( ch == 13 )
				{
					if ( j < 20 ) printf("屏幕长度太小，建议调大屏幕长度\n");
					else
					{
						system("cls"); //清屏 
						length = j ;
						break;
					}
				}
				else if ( ch < 0 ) printf("请切换输入法\n");
				else if ( ch >= 65 && ch <= 90 ) printf("请切换大小写\n");
				else if ( ch == 'x' ) return;
				else printf("请输入正确字符\n");
			}
			break;
		}
		j ++ ;
	}
	length = j ;
	system("cls"); //清屏 
//	gotoxy ( 0 , j - 1 ) ;
//	printf("2");
}
// 花了周一周二两天才写完沟槽的print 
// 花了周一周二(+周三周四+0.5*zhouwu)两+2+0.5天才写完沟槽的print 
void screen_debug () { // 调试屏幕模式
	while (1)
	{
		system("cls"); //清屏 
		printf ("当前屏幕宽度为%d,长度为%d", width * 2 , length );
		printf("进入调试屏幕模式，在期间你可以输入x直接退出\n");
		printf("输入任意键进入测量宽度\n");
		if ( getch () == 'x' ) 
		{
			system("cls"); //清屏 
			return;
		}
		system("cls"); //清屏 
		screen_width () ;
		screen_length () ;
		gotoxy ( 0 , 0 ) ;
//		for( int i = 0 ; i < width * 2 ; i ++ ) printf( "_" ) ; // 这玩意一字节 
		print_character_toend ( '_' , width * 2 );
		for ( int i = 1 ; i < length ; i ++ ) 
		{
		gotoxy ( 0 , i ) ; 
		printf("|");
		gotoxy ( width * 2 - 1 , i ) ; 
		printf("|");
		}
		gotoxy ( 0 , length - 1 ) ; 
//		for ( int i = 0 ; i < width ; i ++ ) printf ( "￣" ) ; //这玩意两字节 
		print_zi_toend ( -93 , -2 , width * 2 );
		gotoxy ( 1 , 1 ) ; //页面往下一格 
		printf("如果界面仍不正常，您可以输入z再次调试\n");
		if ( getch () != 'z' ) break;
	}
	system("cls"); //清屏 
	width_now = 0 , length_now = 0 ;
}

void produce_map_route ( int i ) { // 生成游戏路线 进入新的一天或进入树洞时使用 
	path_now_x = 0 , path_bias = 0 , weizhix = 0 , weizhiy = 0 ; // 玩家地图参数归0 
	for ( int i1 = 0 ; i1 < path_length ; i1 ++ ) zongxiang[ i1 ] = 0  ; // 清0 
	for ( int i1 = 0 ; i1 < 10 ; i1 ++ ) for ( int i2 = 0 ; i2 < 5 ; i2 ++ ) path[ i1 ][ i2 ] = 0 ; // 清0
	int pool[10] = {0}, pool_chance[10] = {0}, sum = 0; // pool_add  pool_1[pool_probability(pool_chance_1, max_1)] static 
//	1.战斗 3.事件 5.商店 4.安全屋 
//	pool_add(pool, pool_chance, &sum, 1, 100); // 战斗 
//	pool_add(pool, pool_chance, &sum, 3, 100); // 事件 
//	if(day != 1) pool_add(pool, pool_chance, &sum, 5, 20); // 商店 
	switch(i) // 根据天数随机生成不同的 路线 长度 节点总类 节点个数 等 
	{
		case 1:
		{
			path_length = 4; // 路线长度 
			
			zongxiang[0] = 2;
			path[0][0] = path[0][1] = 1; // 普通战斗 
			
			pool_add(pool, pool_chance, &sum, 1, 200); // 战斗 
			pool_add(pool, pool_chance, &sum, 3, 100); // 事件 
			zongxiang[1] = 3;
			zongxiang[2] = 2;
			for(int j = 1; j <= 2; j++)
				for(int i = 0; i < zongxiang[j]; i++) 
					path[j][i] = pool[pool_probability(pool_chance, sum)];
			
//			path[2][0] = 1 + (rand() % 2) * 2; // 战斗或事件 
//			path[2][1] = 2; // 紧急 
			
			zongxiang[3] = 1;
			path[3][0] = 5; // 商店 
			break;
		}
		case 2:
		{
			path_length = 5; // 路线长度 
			
			zongxiang[0] = 2;
			path[0][0] = path[0][1] = 1; // 普通战斗 
			
			pool_add(pool, pool_chance, &sum, 1, 200); // 战斗 
			pool_add(pool, pool_chance, &sum, 3, 100); // 事件 
			zongxiang[1] = 2 + rand() % 2;
			zongxiang[2] = 2 + rand() % 2;
			zongxiang[3] = 2 + rand() % 2;
			for(int j = 1; j <= 3; j++)
				for(int i = 0; i < zongxiang[j]; i++) 
					path[j][i] = pool[pool_probability(pool_chance, sum)];
			
			zongxiang[4] = 1;
			path[4][0] = 4; // 安全屋 
			break;
		}
		case 3:
		{
			path_length = 6; // 路线长度 
			
			zongxiang[0] = 2;
			path[0][0] = path[0][1] = 1; // 普通战斗 
			
			pool_add(pool, pool_chance, &sum, 1, 200); // 战斗 
			pool_add(pool, pool_chance, &sum, 3, 100); // 事件 
			zongxiang[1] = 2 + rand() % 2;
			zongxiang[2] = 2 + rand() % 2;
			zongxiang[3] = 2 + rand() % 2;
			for(int j = 1; j <= 3; j++)
				for(int i = 0; i < zongxiang[j]; i++) 
					path[j][i] = pool[pool_probability(pool_chance, sum)];
			
			zongxiang[4] = 2;
			path[4][0] = path[4][1] = 4; // 安全屋 
			
			zongxiang[5] = 1;
			path[5][0] = 9; // boss
			break;
		}
		case 4:
		{
			path_length = 6; // 路线长度 
			
			zongxiang[0] = 2;
			path[0][0] = path[0][1] = 1; // 普通战斗 
			
			pool_add(pool, pool_chance, &sum, 1, 200); // 战斗 
			pool_add(pool, pool_chance, &sum, 3, 100); // 事件 
			pool_add(pool, pool_chance, &sum, 4, 30); // 安全屋 
			pool_add(pool, pool_chance, &sum, 5, 30); // 商店 
			zongxiang[1] = 2 + rand() % 2;
			zongxiang[2] = 2 + rand() % 2 + bool(rand() % 3);
			zongxiang[3] = 2 + rand() % 2 + bool(rand() % 3);
			zongxiang[4] = 2 + rand() % 2 + rand() % 2;
			for(int j = 1; j <= 4; j++)
				for(int i = 0; i < zongxiang[j]; i++) 
				{
					int k = pool[pool_probability(pool_chance, sum)];
					path[j][i] = k;
//					if(k == 4)
				}
			
			zongxiang[5] = 1;
			path[5][0] = 4; // 安全屋 
			break;
		}
		case 5:
		{
			path_length = 7; // 路线长度 
			
			zongxiang[0] = 2;
			path[0][0] = path[0][1] = 1; // 普通战斗 
			
			pool_add(pool, pool_chance, &sum, 1, 200); // 战斗 
			pool_add(pool, pool_chance, &sum, 3, 100); // 事件 
			pool_add(pool, pool_chance, &sum, 4, 50); // 安全屋 
			pool_add(pool, pool_chance, &sum, 5, 50); // 商店 
			zongxiang[1] = 2 + rand() % 3;
			zongxiang[2] = 2 + rand() % 2 + bool(rand() % 3);
			zongxiang[3] = 2 + rand() % 2 + bool(rand() % 3);
			zongxiang[4] = 2 + rand() % 2 + rand() % 2;
			for(int j = 1; j <= 4; j++)
				for(int i = 0; i < zongxiang[j]; i++) 
					path[j][i] = pool[pool_probability(pool_chance, sum)];
			
			zongxiang[5] = 2;
			path[5][0] = path[5][1] = 4; // 安全屋 
			
			zongxiang[6] = 1;
			path[6][0] = 9; // boss
			break;
		}
//		case 6:
//		{
//			break;
//		}
//		case 7:
//		{
//			break;
//		}
		default: // 暂定 
		{
			path_length = 9 ; // 路线长度 
		
			for ( int i1 = 0 ; i1 < path_length ; i1 ++ ) zongxiang[ i1 ] = 1 + rand() % 4  ;
//			for ( int i1 = 0 ; i1 < 10 ; i1 ++ ) for ( int i2 = 0 ; i2 < 5 ; i2 ++ ) path[ i1 ][ i2 ] = 1 + rand() % 9 ;
			for ( int i1 = 0 ; i1 < 10 ; i1 ++ ) for ( int i2 = 0 ; i2 < 5 ; i2 ++ ) 
			{
				if(!(rand() % 100)) path[ i1 ][ i2 ] = 5 ;
				else path[ i1 ][ i2 ] = 1 ;
			}
//path[0][0] = 5; 
//path[1][1] = 3; 
//path[0][1] = 3; 
		}
	}
}

// 下面几个静态函数是用于 map_choose
static void node_above () { // 检测是否为空 (若为空则向上移动) 上下移动不需要再次打印地图
	for ( int i = weizhiy + zongxiang[ weizhix ]; i > weizhiy ; i -- ) // 进行该纵向长度次数的检测是否为空 
	{
		if ( path[ weizhix ][ i % zongxiang[ weizhix ]]) // 不是空 
		{
			weizhiy = i % zongxiang[ weizhix ];
			break;
		}
		else if ( i == weizhiy + 1 ) cuowu(1); // 全是空，应该不会出现 
	} 
}
static void node_below () { // 检测是否为空 (若为空则向下移动) 上下移动不需要再次打印地图 
	for ( int i = weizhiy ; i < zongxiang[ weizhix ] + weizhiy ; i ++ ) // 进行该纵向长度次数的检测是否为空 
	{
		if ( path[ weizhix ][ i % zongxiang[ weizhix ]]) // 不是空 
		{
			weizhiy = i % zongxiang[ weizhix ];
			break;
		}
		else if ( i == zongxiang[ weizhix ] + weizhiy - 1 ) cuowu(1); // 全是空，应该不会出现 
	} 
}
static char map_node ( ) {  // 地图节点 
	char charp1 ;
	while( 1 ) // 进入查看节点界面 ( 包括 刷新，修改节点。纵向跳跃 )  
	{
		big_broder (); // 有清屏 
		print_13 ( "药瓶: @d" , potion ) ;
		text_interval (); 
		print_13 ( "输入换行进入");
		text_interval (); 
//		print_13 ( "输入s刷新(需要消耗@d瓶药瓶)",2);
//		text_interval (); 
		print_13 ( "输入x返回");
		
		int i1 = 5;
		
		
		bool longitudinal = 0;
		if ( weizhix == int(path_now_x) ) 
		{
			for ( int i = 0 ; i < zongxiang[ weizhix ]; i ++ )
			{
				if ( !path[ weizhix ][ i ]) 
				{
					longitudinal = 1;
					break;
				}
			}
			if ( longitudinal )
			{
				text_interval(); 
				print_all ( "当前选择为纵向节点, 进入需要消耗额外药瓶(需要@d瓶药)", i1);
			}
		}
		open_new_line ( 0 ) ; // 换行 
		print_zi_toend ( -93 , -2 , -1 );
		
		print_all("当前节点为: "); 
		switch ( path[ weizhix ][ weizhiy ]) // 根据节点不同进入界面 
		{
	    	case 1: // 1 战斗
	    	{
	    		print_all("战斗\n");
	    		print_all("战斗胜利后获得若干钱和药瓶\n");
				break; 
			}
	    	case 2: // 2 紧急战斗
	    	{
	    		print_all("紧急战斗\n");
	    		print_all("更困难的战斗，战斗胜利获得更多物品和藏品\n"); 
				break; 
			}
	    	case 9: // 9 boss
	    	{
	    		print_all("boss\n");
				break; 
			}
	    	case 3:  // 3 事件
			{
	    		print_all("事件\n");
	    		print_all("可能无事发生，也可能陷入更困难的战斗\n"); 
				break;
			}
	    	case 4:  // 4 安全屋
			{
	    		print_all("安全屋\n");
				print_all ("\ntip:只要有心 无论何时人们都能改变!\n\n"); 
				break;
			}
	    	case 5:  // 5 商店
			{
	    		print_all("商店\n");
	    		print_all("消耗钱获得技能，藏品等\n");
				break;
			}
	    	case 6:  // 6 委托
			{
	    		print_all("委托\n");
				print_all ("\ntip:漫不经心的生活是无法缔造出回忆的!\n\n"); 
				break;
			}
	    	case 7:  // 7 命运所指
			{
	    		print_all("命运所指\n");
				print_all ("\ntip:正是一个夏天的回忆让人成长!\n\n"); 
				break;
			}
	    	case 8:  // 8 误入奇境
			{
	    		print_all("误入奇境\n");
				print_all ("\ntip:温柔有时候也是很残酷的!\n\n"); 
				break;
			}
		}
		
		char charp2 = getch(); // 提取输入值 
		switch (charp2) // 根据输入值执行操作 
		{
		case 'x': break ; // 返回 
		case 's': // 刷新 
		{
			break ;
		}
		case 13: // 进入具体节点  此时已经不能返回了，将执行具体节点 
		{
			if ( longitudinal ) 
			{
				if ( potion < i1 ) 
				{
					charp2 = 0;
					print_all ( "药瓶数量不足\n");
					wait_to_touch ();
					charp1 = 0;
					break ;
				}
				else 
				{
					potion -= i1;
					print_all ( "已消耗@d个药瓶进入纵向节点\n", i1);
				}
			}
			
			if(path[weizhix][weizhiy] != 1 && path[weizhix][weizhiy] != 2 && path[weizhix][weizhiy] != 9) // 进入非战斗节点 
			{
				if(collection_3[8]) get_money(money / 10); // 纯美之袍
			}
			
			if(collection_2[7]) // 国王套4
			{
				if(player_hp >= 0.4) player_hp -= 0.2;
				else if(player_hp > 0.2) player_hp = 0.2;
				get_money(5);
			}
			if(collection_2[9] && player_hp == 1) get_potion(3);// 魔王套4
			if(collection_2[24] && path[ weizhix ][ weizhiy ] != 1 && path[ weizhix ][ weizhiy ] != 2 && path[ weizhix ][ weizhiy ] != 9) 
				get_money(3); // 幸运硬币
			
			switch (path[weizhix][weizhiy]) // 根据节点不同进入界面 
			{
		    	case 1: // 1 战斗
		    	{
		    		ttk (1);
					break; 
				}
		    	case 2: // 2 紧急战斗
		    	{
		    		ttk (2);
					break; 
				}
		    	case 9: // 9 boss
		    	{
		    		ttk (9);
					break; 
				}
		    	case 3:  // 3 事件
				{
					event_execute_begin(); // 还没写好 
//					print_all ("\ntip:人生想要重来永远都不会太晚!\n\n"); 
//					wait_to_touch ();
					break;
				}
		    	case 4:  // 4 安全屋
				{
					safe_house();
//					print_all ("\ntip:只要有心 无论何时人们都能改变!\n\n"); 
//					wait_to_touch ();
					break;
				}
		    	case 5:  // 5 商店
				{
					shangdian(); 
//					print_all ("\ntip:重要的事有张有弛!\n跌宕起伏才是人生!\n\n"); 
//					wait_to_touch ();
					break;
				}
		    	case 6:  // 6 委托
				{
					print_all ("\ntip:漫不经心的生活是无法缔造出回忆的!\n\n"); 
					wait_to_touch ();
					break;
				}
		    	case 7:  // 7 命运所指
				{
					print_all ("\ntip:正是一个夏天的回忆让人成长!\n\n"); 
					wait_to_touch ();
					break;
				}
		    	case 8:  // 8 误入奇境
				{
					print_all ("\ntip:温柔有时候也是很残酷的!\n\n"); 
					wait_to_touch ();
					break;
				}
			}
			break ;
		}
		}
		if(game_over == 1) return 0;
		if ( charp2 == 'x' ) break ; // 执行返回 
		else if ( charp2 == 13 ) // 进入节点了 重新对地图及玩家位置，进行当前所在位置的纵向位置是否还有节点 
		{
			path[ weizhix ][ weizhiy ] = 0 ; // 标记该节点已进入 
			if ( path_now_x < weizhix ) path_now_x = weizhix ; // 此次为向右移动时 // 重新赋值探索位置
			path_now_x += 0.1 ; // 用 + 0.1 进行表示 此时进入可以纵向和横向移动
			// 每次向右移动后就可以纵向和横向，所以每次都加0.1 
			if ( path_now_x >= path_length - 1 ) return 0 ; // 玩家结束的是最后一列的一个节点 
			for ( int i = 0 ; i < zongxiang[ weizhix ]; i ++ ) // 过一遍当前纵向节点 
			{
				if ( path[ weizhix ][ i ]) break; // 存在未探索节点 
				else if ( i == zongxiang[ weizhix ] - 1 ) // 纵向位置全为空时 
				{
					weizhix ++ ; // 强制向右移动一格 
					path_now_x = weizhix ; // 重新赋值探索位置  
					// 此时是纵向没有节点自动向右移动，因此 path_now_x 没有 + 0.1 使得不能纵向移动 
					weizhiy = 0 ; // 置顶 
					path_bias = 0 ; // 清除偏移量 
				} 
			}
			break ;
		}
	}
	return charp1;
} 
static char map_menu ( ) { // 地图菜单 
	char charp1 ;
	while( 1 )
	{
		big_broder (); // 有清屏 
		print_all ( " 输入x退出菜单\n");
// 查看藏品 更换技能 查看当前技能 查看获得技能 
// 屏幕调试 敌人相邻时间间隔 伤害时间间隔 键位调整 是否开启最外层边框( 最外层边框样式，中间间隔样式 ) 
// 是否开启伤害详细显示 
// (如果可以的话，生成一格菜单参数可快速进行修改菜单 | 使用参数修改菜单) 
//						for ( int i = 0 ; i < width - 1 ; i ++ ) printf ( "￣" ) ; //这玩意两字节 v
//						length_now ++ ;
//						gotoxy ( width_now , length_now ) ; 
		print_zi_toend ( -93 , -2 , -1 );
		
		char charp2 = getch();
		switch (charp2) 
		{
		case 'x': break ;
		}
		if ( charp2 == 'x' ) break ;
	}
	return charp1;
}
static char map_yaoping ( ) { // 地图喝药 
	char charp1 ;
	while( 1 )
	{
		big_broder (); // 有清屏 
		if(player_hp < 1)
		{
			print_all ( " 输入x退出\n");
			print_all ( " 输入换行使用一次药瓶\n");
			print_all ( " 玩家血量@f%\n" , player_hp * 100);
			print_zi_toend ( -93 , -2 , -1 );
			
			char charp1 = getch();
			switch (charp1) 
			{
			case 'x': return charp1 ;
			case 13 :
			{
				float pha = 0.2 ;
				
				if(collection_1[9]) pha *= 2; // 黑暗戒指
				
				player_hp += pha ;
				if ( player_hp > 1 ) 
				{
					player_hp = 1;
					print_all ( " 玩家血量已满\n");
					return wait_to_touch ();
				}
				else print_all ( " 玩家血量@f%\n" , player_hp * 100);
				wait_to_touch ();
				break;
			}
			}
		}
		else 
		{
			print_all ( " 玩家血量已满\n");
			return wait_to_touch ();
		}
	}
}
void map_choose ( ) { // 地图界面选择函数 (目前不知道需不需要返回)  一般作为每天循坏时的循环体 
//	while(1)
//	{
gotoxy ( 1 , length_now + 23 + 2 ) ;
printf("%d %f",weizhix,path_now_x);
gotoxy ( width_now , length_now ) ; 
		//                          玩家所在位置-偏差-已探索                
		char charp1 = jiantou (3 + (weizhix - path_bias - int(path_now_x)) * 20, // 这里的20和produce_big_map的20相对应 
		(length_now + 2 + (4 - zongxiang[weizhix]) * (4 - zongxiang[weizhix])) + (6 + 2 * ( 4 - zongxiang[weizhix])) * weizhiy);
	//	通过计算得出，箭头 也就是当前玩家指向的节点位置。并打印箭头 同时返回操作结果给 charp1
		
		switch (charp1) // 根据 操作结果 charp1 执行不同操作 
		{
		case 'w': if ( weizhiy > 0 ) // 向上 纵向长度足够 
			{
				weizhiy -- ; 
				node_above () ; 
			} 
			// 纵向长度不足 
			else if ( weizhix < path_length - 1 && zongxiang[ weizhix + 1 ] > zongxiang[ weizhix ]) // 优先向右边长度长的移动
				weizhix ++ , produce_big_map ( 1 ) ; // 向右 
			else if ( weizhix > path_now_x && zongxiang[ weizhix - 1 ] > zongxiang[ weizhix ]) // 尝试向左边长度长的移动
				weizhix -- , node_below () , produce_big_map ( -1 ) ; // 向左 
			else weizhiy -- , node_above () ; 
			break;
		case 'a': if ( weizhix > path_now_x ) // 向左 
			{
    			weizhix -- ; 
    			if ( weizhiy > zongxiang[ weizhix ] - 1 )  weizhiy = zongxiang[ weizhix ] - 1; // 检测是否溢出
    			node_below () ; 
    			produce_big_map ( -1 ) ; 
			}
			break;
		case 's': if ( weizhiy < zongxiang[ weizhix ] - 1 ) // 向下  纵向长度足够 
			{
				weizhiy ++ ; 
				node_below () ;
			} 
			// 纵向长度不足 
			else if ( weizhix < path_length - 1 && zongxiang[ weizhix + 1 ] > zongxiang[ weizhix ]) // 优先向右边长度长的移动
				weizhix ++ , weizhiy ++  , produce_big_map ( 1 ) ; // 向右
			else if ( weizhix > path_now_x && zongxiang[ weizhix - 1 ] > zongxiang[ weizhix ]) // 尝试向左边长度长的移动
				weizhix -- , weizhiy ++ , node_below () , produce_big_map ( -1 ) ; // 向左 
			else weizhiy ++ , node_below () ;
			break; 
		case 'd': if ( weizhix < path_length - 1 ) // 向右 
			{
    			weizhix ++ ;
    			if ( weizhiy > zongxiang[ weizhix ] - 1 )  weizhiy = zongxiang[ weizhix ] - 1; // 检测是否溢出 
    			node_below () ; 
    			produce_big_map ( 1 ) ;
			}
			break;
		//  上面四个为移动操作，左右移动有时候需要重新打印地图界面 
		// 上下移动逻辑为到顶时，先检测右边纵向长度，更长则向右移动一格(并进入左右移动)，随后检测向左，最后再返回该纵向的另一顶点。若为空则继续按该方向监测 
		// 左右移动逻辑为移动后检测是否溢出纵向长度和横向长度。最后检测是否为空，为空则向下检测 
		case 't': // 菜单
			charp1 = map_menu ();
			produce_big_map ( 0 ) ; // 0 有 清屏
			break;
		case 13: // 节点   进入节点 
			if ( !path[ weizhix ][ weizhiy ]) break; // 进入空时直接返回 
			if ( weizhix > path_now_x + 0.99 ) break; // 不能跳过检索范围查看 
		//	(通过 +0.99 完成类似向上取整效果) 要不要给个提示呢 
			charp1 =  map_node (); 
			if(game_over) return;
			if(path_now_x > path_length - 1) return; // 进入下一天 
			produce_big_map ( 0 ) ; // 0 有 清屏
			break;
		case 'e': //喝药 
			charp1 =  map_yaoping () ; // 地图喝药 
			produce_big_map ( 0 ) ; // 0 有 清屏
			break;
		case 'r': //换技能 
			replace_skill_xitong () ;
			produce_big_map ( 0 ) ; // 0 有 清屏
			break;
		}
//	}
//	return 1;
}

//----------------------------回收站-----------------------

//	char choose ;
//	int j = 0 ;
//	while ( 1 )
//	{
//		for(int i = 0 ; i < 94 * j ; i ++ ) printf(" ");
//		for(int i = 33 ; i < 127 ; i ++ ) printf("%c",i);
//		printf("\n请输入第二行的第一个字符(推荐使用复制粘贴)，如果没有第二行则输入换行");
//		choose = getch () ;
//		if ( choose < 0 ) 
//		{
//			system("cls"); //清屏 
//			printf("请切换输入法\n"); 
//		}
//		else if ( choose == 13 ) 
//		{
//			j ++ ;
//			system("cls"); //清屏 
//		}
//		else 
//		{
//			system("cls"); //清屏 
//			printf("\n%c   %d",choose - 1 , 94 + choose - 34);
//			break;
//		}
//	}
//	gotoxy ( 94 + choose - 33 + 1 , 5 ) ;
//	printf("2");
//
//void print_s ( const char *p , int p_begin , int p_end ) { // 将没有参数p字符串打印输出 其中p_end类似长度(有加一) 使用 width_begin width_end length_now
//	int strlen_p = p_end - p_begin ; // 打印长度
//	if ( strlen_p <= 0 ) cuowu(10);
//	int i5 = 0 ; 
//	while ( 1 ) // 没有参数 
//		{
//			if ( strlen_p - i5 <= width_end - width_now ) //剩余长度足够 
//			{
//				char p2[157];
////				int i3 = p_begin + i5 ;
//				for ( int x = 0 ; x < strlen_p - i5 ; x ++ ) p2[ x ] = p[ p_begin + i5 + x ];
//				p2[ strlen_p - i5 ] = '\0' ;
////    				printf("%d",strlen_p - i5);
//				printf ("%s", p2 ) ; 
//				open_new_line ( strlen_p - i5 ) ;
//				break; // 打印完毕 
//			}
//			else // 剩余长度不足 
//			{
//				int i6 = p_begin + i5 ;
////				gotoxy ( 0 , 20 ) ;
////				printf ("%d %d %d %d ", width_end - width_now , strlen_p - i5 , p[i6 + width_end - width_now - 1], p[i6 + width_end - width_now - 3]) ; 
//				char p2[157];
//				if ( p[ i6 + width_end - width_now - 1 ] < 0 && p[ i6 + width_end - width_now ] < 0 ) //最后一个是字
//				{ 
//					int x;
//					for ( x = i6 + width_end - width_now - 2 ; x >= i6 ; x -- ) // 虽然这里是从倒数第二位开始判断 
//						if ( p[ x ] > 0 )                                          // 但是有x >= i5 不会发生下溢 
//						{
////							printf ("%d ", i6 + width_end - width_now - x + 1 ) ; 
//							if ( ( i6 + width_end - width_now - x + 1 ) % 2 ) width_now ++ ; // 奇数  当前这个数大于0，所以要加一跳过这个数 tanaianidsqiuyubuschu
//							break; // 找到非汉字个体 
//						}
//					if ( x == i6 - 1 && ( width_end - width_now ) % 2 ) width_now ++ ; // 未找到非汉字个体 
//				}
//				for ( int x = 0 ; x < width_end - width_now ; x ++ ) p2[ x ] = p[ p_begin + i5 + x ];
//				p2[ width_end - width_now ] = '\0' ;
////				printf ("%d , %d", width_end - width_now , i5 ) ; 
////				gotoxy ( width_now , length_now ) ;
//				i5 += width_end - width_now ;
//				printf("%s\n" , p2 );
//				open_new_line ( 0 ) ; // 开启新的一行 
//			}
//		}
//}
//void print_all (const char *p, ...){ // 使用 width_begin width_end length_now
//	int  i1 = 0 , i2[6] = { 0 } , i4 = 0 ; // i1 参数个数,i2 对应的位置 , i3 为类型 i4 赋值到第几个参数
//	int strlen_p = strlen(p); // 输入的字符串长度 
//	for ( int i = 0 ; i < strlen_p ; i ++ )  // 查找输入参数列表 
//	{
//		if( p[i] == '@' )  //&& ( p[i + 1] == 's' || p[i + 1] == 'f' || p[i + 1] == 'd' || p[i + 1] == 'c' 
//		{
//			i1 ++ ;
//			if ( i1 > 5 ) cuowu(10);
//			i2[ i1 ] = i ; 
//			if (p[ i + 1 ] != 's' && p[ i + 1 ] != 'f' && p[ i + 1 ] != 'd') i1 -- ; 
//		}
//	}
//	int i5 = 0 ; // 打印到哪个位置 
//	if ( i1 ) 
//	{
//		va_list args;
//		va_start( args, p );
//		for ( int x = 0 ; x < i1 ; x ++ )
//		{
//			if ( i2[ x ] != i2[ x + 1 ]) print_s ( p , i2[ x ], i2[ x + 1 ]) ;
//			switch ( p[ i2[ x + 1 ] + 1 ]) // 打印参数 
//			{
//    			case 's': 
//				{
//    				char *p2 = va_arg(args, char *) ;
////    				if ( p2[strlen(p2)] != '\0' ) cuowu(10);
////    				printf("%d",i1);
//    				print_s ( p2 , 0 , strlen(p2) );
//					break;
//				}
//    			case 'f': 
//				{
//    				double p2 = va_arg(args, double) ;
////    				操蛋的va_arg不反回float,仅支持double 
//    				int i6 = 1 , i7 = 4 ;
//    				while ( p2 / i6 > 10 ) i6 *= 10 , i7 ++ ; // 0.00 4+i7 算一下有多少行 
//    				if ( width_end - width_now <= i7 ) 
//					{
//					    open_new_line (0); // 开启新的一行 
//					    if ( width_end - width_now < i7 ) cuowu(10); // 溢出 
//				    }
//    				printf("%.2f",p2);
//    				open_new_line ( i7 ) ;
//					break;
//				}
//    			case 'd':  
//				{
//    				int p2 = va_arg(args, int) ;
//    				int i6 = 1 , i7 = 1 ;
//    				while ( p2 / i6 > 10 ) i6 *= 10 , i7 ++ ; // 0.00 4+i7 算一下有多少行 
//    				if ( width_end - width_now <= i7 ) 
//					{
//					    open_new_line (0); // 开启新的一行 
//					    if ( width_end - width_now < i7 ) cuowu(10); // 溢出 
//				    }
//    				printf("%d",p2);
//    				open_new_line ( i7 ) ;
//					break;
//				}
//				default: cuowu(10);
//			}
//			i2[ x + 1 ] += 2 ;
//		}	
//		va_end(args);
//	}
//	if ( i2[ i1 ] != strlen_p ) print_s ( p , i2[ i1 ], strlen_p ) ; // 最后打印没有参数的 	
//}
