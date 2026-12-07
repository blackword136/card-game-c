
// 使用define 大多为数组的范围定义 使用const 为单纯数值 



// 节点 node 长度 length > 宽度 wotch 
//const int node_length = 
float lever_exp[ 10 ] = { 10, 20, 30, 35, 40, 45, 50, 60, 70, 80 } ; //等级i升级到i+1所需经验 抄的周 
float att_exp[ 7 ] = { 0, 10, 15, 20, 25, 30, 40 } ; // i = 对应天数的普通战斗胜利后获得的经验 
int att_potion[ 7 ] = { 0, 3, 3, 3, 3, 3, 5 } ;      // i = 对应天数的普通战斗胜利后获得的药瓶 
int att_money[ 7 ] = { 0, 1, 2, 3, 4, 5, 6 } ;       // i = 对应天数的普通战斗胜利后获得的钱 
// 紧急战斗为对应天数的1.5倍 


//--------------以下暂时不知道怎么用-------------------------------
const int shenjing_sunshang = 0 ; // 神经 
const int qinshi_sunshang   = 1 ; // 侵蚀 
const int zhuoran_sunshang  = 2 ; // 灼燃 
const int silie_sunshang    = 3 ; // 撕裂 
const int diaowang_sunshang = 4 ; // 凋亡 
#define sunshang_sum 5        // 五种损伤 

const int physical_type = 1 ; // 物理 
const int spell_type    = 2 ; // 法术 
const int real_type     = 3 ; // 真伤 
const int churn_type    = 4 ; // 流失 

//const int physical_defense = 1 ; // 护甲 
//const int spell_defense    = 2 ; // 魔抗 

const int direct_damage = 1 ; // 直伤 
const int extra_damage  = 0 ; // 附伤 

const int dot_yes = 1 ; // 是dot 
const int dot_no  = 1 ; // 不是dot 

const int attack_power = 0 ; // 攻击力 
const int defense      = 1 ; // 防御力 
const int spell        = 2 ; // 法抗 
const int life_limit   = 3 ; // 生命上限 
//-----------------------------------------------







//#define enemies_max 5
//----------------------------------------------地图参数------------------------------------------------------------------------------------ (抄1.0d)
// 屏幕的宽度为156个字节，78字宽 ,高度为41字宽 
int width = 78 , length = 41 , width_now = 0 , length_now = 0 ; // 宽度/2 高度 现在的字体颜色 0<= 已使用的宽度长度 <= width*2 - 1 ;  
// 游戏屏幕宽度最大 78*2=156 ，最小 ？ 每次打印输出最多附带5个参数    gotoxy ( width_now , length_now ) ;
int width_begin = 0 , width_end = 156 ; // 下一行新开始打印位置，最大打印位置的下一个 
bool ttkimg = 0; // 是否处于战斗中，用于非战斗的清屏检测 
int color_now = 7 ;
// 颜色默认为7(白色) 0黑色|1深蓝色|2深绿色|3深蓝绿色|4深红色|5紫色|6暗黄色|7白色|8灰色|9亮蓝色|10亮绿色|11亮蓝绿色|12红色|13粉色|14黄色|15亮白色 

bool game_over = 0; // 表示游戏否失败 

// 0.没有 1.战斗 2.紧急战斗 3.事件 4.安全屋 5.商店 6.委托 7.命运所指 8.误入奇境 9.boss 
// (11.林间小路(不知道要不要加入))
	int path[ 10 ][5] = { 0 }; //[横向第几个][纵向第几个]地图类似于一个横向的长方形，转化为坐标，其中具体数值表示生命节点(以上面的表) 
//	该节点被经过时，会标记为 0 ，但不减少该节点所在的纵向长度，实现中空的效果 
	int path_length; // 路线长度 (不同的天数可能不同) 
	int zongxiang[ 10 ] = { 0 }; // 纵向有几个(至少1个，一般最多四个，道中大多为四个) 
	int weizhix = 0 , weizhiy = 0; // 玩家当前所在位置  path[ weizhix ][ weizhiy ]表示 玩家当前所在的节点 
	float path_now_x = 0 ; // 玩家目前探索的节点所在位置 , 有小数表示可以额外向右移动 
	int path_bias = 0 ; // 打印位置与实际位置的向右偏差(大于等于0) 
	
