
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

void Quicksort_float ( float *r, int *p,  int frist , int end ); 


//------------------------------------------------ 数据计算 的全局函数------------------------------------------------------------------------------

int pool_probability(int *chance, int len); // 在概率池里选序号 在敌人随机生成也可以用到 
void pool_add(int *num, int *num_chance, int *len, int id, int chance); // 增加池子和概率池 的 id和概率 
void pool_clear(int *num, int *num_chance, int *len, int id); // 删除池子和概率池 的 id和概率 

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


void enemy_data_load ( int ttk_id , struct assemble *p );
void ttk ( int ttk_id);

void event_effect ( int id ); // 实现事件重复性函数，不知道丢哪就丢这了
void collection_effect ( int value , int id ) ; // 实现藏品效果 也不知道丢哪就丢这了
void exchange_skill_1(int choose_ch, int p_lv, int now); // 玩家技能赋值123，不需要主动调用 
void exchange_skill_2(int choose_ch, int p_lv, int now);
void exchange_skill_3(int choose_ch, int p_lv, int now);
void enemy_description(int id, int i); // 敌人描述，可简单或详细描述，详细描述需要重新打印界面 
void collection_description ( int id , int i ) ; // 打印藏品id对应的技能描述，i表示是否详细描述
void play_skill_description ( int id , int i ) ; // 打印玩家技能id对应的技能描述，i表示是否详细描述 
void create_enemy(int id, struct assemble *p, int j); // 敌人生成 
//------------------------------------战斗----------------------------------------------------------------------------------------------
int add_cause_damage (struct assemble *a , struct cause_damage_transfer *p , float value , float beilv , int direct , int laiyuan , int goal , int skills , int type , int dot ); // 造成伤害
void add_cause_damage_max (struct assemble *a , float value , float beilv , int direct , int laiyuan , int goal , int skills , int type , int dot); // 造成伤害

void add_bedamage (struct assemble *a , int goal , struct bedamage_transfer *p , float value , int leixing , float magnification_ride , float magnification_add);// 添加损伤参数
void bedamage_hanshu_xitong (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c);// 简化添加损伤buff的系统函数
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
void parametersum_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c);// 简化添加参数buff的系统函数 position = 500
void parametersum_beilv_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c); // 倍率参数的系统函数 position = 900
void treatment_beilv_hanshu_xitong (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c); // 倍率治疗的系统函数 position = 1500
void player_skills_dot_xitong (struct assemble *a , struct attribute_huihe *b);   // 简化添加简单dot的系统函数
void cause_damage_hanshu_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c);// 简化增减伤buff的系统函数
void shield_cause_damage_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c);// 系统根据生命上限的护盾
int damage_test_transfer(struct cause_damage_transfer *c, int i); // 伤害结构体检测 

int kongzhipandaun (struct assemble *a , int i);// 处于眩晕或冰冻时返回-1 
int beaddbuff_kongzhi_success ( cause_damage_transfer * c );// 结构体有控制时返回 1
void cause_damage_block_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); // 屏障的系统函数

void cause_damage_be_block ( struct cause_damage_transfer *c ); // 格挡，目前与屏障通用  
int dead_jiance (struct assemble *a , int i); // 粗略的检测一个单位是否死亡 
void unit_hpmax_percentage (struct assemble *a , int shenfen , float i); // shenfen 最大百分比 回血 
void unit_hp_recover (struct assemble *a , int shenfen , float i); // shenfen 回i点血 
void dodgo_xitong (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); // 闪避buff的系统函数
void invincible_cause_be_xitong(struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); // 无敌  position = 2600
void beaddbuff_immunity_control_xitong (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c); // 免控 position = 1000

void parametersum_cold (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) ; // position = 900 与凋亡的乘算一样 
void parametersum_frozen (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) ; // position = 900 攻击力后结算为0  
void control_frozen (struct assemble *a , struct control * b , struct control_transfer * c) ; // position = 500 冰冻 

int buff_time_settlement_xitong (struct assemble *a , struct buff *c); // 系统默认buff持续时间结算方式 
int buff_time_settlement_storey (struct assemble *a , struct buff *c); // 层数大于1结算方式 

void add_buff_jianhua1(bool *confirm, struct beaddbuff_transfer *p1, int position, int qingchu); 
void add_buff_ifsuccess(struct assemble *a, struct beaddbuff_transfer *p1, struct buff *p2, int *timemax, int *storeymax); // 
void add_buff_success_copy_floati0(struct assemble *a, struct buff p1, struct buff *p2, int timemax , int storeymax); // 继承上面的同时，对 floati0 进行比较赋值 
int add_buff_xitong(struct assemble *a, const char *name , int leixing, int time, int i , ...); // 通用buff集合 

void enemy_skills_load_xitong(struct attribute *b, struct skills *c, int position); // 敌人技能简单初始化 

void playskills_NULL (struct assemble *a , struct attribute *b , struct skills *c) ; // 空技能函数，也用于展示技能 
void playskills_0 (struct assemble *a , struct attribute *b , struct skills *c); // 空技能 


void player_skills2_14_dot (struct assemble *a , struct attribute_huihe *b);  // 2_14_神经 dot 找个时间把这玩意规范化了 
//------------------------------------战斗基础函数----------------------------------------------------------------------------------------------
// 以下为重复性函数的声明 
//int jiance_parametersum (struct assemble *a , struct beaddbuff_transfer *p1 , struct parametersum * p2); 
struct parametersum * xunzhao_parametersum (struct parametersum * p2 , int id , int position , int *success);
struct cause_damage *xunzhao_cause_damage (struct cause_damage *p2 , int id , int position , int *success); 
struct bedamage *xunzhao_bedamage (struct bedamage *p2 , int id , int position , int *success);
struct beaddbuff *xunzhao_beaddbuff (struct beaddbuff *p2 , int id , int position , int *success); 
struct attribute_huihe * xunzhao_attribute_huihe (struct attribute_huihe * p2 , int id , int position , int *success);
struct control * xunzhao_control (struct control * p2 , int id , int position , int *success);
struct list * xunzhao_list (struct list * p2 , int id , int position , int *success);
//struct assemble_huihe * xunzhao_assemble_huihe (struct assemble_huihe * p2 , int id , int position , int *success);
struct showenemy * xunzhao_showenemy (struct showenemy * p2 , int id , int position , int *success);
void hanshu_cause_damage (struct cause_damage *a1 , struct cause_damage *a2);
void hanshu_parametersum (struct parametersum * a1 , struct parametersum * a2);
void hanshu_bedamage (struct bedamage *a1 , struct bedamage *a2);
void hanshu_beaddbuff (struct beaddbuff *a1 , struct beaddbuff *a2);
void hanshu_attribute_huihe (struct attribute_huihe * a1 , struct attribute_huihe * a2);
void hanshu_control (struct control * a1 , struct control * a2);
void hanshu_list (struct list * a1 , struct list * a2);
//void hanshu_assemble_huihe (struct attribute_huihe * a1 , struct attribute_huihe * a2);
void hanshu_showenemy (struct showenemy * a1 , struct showenemy * a2);
void clear_cause_damage (struct cause_damage *p);
void clear_parametersum (struct parametersum * p);
void clear_bedamage (struct bedamage *p);
void clear_beaddbuff (struct beaddbuff *p);
void clear_attribute_huihe (struct attribute_huihe * p);
void clear_control (struct control * p);
void clear_list (struct list * p); 
//void clear_assemble_huihe (struct assemble_huihe * p);
void clear_showenemy (struct showenemy * p);
