# include<stdio.h>
# include<stdlib.h>
# include<ctype.h>
# include<windows.h>
# include<conio.h>
# include<time.h>
# include<stdarg.h>
//void cuowu(int i){ printf(" %d出错\n",i); getchar();} // 检测代码错误工具 
// 0:数值不对 1:找不到应该有的Buff 2:打印溢出 

# include "小游戏-2.1-生成.cpp"
# include "小游戏-2.1-战斗基础函数.cpp"
# include "小游戏-2.1-战斗.cpp"
# include "小游戏-2.1-玩家技能1.cpp"
# include "小游戏-2.1-玩家技能2.cpp"
# include "小游戏-2.1-敌人技能.cpp"
// void bedamage_bedamage_end (struct assemble * a , struct bedamage * b , struct bedamage_transfer * c) { // position = 2000 这个还没写完 
// void attribute_huihe_img_3 (struct assemble * a , struct attribute_huihe * b) { // 回合中使用技能 还没写完 

//void cope_attribute ( struct attribute *x , int i ) ; // 生成一格单位 i表示生成的位置 i为0 时表示生成玩家 
//void assemble_produce_foundation_1 ( struct assemble *p , int *emeny_id) ; // 战斗总框架参数赋值 

main(){
	int suiji = 0 ;
	printf (" 输入换行进入种子模式，点击其他键开始游戏 \n");
	suiji = getch();
	if ( suiji == 13 )
	{
		system("cls"); //清屏 
		printf ("已进入种子模式，复制参数后请输入换行 \n");
		scanf("%d",&suiji) ;
	}
	else suiji = time(0);
	srand(suiji);
	
	system("cls"); //清屏 
	game_produce_foundation_1 ();
	
	for(int i = 0 ; i <= width * 2 ; i ++ ) printf("Z");
	printf("\n如果上一行不是单独一个Z，请输入换行进入调试屏幕长宽\n");
	printf (" 建议将窗口放至最大 \n");
	if ( getch() == 13 ) screen_debug () ; // 进入时会清屏 
	
	printf("战斗中点击t可进入菜单\n") ; 
	printf("是否修改名字？(输入换行改名，输入其他不改名)\n") ; 
	if ( getch() == 13 ) 
	{
		printf("请输入你的名字，最后输入换行(可输入中文，不能超过40个字符 或 20个汉字)\n") ; 
		scanf("%s",play_name) ;
	}
	system("cls"); //清屏 
// 0.没有 1.战斗 2.紧急战斗 3.事件 4.安全屋 5.商店 6.委托 7.命运所指 8.误入奇境 9.boss
// (11.林间小路(不知道要不要加入))
//	int path [ 10 ] [ 5 ] = { 0 }; // [ 横向第几个 ] [纵向第几个 ]
//	int path_length; // 路线长度 
//	int zongxiang [ 10 ] = { 0 }; // 纵向有几个 
//	int weizhix = 0 , weizhiy = 0; // 玩家当前所在位置 
// 第一天 1.战斗*2  2. 3. 4.商店 
// 第二天 1. 2. 3. 4. 5. 6.  补给
// 第三天 1. 2. 3. 4. 5. 6. 
// 第四天 1. 2. 3. 4. 5. 6. 
// 第五天 1. 2. 3. 4. 5. 6. 补给 
// 第六天 1.商店 

//int width = 78 , length = 41;
//	screen = (int **) malloc (length * sizeof (int *) );
//	gotoxy (0 , 0);
//	for (int j = 0; j < length; j ++) screen [ j ] = (int *) calloc (width , sizeof (int) ); 
//	for(int i = 0; i < width * 2; i ++) printf("_"); // 这玩意一字节  
//	for (int i = 1; i < length; i ++) {
//	gotoxy (0 , i); 
//	printf("|");
//	gotoxy (width * 2 - 1 , i); 
//	printf("|");
//	}
//	gotoxy (0 , length - 1); 
//	for (int i = 0; i < width; i ++) printf ("￣"); //这玩意两字节 
//	界面显示要有 ： 血量 ， 药瓶数量 ，输入E使用药瓶 ，输入R切换技能 ， 输入T进入菜单  
//printf ("玩家当前血量百分比: %.2f%%" , player_hp); 
//printf ("当前药瓶数量: %d" , yaoping);  
//printf ("输入E使用药瓶"); 
//printf ("输入R切换技能"); 
//printf ("输入T进入菜单"); 
//	day=1;
//	printf("     day=1\n");
	
}  

/*
add_buff (struct buff *p , int time , int shenfen , int zhengfu , int qingchu , int laiyuan , int id , int position) { //简化buff函数参数添加 
	// 0.其他 1.眩晕 2.冰冻 3.4.5.6.7.8. (起到类似于id的作用，用于分别buff作用) 
	// 10.攻击力 11.防御力 12.法抗 13.生命上限 14.增伤 15.易伤 16.减伤 17.倍率 18.dot 19.
	p->time = time; 
	p->shenfen = shenfen;
	p->zhengfu = zhengfu; //-1表示负面Buff 0表示中性 1表示正面
	p->qingchu = qingchu; // 0表示不能清除 
	p->laiyuan = laiyuan; //来源表示buff谁加单位的位置，例如0表示玩家 ,-1表示系统
	p->id = id; 
	p->position = position; 
*/
//float player_att , player_dp , player_fakang , player_limhp , player_hp; // 0.攻击力 1.防御力 2.法抗 3.生命上限 当前血量百分比(0到1) 
//float exp , lv;  当前经验 , 等级(初始为1) 
//int day = 1 , yaoping = 10 , money; // 天数，药瓶 钱  

// ---------------------------回收站------------------------ 

//struct DoT { // dot 链表
//	struct buff buff;
//	void (* hanshu) (struct assemble * a , struct DoT * b); // 参数 总，当前结构体
//	struct DoT * next; //下一个 
//	struct DoT * prev; //上一个 
//};
//struct chooseskills { // 选择技能 的结构体  
//	struct buff buff;
//	void (* hanshu) (struct assemble * a , struct chooseskills * b , int * c); // 参数 总，当前结构体 指针c 用来表示使用那个技能，为-1时表示不能使用技能 
//	struct chooseskills * next; //下一个 
//	struct chooseskills * prev; //上一个 	
//	
//};
//struct choosegoal { //选择目标 的结构体
//	struct buff buff;
//	void (* hanshu) (struct assemble * a , struct choosegoal * b , int * c); // 参数 总，当前结构体 指针c 用来表示选择哪个目标，为-1时表示不能使用技能 
//	struct choosegoal * next; //下一个 
//	struct choosegoal * prev; //上一个 	
//	
//};

/*
编程日记
从6.18的几十行晚上吃完烧烤开始写 
*/