// 路线生成思路，还没决定好 
// 第一天 1.战斗*2  2. 3. 4.商店 
// 第二天 1. 2. 3. 4. 5. 6.  补给
// 第三天 1. 2. 3. 4. 5. 6. 
// 第四天 1. 2. 3. 4. 5. 6. 
// 第五天 1. 2. 3. 4. 5. 6. 补给 
// 第六天 1.商店 

#define event_sum 20
void event_execute_begin(); // 事件节点函数 
bool event_record [event_sum] = {0}; // 所有事件是否触发的记录  0 表示未触发 
int event_pool [event_sum] = {0}; // 当前事件池， 即能触发什么事件  里面的数据存储事件的对应位置 为1到 event_sum
int event_chanse_pool [event_sum] = {0};
int event_pool_sum = 0; //  当前事件池总个数 
int event_complete_sum = 0; // 事件完成个数 

//-----------------------------------------------------一些全局参数函数--------------------------------------------------------------------------
bool shangdian_dajie = 0; // 商店打劫 
short difficulty = 0;// 难度 
short cold_value = 0;// 霜星线的寒冷值
short san_value = 0;// 傀影线的san值
short jieju = 1;// 结局1~3 
// 狗头的叠层
//  

void enemy_data_load ( int ttk_id , struct assemble *p );
int ttk ( int ttk_id);

void event_effect ( int id ); // 实现事件重复性函数，不知道丢哪就丢这了
void collection_effect ( int value , int id ) ; // 实现藏品效果 也不知道丢哪就丢这了
void exchange_skill_1(int choose_ch, int p_lv, int now); // 玩家技能赋值123，不需要主动调用 
void exchange_skill_2(int choose_ch, int p_lv, int now);
void exchange_skill_3(int choose_ch, int p_lv, int now);
void enemy_description(int id, int i); // 敌人描述，可简单或详细描述，详细描述需要重新打印界面 
void collection_description ( int id , int i ) ; // 打印藏品id对应的技能描述，i表示是否详细描述
void play_skill_description ( int id , int i ) ; // 打印玩家技能id对应的技能描述，i表示是否详细描述 
void create_enemy(int id, struct assemble *p, int j); // 敌人生成 
//-----------------------------------------------------菜单相关全局参数--------------------------------------------------------------------------
// 是否具体打印伤害数据
// 战斗过场方式，换行跳过 或者 等待跳过 ，以及等待跳过的时间 
// 

//-------------------------------------------------技能数据相关参数---------------------------------------------------------------------------------

const char empty_name[] = {"空技能"} ; 
// player_skills1_quantity  player_skills2_quantity player_skills3_quantity 
const char player_skills1_name[  ][ 30 ] = {"",
"普攻攻击", "转圈圈", "奥迹", "月光摩挲连绵", "急救", "天坠之火", "未照耀的荣光", "勘破·斩", "收债", "切换弹夹", // 10ge
"冰结傀儡"
} ;
const char player_skills2_name[  ][ 30 ] = {"",
"击锤连弩", "宇宙CQC 增强版", "宇宙CQC 百式", "D12", "清天碧晓", "慈悲愿景", "魔术技巧", "乱蝶", "玻吕刻斯", "晚安，全世界无眠",  // 10ge
"39式步枪", "一百层的小火箭", "怪盗猫咪，敬上！", "阳极赵世，离火满缀", "绝海回涛，噬魂舞曲", "升变，士皆可帅", "断罪"
} ;
const char player_skills3_name[  ][ 30 ] = {"",
"残梦尽染，一刀撩断", "流萤变身器", "盘旋", "爆裂黎明", "永劫燔世，其将背负", "赐死剑气", "寒川映月", "手音速刃", "虚实之握", "Spirit",  // 10ge

} ;
// 由于憨批技术问题，所有技能名字及存储的第零位不存数据 
const char (*player_skills_name[3])[30] = { player_skills1_name , player_skills2_name , player_skills3_name } ; // 三数组集合，简化代码 
// 上面四个30均为 技能名字长度 

#define player_skills1_quantity (11+1) // player_skills1[  ] = { 1 } 一级技能个数 
#define player_skills2_quantity (17+1) // player_skills2[  ] = { 0 } 二级技能个数 
#define player_skills3_quantity (10+1) // player_skills3[  ] = { 0 } 三级技能个数 
int player_skills_quantity_max[3] = { player_skills1_quantity , player_skills2_quantity , player_skills3_quantity } ; // 所有技能个数 

int player_skills1[ player_skills1_quantity ] = { 0, 1 } ; // 除了第一个技能表示有以外，其余表示没有
int player_skills2[ player_skills2_quantity ] = { 0 } ; // 为0表示没有技能，不为0表示该技能等级 
int player_skills3[ player_skills3_quantity ] = { 0 } ;  
int *player_skills[3] = { player_skills1 , player_skills2 , player_skills3 } ; // 三数组集合，简化代码 
// player_skills[等级][顺序] = 级别 

int player_skills_sum[3] = { 1 } ; // 三种技能对应收集个数(升级不算收集) 

int player_skills_1_pool[ player_skills1_quantity ] = {0} ; // 储存技能的3位id ，没有先后顺序 
int player_skills_2_pool[ player_skills2_quantity ] = {0} ;
int player_skills_3_pool[ player_skills3_quantity ] = {0} ;
int *player_skills_pool[3] = { player_skills_1_pool , player_skills_2_pool , player_skills_3_pool } ; // 三数组集合，简化代码 
// player_skills_pool[等级 - 1] 对应技能池，存储数据只有中间两位，不包括等级和级别 
int player_skills_1_chance_pool[ player_skills1_quantity ] = {0} ;
int player_skills_2_chance_pool[ player_skills2_quantity ] = {0} ;
int player_skills_3_chance_pool[ player_skills3_quantity ] = {0} ;
int *player_skills_chance_pool[3] = { player_skills_1_chance_pool , player_skills_2_chance_pool , player_skills_3_chance_pool } ;

int player_skills_1_pool_max = 0 , player_skills_2_pool_max = 0 , player_skills_3_pool_max = 0 ; // 技能池总个数 初始值由 game_produce_foundation_1 赋值 
int *player_skills_pool_max[3] = { &player_skills_1_pool_max , &player_skills_2_pool_max , &player_skills_3_pool_max } ; // 上面技能池个数和的集合 

void (* playskills[5]) (struct assemble *a , struct attribute *b , struct skills *c); // 玩家 的添加函数指针 代表玩家当前的技能 
int playskills_now[5] = { 1011, 1011, 1011, 1011, 1011 }; // 记录上面的指针对应的信息 

//--------------------------------------------------生成(打印)全局函数--------------------------------------------------------------------------------
void gotoxy(int x,int y);
void color(int c);
void cuowu(int i);

char wait_to_touch();

void print_character_toend ( char c , int sum ); // 从当前位置横向打印 'c' 
void print_zi_toend ( int i1 , int i2 , int sum); // 从当前位置横向打印 "i1i2"
void big_broder (); // 生成边框 

void text_interval (); // 大方框上方的  |  
void produce_big_broder (); // 生成总边框
void produce_big_broder_1 (); // 战斗边框 有清屏 
char jiantou ( int x , int y ); // x y 左边 - 的坐标 
void produce_big_map ( int j ); // 使用 width_end 生成地图  j为0表示重新打印地图 1和-1表示向右和向左 初始生成需要自行修改玩家所在位置 
 
void open_new_page_fight () ; // 战斗时下一页 
void open_new_line ( int i ) ;
void print_all (const char *p, ...) ;
int print_13 (const char *p, ...) ;
void print_s ( const char *p , int p_begin , int p_end ) ;

void screen_debug (); // 调试屏幕模式
void produce_map_route ( int i ); // 生成游戏路线 进入新的一天或进入树洞时使用 
void map_choose ( ); // 地图界面选择函数 (目前不知道需不需要返回)  一般作为每天循坏时的循环体 

//-------------------------------------------------藏品相关参数---------------------------------------------------------------------------------

#define collection_size_len 100
const char collection1_name[  ][ 30 ] = {"",
"国王套1", "国王套2", "魔王套1", "魔王套2", "活木甲", "藏品6", "藏品7", "维多利亚“废铁”勋章", "黑暗戒指", "正向骰子", 
"the dial", "机械杠杆", "机械活塞", "机械齿轮", "断骨剑", "和平的代价", "黑洞之阱", "藏品18", "藏品19", "藏品20", 
"藏品21", "残破合影", "黑夜呢喃", "活玫瑰", "《麻木与庸俗》", "设计师量尺", "“法术杀手”", "镜中境", "留春", "骑士长枪专业版", 
"“祸福相依”", "开裂的束缚带", "藏品33", "藏品34"
} ;
const char collection2_name[  ][ 30 ] = {"",
"侵蚀勋章", "灼燃勋章", "撕裂勋章", "神经勋章", "凋亡勋章", "国王套3", "国王套4", "魔王套3", "魔王套4", "藏品10", 
"三八面骰", "分裂银币", "羊皮卷", "朋克落德的问候", "锈蚀的铁锤", "分裂金币", "万象无常骰", "虚构机兵", "八三面骰", "巡猎勋章", 
"记忆勋章", "丰饶勋章", "反震", "幸运硬币", "藏品25", "羊刀", "藏品27", "藏品28", "迷迭香之拥", "大静谧", 
"苍白花冠", "遥乡之引", "《拳经三问》", "", "", "", "", "", "", "", // 4-
"", "", "", "", "", "", "", "", "", "", 
"", "", "", "", "", "", "", "", "", "", 
"", "", "", "", "", "", "", "", "", "", 
"无限续杯瓶", "“应急食品”", "", "", "", "", "", "", "", "", 
"", "", "", "", "", "", "", "", "", "", // 9-
} ;
const char collection3_name[  ][ 30 ] = {"", 
"蓝色档案", "文明的存续", "国王套5", "魔王套5", "纯美之袍", "藏品6", "宇宙差分机", "中亚沙漏", "无遐宝玉", "罗德岛战术电台", 
"", "", "", "", "", "", "", "", "", "", 
} ;
// 上面四个30均为 名字长度 
const char (*collection_name[3])[30] = { collection1_name , collection2_name , collection3_name } ; // 三数组集合，简化代码 

#define collection_1_quantity (80+1) // collection_1[  ] = { 0 } 一级藏品个数 
#define collection_2_quantity (90+1) // collection_2[  ] = { 0 } 二级藏品个数 
#define collection_3_quantity (25+1) // collection_3[  ] = { 0 } 三级藏品个数 
int collection_quantity_max[3] = { collection_1_quantity , collection_2_quantity , collection_3_quantity } ;

int collection_1[ collection_1_quantity ] = {0} ; // 初始0表示未获得，1表示以获得 
int collection_2[ collection_2_quantity ] = {0} ;
int collection_3[ collection_3_quantity ] = {0} ; // 一二三级藏品 的获取表示 
int *collection[3] = { collection_1 , collection_2 , collection_3 } ; // 三数组集合，简化代码 

int collection_sum[3] = { 0 } ; // 三种藏品对应拥有个数 
int collection_1_pool[ collection_1_quantity ] = {0} ; // 依旧存储三位数的id 
int collection_2_pool[ collection_2_quantity ] = {0} ;
int collection_3_pool[ collection_3_quantity ] = {0} ;
int *collection_pool[3] = { collection_1_pool , collection_2_pool , collection_3_pool } ; // 三数组集合，简化代码 
int collection_1_chance_pool[ collection_1_quantity ] = {0} ;
int collection_2_chance_pool[ collection_2_quantity ] = {0} ;
int collection_3_chance_pool[ collection_3_quantity ] = {0} ;
int *collection_chance_pool[3] = { collection_1_chance_pool , collection_2_chance_pool , collection_3_chance_pool } ; // 三数组集合，简化代码 

int collection_1_pool_max = 0 , collection_2_pool_max = 0 , collection_3_pool_max = 0 ; // 上面藏品池的个数和 
int *collection_pool_max[3] = { &collection_1_pool_max , &collection_2_pool_max , &collection_3_pool_max } ;

//----------------------------------------------------------------------------------------------------------------------------------
//	"自爆机兵", "哨兵", "羊癫疯", "酸液源石虫", "炽热源石虫", "炮手", "自爆鱼", "破损电视机", "文档", "战术装备", 
//	"执着清正面之人", "执着清负面之人", "红绿灯", "传令兵", "杀手兔", "雪怪小队", "雪怪术士", "冰爆虫", 
//	"冰柱", "迷迭香的战术装备", "天使分身 2型", "天使分身 3型", "天使分身 4型", "天使分身 5型", "红刀哥", "冰刀哥", "布洛尼亚", "执着清buff之人", 
//	"女巫", "洛神", "武装驮兽", "魔法少女恭子" 
//	"保安", "接潮主教", "接潮篾死体", "ANGEL", "虚实之握 迷迭香", "寒灾"
//-------------------------------------------------游戏相关参数---------------------------------------------------------------------------------

float player_att = 200 , player_dp = 25 , player_fakang = 10 , player_limhp = 3000 , player_hp = 1; // 0.攻击力 1.防御力 2.法抗 3.生命上限 当前血量百分比(0到1) 
float exp = 0 ; // 当前经验 
int lv = 1 ; // 等级(初始为1) 
char play_name[40] = {"玩家"}; 
int day = 1 , potion = 15 , money = 30 , play_skillsmax = 1 ; // 天数，药瓶 钱 技能携带数上限 

int enemy_numerical_1[][4] = { {0, 0, 0, 0},
{50, 10, 0, 2000}, {0, 0, 20, 2000}, {100, 20, 20, 2000}, {50, 0, 0, 1500}, {50, 0, 0, 1500}, 
{50, 10, 0, 2000}, {100, 10, 5, 2000}, {100, 0, 0, 2000}, {100, 0, 0, 3000}, {0, 0, 0, 5000}, 
{50, 10, 0, 2000}, {100, 10, 5, 2000}, {100, 0, 0, 2000}, {100, 50, 0, 2500}, {150, 0, 0, 1500}, 
{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}
};
int enemy_numerical_2[][4] = { {0, 0, 0, 0},
{200, 200, 50, 5000}, {200, 400, 25, 5000}, {200, 400, 25, 5000}, {200, 400, 25, 5000}, {200, 400, 25, 5000}, 
{200, 200, 50, 5000}, {200, 400, 25, 5000}, {200, 400, 25, 5000}, {200, 400, 25, 5000}, {0, 500, 40, 10000}, 
{0, 500, 60, 7500}, {200, 400, 25, 5000}, {0, 400, 25, 15000}, {200, 400, 25, 5000}, {200, 400, 25, 5000}
};
int enemy_numerical_3[][4] = { {0, 0, 0, 0}, 
{250, 200, 50, 10000}, {250, 200, 50, 5000}, {250, 200, 50, 5000}, {250, 200, 50, 10000}, {500, 400, 25, 10000}, 
{250, 200, 50, 10000}, {250, 200, 50, 10000}, {250, 200, 50, 10000}, {250, 200, 50, 10000}, {500, 400, 25, 10000}
};
void enemy_numerical_load ( int id , float *value ){
	int id_lv = (id * (-1)) / 100;
	id = (id * (-1)) % 100 ; 
	for(int i = 0 ; i < 4 ; i ++ ) 
	{
		if(id_lv == 1) value[i] = enemy_numerical_1[id][i];
		else if(id_lv == 2) value[i] = enemy_numerical_2[id][i];
		else value[i] = enemy_numerical_3[id][i];
	}
	value[0] *= 1 + 0.1 * (day - 1); // 攻击力 
	value[1] *= 1 + 0.15 * (day - 1); // 防御力 
	value[2] *= 1 + 0.2 * (day - 1); // 生命上限 
}

//------------------------------------------------ 数据计算 的全局函数------------------------------------------------------------------------------

int pool_probability(int *chance, int len); // 在概率池里选序号 在敌人随机生成也可以用到 
void pool_add(int *num, int *num_chance, int *len, int id, int chance); // 增加池子和概率池 的 id和概率 
void pool_clear(int *num, int *num_chance, int *len, int id); // 删除池子和概率池 的 id和概率 
int pool_change(int *num, int *num_chance, int *len, int id, int chance); // 改变已有概率的 

int keyboard_move_sw(char charp1, int *now, int max); // sw上下移动，简化代码所用  返回值为0表示输入s/w 不能检测 charp1 为0的情况 
int keyboard_move_success_sw(char charp1, int *now, int max, int success_i[]); // sw上下移动，简化代码所用 

const char *play_skill_name ( int id , char *name ); // 通过玩家技能id 对应的技能名字 复制到*name 并 返回对应的字符串地址 
//char replace_skill_bechoose ( int ch , int choose_ch ) ; // 选择被换的技能，并更换技能 
void replace_skill_xitong (); //更换技能系统 
int get_now_skill ( int value , int *p , int len_p ); //  *p 为所需返回技能的数组 len_p 为所需返回技能个数 value 表示0到2  获取(多个)随机技能 
int get_skill ( int value , int id ); // value 表示0到2 id 为顺序 两个参数需要都是有效值  获取技能的函数 
void get_skill_choose ( int id[], int len ); // 选择获得技能，兼具打印界面 一般 len = 1 或 3 .这里的id 为3位数  执行获取

int get_now_collection ( int value , int *p , int len_p ); // 获取 value(0到2)的新藏品id  获取(多个)随机藏品 
int get_collection ( int value , int id ); // 获取指定藏品，内包含执行藏品的函数  获取藏品的函数 
void get_collection_choose ( int id[], int len ); // 选择获得藏品 已经确定好藏品了 一般 len = 1 或 3 .这里的id 为3位数  执行获取 
void get_rand_collection(); // 按一定概率随机获得一个一级或二级藏品 


void shangdian(); // 商店 
void safe_house(); // 安全屋 

void play_skills_max_zijia();
void level_upgrade () ; // 等级升级效果 
void get_exp ( float i ) ; // 获得经验 
void get_money ( float i ) ; // 获得钱 
void get_potion ( float i ) ; // 获得药瓶 

void exchange_skill ( int ch , int choose_ch , int now ); // 明确更换技能 ch 要换的技能等级0到2, choose_ch 要换的技能顺序 , now 被换的技能在玩家里的顺序位置 

void cope_attribute ( struct attribute *x , int i ) ; // 生成一格单位 i表示生成的位置 i为0 时表示生成玩家 
void assemble_produce_foundation_1 ( struct assemble *p , int *emeny_id) ; // 战斗总框架参数赋值 
void jiange() ; /*游戏间隔水的*/

//------------------------------------游戏战斗基础结构体----------------------------------------------------------------------------------------------
struct buff;
struct skills;

struct cause_damage_transfer;
struct cause_damage;
struct parametersum;
struct parametersum_transfer;
struct beaddbuff; 
struct beaddbuff_transfer; 
struct bedamage;
struct bedamage_transfer;
struct attribute_huihe; 
struct control;
struct control_transfer;
struct list;

struct attribute;
//struct assemble_huihe;
struct showenemy;
struct assemble;  

//struct playskills;


void playskills_NULL (struct assemble *a , struct attribute *b , struct skills *c) ; // 空技能函数，也用于展示技能 
void playskills_0 (struct assemble *a , struct attribute *b , struct skills *c); // 空技能 

//下面两个是战斗.文件的函数 
//------------------------------------重复使用的通用buff型函数----------------------------------------------------------------------------------------------
void bedamage_hanshu_xitong (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c);// 简化添加损伤buff的系统函数

void parametersum_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c);// 简化添加参数buff的系统函数 position = 500
void parametersum_beilv_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c); // 倍率参数的系统函数 position = 900
void treatment_beilv_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c); // 倍率治疗的系统函数 position = 1500

void cause_damage_block_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); // 屏障的系统函数

void dodgo_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); // 闪避buff的系统函数
void invincible_cause_be_xitong(struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); // 无敌  position = 2600
void beaddbuff_immunity_control_xitong (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c); // 免控 position = 1000

void parametersum_cold (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) ; // position = 900 与凋亡的乘算一样 
void parametersum_frozen (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) ; // position = 900 攻击力后结算为0  
void control_frozen (struct assemble *a , struct control * b , struct control_transfer * c) ; // position = 500 冰冻 

int buff_time_settlement_xitong (struct assemble *a , struct buff *c); // 系统默认buff持续时间结算方式 
int buff_time_settlement_storey (struct assemble *a , struct buff *c); // 层数大于1结算方式 
void add_buff_success_copy_floati0(struct assemble *a, struct buff p1, struct buff *p2, int timemax , int storeymax); // 继承上面的同时，对 floati0 进行比较赋值 
void add_buff_success_floati0_add(struct assemble *a, struct buff p1, struct buff *p2, int timemax , int storeymax); // 对 floati0 进行增加 

//------------------------------------简化战斗函数内数据及计算的函数工具----------------------------------------------------------------------------------------------
int add_cause_damage (struct assemble *a , struct cause_damage_transfer *p , float value , float beilv , int direct , int laiyuan , int goal , int skills , int type , int dot ); // 造成伤害
void add_cause_damage_max (struct assemble *a , float value , float beilv , int direct , int laiyuan , int goal , int skills , int type , int dot); // 造成伤害

void add_bedamage (struct assemble *a , int goal , struct bedamage_transfer *p , float value , int leixing , float magnification_ride , float magnification_add);// 添加损伤参数
int bedamage_cd (struct assemble *a , int goal , int *i , int *sum ) ; // 返回一个未冷却的损伤类型，i为未冷却的数组，sum为除侵蚀外未冷却的个数 
int bedamage_value_max (struct assemble *a , int goal , int *sum_i ) ; // 返回当前一个损伤量最高,不返回处于冷却的,有相同时随机返回

void add_buff (struct buff *p , int time , int shenfen , int zhengfu , int qingchu , int laiyuan , int id , int position , int skills); //简化buff函数参数添加
int add_buff_success (struct assemble *a , struct buff *p , int time , int shenfen , int zhengfu , int qingchu , int laiyuan , int id , int position , int leixing);
int add_buff_success_storey (struct assemble *a , struct buff *p ,int time,int shenfen,int zhengfu,int qingchu,int laiyuan,int id,int position,int leixing,int storey);

int diffuse_tiqu_mubiao (struct assemble *a , int goal , int i); // 扩撒目标提取 返回0表示找不到 玩家专用 
void diffuse_cause_damage_3 (struct assemble *a , int shenfen , int position , float value1 , float value2 , int direct , int goal , int type);// 对目标打三 玩家专用

int rand_tiqu_mubiao (struct assemble *a);// 随机目标提取 返回0表示找不到 玩家专用 弹射
int ifdie_rand_mubiao (struct assemble *a , int *goal );// 检测目标如果死亡则将目标随机改变
int enemy_hp_panding  (struct assemble *a);// 返回一个级别最高，血量最高的敌人 玩家专用
int ifdie_hp_mubiao (struct assemble *a , int *goal ); // 检测目标如果死亡则将目标改为一个级别最高，血量最高的
int check_goal (struct assemble *a , int goal , int i); // 返回0表示不能 if (check_goal (a , b->goal , b->shenfen)) // 检测选择目标是否正确
void enemy_condition_sort(struct assemble *a, float *p1, int *p2, int skills, float hanshu(struct assemble *a, float *p1, int *p2, int j, int skills)); // 敌人条件排序  玩家专用
int live_enemy_number (struct assemble *a); // 返回活着敌人个数 

int clear_all_debuff (struct assemble *a , int i , int j);// 清除一个单位所有指定buff，并返回清除个数
int time_all_debuff (struct assemble *a , int i , int j , void hanshu( struct buff *buff ) );// 延长一个单位所有指定buff，并返回延长个数
int clear_kongzhi_debuff (struct assemble *a , int i); // 清除一个单位的所有指定buff，并返回清除个数

float tiqucanshu (struct assemble *a , int shenfen , int leixing);// 提取参数 简化代码的函数 j 为位置，0即为玩家 i : 0.攻击力 1.防御力 2.法抗 3.生命上限 

void player_skills_dot_xitong (struct assemble *a , struct attribute_huihe *b);   // 简化添加简单dot的系统函数
void cause_damage_hanshu_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c);// 简化增减伤buff的系统函数
void shield_cause_damage_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c);// 系统根据生命上限的护盾
int damage_test_transfer(struct cause_damage_transfer *c, int i); // 伤害结构体检测 

int kongzhipandaun (struct assemble *a , int i);// 处于眩晕或冰冻时返回-1 
int beaddbuff_kongzhi_success ( cause_damage_transfer * c );// 结构体有控制时返回 1

void cause_damage_be_block ( struct cause_damage_transfer *c ); // 格挡，目前与屏障通用  
int dead_jiance (struct assemble *a , int i); // 粗略的检测一个单位是否死亡 
void unit_hpmax_percentage (struct assemble *a , int shenfen , float i); // shenfen 最大百分比 回血 
void unit_hp_recover (struct assemble *a , int shenfen , float i); // shenfen 回i点血 

void add_buff_jianhua1(bool *confirm, struct beaddbuff_transfer *p1, int position, int qingchu); 
void add_buff_ifsuccess(struct assemble *a, struct beaddbuff_transfer *p1, struct buff *p2, int *timemax, int *storeymax); // 
int add_buff_xitong(struct assemble *a, const char *name , int leixing, int time, int i , ...); // 通用buff集合 

void enemy_skills_load_xitong(struct attribute *b, struct skills *c, int position); // 敌人技能简单初始化 

void Quicksort_float ( float *r, int *p,  int frist , int end ); // 忘记写这个来干啥了 
//------------------------------------战斗基础函数----------------------------------------------------------------------------------------------
// 以下为重复性函数的声明 
struct parametersum * xunzhao_parametersum (struct parametersum * p2 , int id , int position , int *success);
struct cause_damage *xunzhao_cause_damage (struct cause_damage *p2 , int id , int position , int *success); 
struct bedamage *xunzhao_bedamage (struct bedamage *p2 , int id , int position , int *success);
struct beaddbuff *xunzhao_beaddbuff (struct beaddbuff *p2 , int id , int position , int *success); 
struct attribute_huihe * xunzhao_attribute_huihe (struct attribute_huihe * p2 , int id , int position , int *success);
struct control * xunzhao_control (struct control * p2 , int id , int position , int *success);
struct list * xunzhao_list (struct list * p2 , int id , int position , int *success);
struct showenemy * xunzhao_showenemy (struct showenemy * p2 , int id , int position , int *success);
void hanshu_cause_damage (struct cause_damage *a1 , struct cause_damage *a2);
void hanshu_parametersum (struct parametersum * a1 , struct parametersum * a2);
void hanshu_bedamage (struct bedamage *a1 , struct bedamage *a2);
void hanshu_beaddbuff (struct beaddbuff *a1 , struct beaddbuff *a2);
void hanshu_attribute_huihe (struct attribute_huihe * a1 , struct attribute_huihe * a2);
void hanshu_control (struct control * a1 , struct control * a2);
void hanshu_list (struct list * a1 , struct list * a2);
void hanshu_showenemy (struct showenemy * a1 , struct showenemy * a2);
void clear_cause_damage (struct cause_damage *p);
void clear_parametersum (struct parametersum * p);
void clear_bedamage (struct bedamage *p);
void clear_beaddbuff (struct beaddbuff *p);
void clear_attribute_huihe (struct attribute_huihe * p);
void clear_control (struct control * p);
void clear_list (struct list * p); 
void clear_showenemy (struct showenemy * p);





