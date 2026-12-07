// 大多为游戏战斗的基础结构体和函数 
// 与“战斗”文件不同，这里的是更底层的 


void cause_damage_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c);
void cause_damage_cause_end (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); 
void cause_damage_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); 
void cause_damage_be_count (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); 
void cause_damage_be_hp (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); 

void parametersum_hanshu (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c); 
void parametersum_hanshu_end (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c);
void parametersum_treatment (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c);
void parametersum_treatment_1 (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c);
void parametersum_treatment_end (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c);

void beaddbuff_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c);

void bedamage_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c);
void bedamage_bedamage_1 (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c);
void bedamage_bedamage_end (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c);

void attribute_huihe_DoT (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_begin_DoT (struct assemble *a , struct attribute_huihe *b); 

void attribute_huihe_begin (struct assemble *a , struct attribute_huihe *b);  
void show_attribute_playhp (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_begin_end (struct assemble *a , struct attribute_huihe *b); 

void attribute_huihe_img (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_img_1 (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_img_2 (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_img_play (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_img_enemy (struct assemble *a , struct attribute_huihe *b); 

void attribute_huihe_end (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_end_time (struct assemble *a , struct attribute_huihe *b); 

void attribute_huihe_additional (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_additional_img (struct assemble *a , struct attribute_huihe *b); 

void attribute_huihe_chooseskills (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_chooseskills_play (struct assemble *a , struct attribute_huihe *b);
void attribute_huihe_chooseskills_enemy (struct assemble *a , struct attribute_huihe *b);

void attribute_huihe_choosegoal (struct assemble *a , struct attribute_huihe *b); 
void attribute_huihe_choosegoal_play (struct assemble *a , struct attribute_huihe *b);
void attribute_huihe_choosegoal_enemy (struct assemble *a , struct attribute_huihe *b);

void control_control (struct assemble *a , struct control * b , struct control_transfer * c);

void showenemy_showenemy (struct assemble *a , struct showenemy *b , int i);
void showenemy_showenemy_0 (struct assemble *a , struct showenemy *b , int i); 
void showenemy_showenemy_1 (struct assemble *a , struct showenemy *b , int i); 

void assemble_huihe_begin (struct assemble *a , struct attribute_huihe *b);  
void assemble_huihe_begin_end (struct assemble *a , struct attribute_huihe *b);

void assemble_huihe_end (struct assemble *a , struct attribute_huihe *b);
void assemble_huihe_end_time (struct assemble *a , struct attribute_huihe *b);
void showenemy_assemble_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i);  
// 以上也都能 用静态修饰呢 


struct buff { // 所有 buff 都含有的结构体内容 ，用于简化游戏的 buff 系统 
	int time;    // 有时用负数表示持续无限 
	short shenfen; // buff在谁身上（帮助buff将数值加在谁身上） 负数表示不在单位身上 
	short zhengfu; // -1表示负面Buff 0表示中性 1表示正面 
	short qingchu; // 0表示不能清除 
	short laiyuan; //来源表示buff添加源的位置，例如0表示玩家 ,-1表示系统 
	int id;       //用来区分，以及查找时使用 （每个buff有其独一的id，相同的id表示相同的buff） 通常用于不用技能之间的交互 
	// -1 表示为一般系统 buff  
	// 损伤-10到-14表示五种损伤  0,神经 1,侵蚀 2,灼燃 3,撕裂 4,凋亡
	// 1001到3999为玩家技能及添加Buff的id
	// -101到-399为敌人id 
	// -1001到-3999为敌人技能及添加Buff的id
	// 对于可能重复的id的敌人buff，采用 技能id*10+位置 
	int storey;  //层数，默认为1 (其实为0也不对一般函数影响) 
	int position; //在添加时起作用 顺序 
	char name[ 40 ]; //buff名字 
	short skills ; // 该buff 被添加来源的技能的第几个，常用于各个Buff通过技能进行交互 (这个是之后加的，由于发现一直要这个值索性加上，也是因此要改许多东西)
	int inti[5]; 
	float floati[5]; 
	int mark; // 标识位，顺序和id 均一样时最后的区分 默认值为0 
	int (* hanshu) (struct assemble *a , struct buff *c); // buff持续时间结算函数 
};
struct skills { // 单独一个 技能 的 结构体 
	char skillsname[ 30 ]; //技能名字
	void (* hanshu) (struct assemble *a , struct attribute *b , struct skills *c); // 技能函数 （参数为 总 和 单位属性） 
	int cd; // 技能cd 
	int id; 
	int position; // 该技能在第几个 
	int inti[ 10 ]; 
	float floati[ 10 ]; 
	void  (* showskills) (struct assemble *a , struct attribute *b , struct skills *c); //展示技能 
	int shenfen;     // 位置 玩家位置为0
};
struct cause_damage_transfer { // 计算伤害 传递的结构体 
	float sum;              //计算攻击前的伤害值  //最终伤害 不需要赋值 
	float number;           //伤害数值 a1
	float magnification;    //倍率  攻击的最终乘区可以在这里算 a2
	float defense;          //防御 这两均需要在伤害方进行计算 
	float fakang;           //法抗 (双抗均有5%的保底机制 (考虑要不要提示保底))
	int type_direct_damage; //1.直伤，0.附伤， a3
	int source_damage;      //伤害来源 (为-1时表示伤害无来源) a4
	int target_damage;      //伤害目标 a5
	int skills;             //伤害来源的哪个技能 (为-1时表示不属于哪个技能) a6
	int type_damage;        //1.物理，2.法术，3.真伤 4.流失 a7
	int dot;                //是1时为dot, a8
	float add_damage;       //增伤  初始为1，计算均为加算    不需要赋值且仅有来源伤害有效 
	float beadd_damage;     //易伤  初始为1，计算均为加算    不需要赋值 
	float reduce_damage;    //减伤  初始为1，计算均为乘算    不需要赋值
	int dead;               //是否击杀 (默认为0，即未击杀) 不需要赋值 
//	float final_damage;     
// 如果将  type_damage type_direct_damage dot 8种可能可以实现一个16进制数存储所有 
};
struct cause_damage { // 计算伤害 的结构体 
	struct buff buff;
	void (* hanshu) (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c); // 参数 总，当前结构体，传递结构体 
	struct cause_damage *next; //下一个 
	struct cause_damage *prev; //上一个 
};
struct parametersum_transfer { // 计算参数 传递的结构体 
	float sum;                // 最终输出参数 a=b*(1+c)+d    不需要赋值 
	float value;              //基础数值 b 需要加基础数值，在最初时直接增加b即可 
	float magnification_ride; // 乘算 c （初始为1） 
	float magnification_add;  // 加算 d （用的少） 
};
struct parametersum { // 计算参数和 的结构体链表 
	struct buff buff;
	void (* hanshu) (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c); // 参数 总，当前结构体，传递结构体 
	struct parametersum * next; //下一个 
	struct parametersum * prev; //上一个 
};
struct bedamage_transfer { //被添加元素损伤 传递的结构体  一些可能免疫一些元素损伤，考虑可以通过清零直接返回实现 
	float sum;                // 最终输出参数                         不需要赋值 
	float value;              //基础数值 b 需要加基础数值，在最初时直接增加b即可 
	float magnification_ride; // 乘算 c （初始为1） 
	float magnification_add;  // 加算 d  （用的少） 
	int leixing; // 0,神经 1,侵蚀 2,灼燃 3,撕裂 4,凋亡 
	int baofa;   // 是否爆发，默认值为0，即未成功，对于侵蚀可以大于1  不需要赋值 
	float yichu; // 溢出，给超级破用                                  不需要赋值 
};
struct bedamage { //被添加元素损伤 的结构体链表 
	struct buff buff;
	void (* hanshu) (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c); // 参数 总，当前结构体，传递结构体 
	struct bedamage *next; //下一个 
	struct bedamage *prev; //上一个 	
};
struct beaddbuff_transfer { //被添加 buff 传递的结构体 
//	int time;    // buff 的时长（至少为1） 有时用负数表示持续无限 
//	int shenfen; // buff在谁身上（帮助buff将数值加在谁身上） 负数表示不在单位身上 
//	int zhengfu; // -1表示负面Buff 0表示中性 1表示正面 
//	int qingchu; // 0表示不能清除 
//	int laiyuan; //来源表示buff谁加单位的位置，例如0表示玩家 ,-1表示系统 
//	int id;       //用来区分，以及查找时使用 （每个buff有其独一的id，相同的id表示相同的buff） 通常用于不用技能之间的交互
//	int storey;  //层数，默认为0 (为0即不增加层数，一般用不到) 
    struct buff buff;
	int leixing; 
	// 0.其他 1.眩晕 2.冰冻 3.4.5.6.7.8. (起到类似于id的作用，用于分别buff作用) 
	// 10.攻击力 11.防御力 12.法抗 13.生命上限 14.增伤 15.易伤 16.减伤 17.倍率 18.dot 19.损伤增减
	// 21.回血增加 22.护盾 23.屏障 24.无视护甲 25.无视法抗 26.数值增加 
//	int sunshang; // 默认为-1，值0到4代表5种损伤 /============================ lx 
	int success; // 成功，默认为1即成功，为0时失败 ，当添加buff失败时，不执行后续函数链，直接返回  不需要赋值
};
struct beaddbuff { //被添加 buff 的结构体链表 
	struct buff buff;
	void (* hanshu) (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c); // 参数 总，当前结构体，传递结构体 
	struct beaddbuff *next; //下一个 
	struct beaddbuff *prev; //上一个 
};
struct attribute_huihe { // 单位回合 结构体 与 dot 选技能和选目标均公用 
	struct buff buff;
	void (* hanshu) (struct assemble *a , struct attribute_huihe *b); // 参数 总，当前结构体
	struct attribute_huihe * next; //下一个 
	struct attribute_huihe * prev; //上一个 	
};
struct control_transfer { // 控制判断链 传递的结构体 
	int vertigo; // 眩晕 均初始设定为 0 ，即没有 不需要赋值 
	int frost;   // 冰冻                         不需要赋值 
};
struct control { // 控制判断链 的结构体  
	struct buff buff;
	void (* hanshu) (struct assemble *a , struct control * b , struct control_transfer * c); // 参数 总，当前结构体
	struct control * next; //下一个 
	struct control * prev; //上一个 	
};
struct list { //无函数列表
	struct buff buff;
	struct list * next; //下一个 
	struct list * prev; //上一个 
}; // 插入 删除 查找 
//struct showskills_transfer { // 展示技能 的结构体
//	int display ;
//};
//struct showskills { // 展示技能 
//	
//};

struct attribute { // play 的 单位属性 
	float hp;         //当前血量百分比，为 0到 1   系统赋值  
	char name[ 40 ]; //名字  
	int die;          //死亡判定，为1时表示死了    系统赋值 
	// 为1死亡时,将不再执行该单位的回合函数(即不需要在战斗中清除该单位的数据，仅在重新部署单位时生效)，其他单位许多函数也不会对该单位生效 
	int shenfen;     // 位置 玩家位置为0,          系统赋值 
	int id;           //  一般敌人才会有id  
	int type;         // 种类 0 ：小怪 1 ：精英，玩家 2 ：boss 
	int choose;       // 最近使用技能 (可考虑通过每回合赋值判断有无使用某些函数) 受struct chooseskills改变 默认值为0还是-1？ 系统赋值 
	int goal;         // 最近选择目标 (可考虑通过每回合赋值判断有无使用某些函数) 受struct choosegoal改变                     系统赋值 
	int shunxu;       // 总回合中6个单位执行顺序 ，其中玩家为0 为首个行动  系统赋值 
	struct cause_damage cause;   // 造成伤害 最后接上目标的收到伤害链 
	struct cause_damage be;      // 受到伤害 无来源伤害可直接接上受到伤害 
	int skillsmax;               // 该单位拥有的技能数量
	struct skills skills[5];  // 五个技能 结构体 指针 
	float value[4];  // 基础 0.攻击力 1.防御力 2.法抗 3.生命上限 此处为基础值，在战斗开始前计入 
	struct parametersum parametersum[4]; //  计算  0.攻击力 1.防御力 2.法抗 3.生命上限
//const int attack_power = 0 ; // 攻击力 
//const int defense      = 1 ; // 防御力 
//const int spell        = 2 ; // 法抗 
//const int life_limit   = 3 ; // 生命上限 
	struct parametersum treatment; // 受治疗 
	struct beaddbuff beaddbuff; //被添加 buff
	float bedamage_parametersum[5]; // 五种损伤的对应数值 （直接给一个数组方便点） // 0,神经 1,侵蚀 2,灼燃 3,撕裂 4,凋亡 损伤冷却buff存在无函数列表list 系统赋值  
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
};

//struct assemble_huihe { // 总 的回合开始与结束的结构体 //记得独自给写一个结算时间 
//	struct buff buff;
//	void (* hanshu) (struct assemble *a , struct assemble_huihe *b);// 参数 总
////	int time;    // 有时用负数表示持续无限 
////	int id;       //用来区分，以及查找时使用 （每个buff有其独一的id，相同的id表示相同的buff） 通常用于不用技能之间的交互 
////	int position; //在添加时起作用 顺序 
////	char name[ 40 ]; //buff名字 
////	int inti[ 10 ]; 
////	float floati[ 10 ]; 
//	struct assemble_huihe * next; //下一个 
//	struct assemble_huihe * prev; //上一个 
//}; 

struct showenemy { // 展示敌人 
	struct buff buff;
	void (* hanshu) (struct assemble *a , struct showenemy *b , int i); // 参数 总， i 取值为 1 到 5 ， 即代表5个敌人 
//	int time;    // 有时用负数表示持续无限 
//	int id;       //用来区分，以及查找时使用 （每个buff有其独一的id，相同的id表示相同的buff） 通常用于不用技能之间的交互 
//	int position; //在添加时起作用 顺序
//	int inti[5]; 
//	float floati[5]; 
////	char name[ 20 ]; //buff名字 这里曾经由于长度不够导致数据溢出到下面的next导致下地址崩溃 
//	char name[ 40 ]; //buff名字 
	struct showenemy * next; //下一个 
	struct showenemy * prev; //上一个 
};

struct assemble { //总 
	int huihe; // 回合数 
	//int mtnb;    怪物数量 
	int collection_num ; //藏品  
	int potion; // 药瓶 
	int assemble_money ; // 钱 
//	int skills_num[3]; // 技能
	int difficult ; // 难度 为0表示普通作战，1表示紧急 剩余暂定 
	int victory ;   // 胜利 为1时取胜
	int escape ;   // 逃跑 为-1时表示不允许逃跑 
	struct attribute play[6]; // 六个单位 
	struct attribute_huihe begin; // 回合开始 
	struct attribute_huihe end;   // 回合结束 
	struct showenemy showenemy; //展示敌人状态  // 最好不要在此结构体有自毁 
	struct showenemy assemble_beginbeaddbuff; // 敌人进入时添加buff 
};

struct assemble assemble; // 战斗的一个整体模板，获得藏品时，直接通过修改模板内容实现藏品功能的实现 
struct buff xitong_buff; // 一个空的系统 buff 参数，用来简化代码操作
// 由于结构体未确切定义时不能定义，所以扔这里了 

void game_produce_foundation_1 () { // 游戏初始化 

	for (int i = 0; i < 6; i ++ ) { // 只复制两个单位，第0个为玩家，第一个为敌人 
		add_buff (& xitong_buff , -1 , i , 0 , 0 , i , -1 , 0 , -1);
		struct attribute *p = &assemble.play[ i ];  
		p->hp = 1 ;
//		p->shenfen = i;
		p->id = 0 ;
		p->type = 1;  
		p->die = 1; 
		p->choose = -1 ;
		p->goal = i - 1 ;
//		p->shunxu = i;
//		p->skillsmax = 0;
		for (int j = 0; j < 5; j ++) p->bedamage_parametersum[ j ] = 0; // 初始损伤值赋 0 
		// 造成伤害 
		p->cause.prev = p->cause.next = NULL;
		struct cause_damage *cause_damage_end = (struct cause_damage *) malloc (sizeof (struct cause_damage)); 
		p->cause.hanshu = cause_damage_cause;
		cause_damage_end->hanshu = cause_damage_cause_end; 
		hanshu_cause_damage (& (p->cause) , cause_damage_end); 
		cause_damage_end->buff = p->cause.buff = xitong_buff;
		cause_damage_end->buff.shenfen = p->cause.buff.shenfen = i;
		// position = 500 3_8转真伤兼倍率 
		// position = 1000
		// 伤害检测：cp2_26羊刀 
		// 后伤害数值计算 : cp2_1 ,cp2_3
		// position = 2000 1_2直伤判定半血50%增伤后附伤 
		// 后直伤检测 : 1_7_3, 2_6, 2_16_2, 1_11
		// 增伤buff的系统函数: 1_9 1_10 2_8_2 2_10_2 2_11_2 2_11_2 2_13_2 cp2_14正负 cp2_26 3_4 3_7 3_8*2 敌人2_5 3_10
		//						3_1物理 3_3真伤 3_3减增伤 2_14彩色增伤 敌人3_1 
		// 条件增伤buff: 3_2,2_9_2,cp1_4 cp1_34 3_5 3_6 敌人3_5 cp2_27 敌人3_5 敌人2_14
		// 2_2_2法术增伤  cp1_10物理/法术增伤 
		// 敌人1_6:直伤检测
		// cp1_28 倍率乘算 
		// position = 3000 2_2_2无视50点法抗 3_1无视护甲 3_2无视法抗 2_16_2无视双抗 
		// position = 5000 1_8_3的增伤 1_8_3回合外伤害判定 
		cause_damage_end->buff.position = 10000; //----------------------------
		// 受到伤害 
		p->be.prev = p->be.next = NULL;
		struct cause_damage *be_1 = (struct cause_damage *) malloc (sizeof (struct cause_damage)); 
		struct cause_damage *be_2 = (struct cause_damage *) malloc (sizeof (struct cause_damage));
		p->be.hanshu = cause_damage_be;
		be_1->hanshu = cause_damage_be_count; 
		be_2->hanshu = cause_damage_be_hp; 
		hanshu_cause_damage (& (p->be) , be_1); 
		hanshu_cause_damage (be_1 , be_2); 
		be_1->buff = be_2->buff = p->be.buff = xitong_buff;
		be_1->buff.shenfen = be_2->buff.shenfen = p->be.buff.shenfen = i;
		// position = 400 2_14_2后受到直伤额外受到一次附伤 
		// position = 500 1_3_3的受伤类型判定 1_7_3 后判断的真伤反击 1_8的受击和格挡 2_9_2直伤检测治疗 敌人1_2,1_3血量减少 
		// 2_12伤害检测 后计算伤害数值  2_13, 2_14_2, cp2_2, cp2_4, cp2_5后计算伤害数值 
		// 闪避：cp1_25  条件: cp1_26 cp1_27 
		// 敌人 1_8,1_9,2_1,2_6前伤检测 
		// position = 700 屏障 2_1 敌人1_9 cp1_1 cp1_5 cp2_8 3_8 敌人2_4 
		// position = 900 1_4的后dot转奶 1_5_3,2_3,3_10,敌人2_12后回血 2_10,cp1_34后受伤检测 2_11后受伤检测血量 2_14_2后伤害量转奶  
		// position = 1000 
		// 减伤: 1_8 3_2 cp1_2 cp1_15 3_8 敌人3_5 cp2_28dot减伤 3_9 敌人3_5心绪力场 3_10_1_5 3_10_1_8减直伤 敌人3_2 敌人2_9 敌人3_7// 减伤均为乘算 
		// 3_5受直伤检测兼条件减伤 
		// 易伤buff的系统函数：1_1，1_9，1_10，2_4，2_7_2，3_3，2_11_2，2_12，2_13，敌人3_5，2_1_2，3_2，2_6，3_8，3_10，敌人3_2 敌人3_1 
		// 2_3_2法术易伤 2_14_2,2_15_2dot易伤 
		// 2_8_2,2_11_2 受直伤加数值 2_14_2 物理加数值
		// 受伤后判断 3_6 3_7 cp2_27
		// 3_8倍率减伤类格挡 
		// 敌人3_5减伤后反伤 
		// 3_9后直伤反伤 
		// 敌人3_6后伤害转损伤 
		// 易伤倍率 敌人3_4  
		// position = 1500  最终乘算的 侵蚀，灼燃，撕裂三个损伤的最终乘算 
		// 无敌函数:敌人3_5   敌人1_10微无敌 敌人3_2,3_3条件无敌 
		be_1->buff.position = 2000; //---------------------------- 计算数值 
		// position = 2500 2_2, 敌人3_1的限伤 
		// position = 2700 2_5_2直伤转损伤减伤 3_9受伤转移 敌人2_14受伤转损伤 
		// position = 3000 护盾:1_10 cp1_1   cp1_6物理护盾 , cp1_7 法术护盾 3_10
		// 护盾会使伤害数值为0 
		// position = 3100 3_4护盾 
		// position = 3500 2_9 受伤 
		be_2->buff.position = 4000; //---------------------------- 减血量和判定死亡 
		// position = 4500 3_5复活自爆 // 复活的最高优先级 
		// position = 5000 复活: 3_10_1_5
		// position = 5500 复活: 2_9_2 3_6 
		// position = 6000 复活: 3_10_1_3
		// position = 6500 3_9复活二阶段 
		// position = 6700 3_2和3_3同时死亡要求 
		
		// position = 7000 技能1_2_3的半血以下及死亡传递解读 
		// 死亡检测: 1_3,1_4_3,2_1,2_4,3_1,2_13, , cp1_29 敌人1_7, 1_6, 2_2, 3_5 1_10 敌人2_2 敌人3_5 敌人1_18 
		
		for (int j = 0; j < 4; j ++) // 计算数值 
		{
			p->parametersum[ j ].prev = p->parametersum[ j ].next = NULL;
			struct parametersum * p1 = (struct parametersum *) malloc (sizeof (struct parametersum)); 
			p->parametersum[ j ].hanshu = parametersum_hanshu; 
			p1->hanshu = parametersum_hanshu_end; 
			hanshu_parametersum (& (p->parametersum[ j ]) , p1); 
			p1->buff = p->parametersum[ j ].buff = xitong_buff;
			p1->buff.shenfen = p->parametersum[ j ].buff.shenfen = i;
			p->parametersum[ j ].buff.inti[0] = j;  // 0.攻击力 1.防御力 2.法抗 3.生命上限
			//  position = 500 侵蚀，灼燃 两个损伤的加算  
			// 加功 buff的系统函数： 1_2_3 1_9 1_10 2_2 2_3_2 2_6_2 3_3负50% 2_15 2_15负 
			// cp1_26 cp1_27 cp1_30 cp2_14正负 cp2_26 2_4 3_8 敌人3_5*2 敌人2_3 3_10 敌人3_3 敌人3_1 敌人2_7 敌人2_8
			// 条件: 1_7 1_8_3 2_11 2_14_2 3_2 3_5 敌人1_14 敌人2_14 
			// 减功 敌人3_6 敌人2_9 
			// 减防   buff的系统函数： 敌人1_4 1_1 2_11_2 3_1 3_3 cp2_29条件: 敌人2_8 
			// 防御力 buff的系统函数： 1_10 2_5 cp1_22 3_4条件: cp1_3 3_5 敌人3_5 敌人1_14 敌人3_2 敌人2_7
			// 法抗   buff的系统函数： 1_10 2_5 3_3负50% cp1_25 3_4 条件: cp1_3 3_5 敌人3_5 敌人2_7
			// 减抗   buff的系统函数： 敌人2_8 
			// 血上限 buff的系统函数： 1_10 2_9_2 2_10_2 cp1_22 cp2_29 cp2_30条件: 3_5 3_6 敌人3_5 负3_10
			// 倍率: 3_9 
			//  position = 900 凋亡的后攻击力乘0.5 寒冷的攻击力乘算 冰冻后攻击力数值归0 
			p1->buff.position = 1000; //---------------------------- 计算数值 
		}
		// 受治疗 
		p->treatment.prev = p->treatment.next = NULL;
		struct parametersum * treatment_1 = (struct parametersum *) malloc (sizeof (struct parametersum)); 
		struct parametersum * treatment_2 = (struct parametersum *) malloc (sizeof (struct parametersum)); 
		p->treatment.hanshu = parametersum_treatment;
		treatment_1->hanshu = parametersum_treatment_1; 
		treatment_2->hanshu = parametersum_treatment_end; 
		hanshu_parametersum (& (p->treatment) , treatment_1); 
		hanshu_parametersum (treatment_1 , treatment_2); 
		treatment_1->buff = treatment_2->buff = p->treatment.buff = xitong_buff;
		treatment_1->buff.shenfen = treatment_2->buff.shenfen = p->treatment.buff.shenfen = i;
		// position = 500 受治疗提升 : 1_5_3, cp1_24 
		// 条件受治疗提升 : 2_9, cp2_6, cp2_8 3_5 3_6
		// 减疗 敌人3_5 
		// 3_2条件减治疗 
		treatment_1->buff.position = 1000; //---------------------------- 计算治疗量 
		// position = 1500 倍率乘算 
		// 凋亡*0.5 3_9最终减疗 
		// position = 1750 2_9，3_10 后受治疗量检测 
		treatment_2->buff.position = 2000; //---------------------------- 进行治疗 
		// 被添加buff 
		p->beaddbuff.buff = xitong_buff;
		p->beaddbuff.next = NULL;
		p->beaddbuff.prev = NULL;
		p->beaddbuff.hanshu = beaddbuff_beaddbuff; 
		p->beaddbuff.buff.shenfen = i;
		// position = 500 1_3_3被添加dot检测 3_1负面检测 3_3负面检测 
		// position = 1000 3_5检测  
		// 条件免控: 1_8,3_2,敌人2_14
		// 免疫控制函数: 敌人3_5 
		// 被添加损伤 
		p->bedamage.prev = p->bedamage.next = NULL;
		struct bedamage *bedamage_1 = (struct bedamage *) malloc (sizeof (struct bedamage)); 
		struct bedamage *bedamage_2 = (struct bedamage *) malloc (sizeof (struct bedamage));
		p->bedamage.hanshu = bedamage_bedamage;
		bedamage_1->hanshu = bedamage_bedamage_1; 
		bedamage_2->hanshu = bedamage_bedamage_end; 
		bedamage_1->buff = bedamage_2->buff = p->bedamage.buff = xitong_buff;
		bedamage_1->buff.shenfen = bedamage_2->buff.shenfen = p->bedamage.buff.shenfen = i;
		hanshu_bedamage (& (p->bedamage) , bedamage_1); 
		hanshu_bedamage (bedamage_1 , bedamage_2); 
		// position = 500 1_6,2_7_2,3_3,2_14 3_2 敌人2_14 
		// position = 900 乘区 敌人2_14 
		bedamage_1->buff.position = 1000; //---------------------------- // 损伤计算和 position = 1000
		// position = 1500 
		// 敌人2_14灼燃护盾 
		// position = 1800 
		// 1_6_3后灼燃引爆触发追加攻击 2_14_2后累计溢出量
		// 后检测爆发: 2_7_2 cp1_18 敌人3_4 
		// position = 1900 
		// 2_14_2后检测爆发 溢出*1.5 
		bedamage_2->buff.position = 2000; //---------------------------- 
		// dot 
		p->DoT.buff = xitong_buff;
		p->DoT.next = NULL;
		p->DoT.prev = NULL;
		p->DoT.hanshu = attribute_huihe_DoT; 
		p->DoT.buff.shenfen = i;
		// position = 400 敌人2_14损伤dot 
		// position = 500 灼燃，凋亡，撕裂的 DOT  2_14 2_15 
		// dot 系统buff  1_3_1 1_4 敌人1_15 敌人3_3 敌人3_1 
		// position = 550 2_15 
		// position = 1000  dot 系统buff 1_3
		// 回合开始 
		p->begin.prev = p->begin.next = NULL;
		struct attribute_huihe *begin_dot = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
		struct attribute_huihe *begin_2 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
		p->begin.hanshu = attribute_huihe_begin;
		begin_dot->hanshu = attribute_huihe_begin_DoT; 
		begin_2->hanshu = attribute_huihe_begin_end; 
		begin_dot->buff = begin_2->buff = p->begin.buff = xitong_buff;
		begin_dot->buff.shenfen = begin_2->buff.shenfen = p->begin.buff.shenfen = i;
		hanshu_attribute_huihe (& (p->begin) , begin_dot); 
		hanshu_attribute_huihe (begin_dot , begin_2); 
		if ( !i )
		{
			struct attribute_huihe *begin_1 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
			begin_1->hanshu = show_attribute_playhp; 
			begin_1->buff = xitong_buff;
			begin_1->buff.shenfen = i;
			begin_1->buff.position = 2000;
			hanshu_attribute_huihe (begin_dot , begin_1); 
		}
		// position 50 3_1的残梦添加 
		// position 70 2_11_2添加存档 
		// position 85 cp2_8回合开始加屏障
		// position 100 
		// 一次性战吼: 1_6_3，2_13_2，2_7_2 
		// 每回合触发: 2_3回合开始弹射 2_4计时 3_4 敌人3_5 3_9 敌人1_10 敌人3_4 敌人3_6 敌人3_7 
		// position 450 1_5，cp2_18 回合开始回百分比以损失血 
		// position 500 2_6 回合开始回血 3_10 
		// position = 750 3_8状态结算 
		// position = 900 2_14回合开始引爆dot  
		begin_dot->buff.position = 1000; //---------------------------- dot
		//
		//begin_1->buff.position = 2000; //----------------------------  展示血量 
		// position 5000 ：1_4_3能量    
		//          目标添加展示函数未记录 
		// position 5500 3_5 反击 
		// position 6000 1_8_3的回合内判定并展示能量且首回合强化追击 
		// position 8000 3_2状态结算 3_8
		begin_2->buff.position = 10000; //---------------------------- 
		// 回合进行 
		p->img.prev = p->img.next = NULL;
		struct attribute_huihe * img_2 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe));
		struct attribute_huihe * img_3 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
		p->img.hanshu = attribute_huihe_img;
		img_2->hanshu = attribute_huihe_img_2; 
		if ( i ) img_3->hanshu = attribute_huihe_img_enemy; 
		else img_3->hanshu = attribute_huihe_img_play;
		img_3->buff = img_2->buff = p->img.buff = xitong_buff;
		img_3->buff.shenfen = img_2->buff.shenfen = p->img.buff.shenfen = i;
		hanshu_attribute_huihe (& (p->img) , img_2); 
		hanshu_attribute_huihe (img_2 , img_3); 
		if ( !i )
		{
			struct attribute_huihe * img_1 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
			img_1->hanshu = attribute_huihe_img_1; 
			img_1->buff = xitong_buff;
			img_1->buff.shenfen = i;
			hanshu_attribute_huihe (& (p->img) , img_1); 
			img_1->buff.position = 1000; //----------------------------展示敌人数据 
		}
//		img_1->buff.position = 1000; //----------------------------展示敌人数据 
		img_2->buff.position = 2000; //----------------------------选择技能 
		img_3->buff.position = 3000; //----------------------------使用技能
		// position = 4000 : cp2_10 使用技能提取 
		// 回合结束 
		p->end.prev = p->end.next = NULL;
		struct attribute_huihe * end_time = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
		p->end.hanshu = attribute_huihe_end;
		end_time->hanshu = attribute_huihe_end_time; 
		end_time->buff = p->end.buff = xitong_buff;
		end_time->buff.shenfen = p->end.buff.shenfen = i;
		hanshu_attribute_huihe (& (p->end) , end_time); 
		// position = 1000 1_8_3的回合外判定 
		// position = 4800 1_7的技能攻击力结束 2_6技能结束判定 敌人3_5 3_10天使cd 敌人3_2,3_3复活 
		end_time->buff.position = 5000; //----------------------------结算buff持续时间
		// 额外回合 
		p->additional.prev = p->additional.next = NULL;
		struct attribute_huihe * additional_img = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
		p->additional.hanshu = attribute_huihe_additional;
		additional_img->hanshu = attribute_huihe_additional_img; 
		additional_img->buff = p->additional.buff = xitong_buff;
		additional_img->buff.shenfen = p->additional.buff.shenfen = i;
		hanshu_attribute_huihe (& (p->additional) , additional_img); 
		// position = 1000 2_8_2 (就是为了你这点醋包的这饺子) 
		additional_img->buff.position = 5000; 
		// 选择技能 
		p->chooseskills.prev = p->chooseskills.next = NULL;
		struct attribute_huihe * chooseskills_1 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
		p->chooseskills.hanshu = attribute_huihe_chooseskills;
		if ( i ) chooseskills_1->hanshu = attribute_huihe_chooseskills_enemy; 
		else chooseskills_1->hanshu = attribute_huihe_chooseskills_play; 
		chooseskills_1->buff = p->chooseskills.buff = xitong_buff;
		chooseskills_1->buff.shenfen = p->chooseskills.buff.shenfen = i;
		hanshu_attribute_huihe (& (p->chooseskills) , chooseskills_1); 
		// position = 500 2_12,2_13的后选择技能追加攻击  2_16_2后获取检测技能 
		// position = 900 1_9，cp2_14的后选择技能加Buff 
		// position = 999 3_5 强制修改选择技能 ----------------------
		chooseskills_1->buff.position = 1000; // 选技能 scanf  
		//
		// 选择目标 
		p->choosegoal.prev = p->choosegoal.next = NULL;
		struct attribute_huihe * choosegoal_1 = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
		p->choosegoal.hanshu = attribute_huihe_choosegoal;
		if ( i ) choosegoal_1->hanshu = attribute_huihe_choosegoal_enemy; 
		else choosegoal_1->hanshu = attribute_huihe_choosegoal_play;
		choosegoal_1->buff = p->choosegoal.buff = xitong_buff;
		choosegoal_1->buff.shenfen = p->choosegoal.buff.shenfen = i;
		hanshu_attribute_huihe (& (p->choosegoal) , choosegoal_1); 
		// position = 100  技能1_1的追加攻击  敌人3_7后不能选择迷彩 
		choosegoal_1->buff.position = 1000;
		// 控制判断 
		p->control.buff = xitong_buff;
		p->control.next = NULL;
		p->control.prev = NULL;
		p->control.hanshu = control_control; 
		p->control.buff.shenfen = i;
		// position = 500 眩晕: 神经损伤，2_4      冰冻 
		// 列表 
		p->list.buff = xitong_buff;
		p->list.next = NULL;
		p->list.prev = NULL;
		p->list.buff.shenfen = i;
		// position = 0 元素损伤冷却，2_4, 3_2, 3_10
	}
	add_buff (& xitong_buff , -1 , -1 , 0 , 0 , -1 , -1 , 0 , -1) ;
	assemble.difficult = 0 ; // 默认为普通作战 
	assemble.victory = 1 ;
	assemble.escape = 0 ; // 逃跑，-1时不允许 
	assemble.play[0].die = 0; 
    // 展示敌人数据 
    struct showenemy *pshowenemy_0 = (struct showenemy *) malloc (sizeof (struct showenemy)); 
	struct showenemy *pshowenemy_1 = (struct showenemy *) malloc (sizeof (struct showenemy)); 
	assemble.showenemy.prev = NULL;
	assemble.showenemy.next = pshowenemy_0 ;
	assemble.showenemy.hanshu = showenemy_showenemy; 
//	assemble.showenemy.id = -1;
//	assemble.showenemy.time = -1;
//	assemble.showenemy.name[0] = '\0';
//	assemble.showenemy.position = 0;
	pshowenemy_0->prev = & (assemble.showenemy); 
	pshowenemy_0->next = pshowenemy_1 ;
	pshowenemy_0->hanshu = showenemy_showenemy_0; 
//	pshowenemy_0->id = -1;
//	pshowenemy_0->time = -1;
//	pshowenemy_0->name[0] = '\0';
//	assemble.showenemy.intimax = assemble.showenemy.floatimax = assemble.showenemy.floatshuzumax = assemble.showenemy.intshuzumax = 0; 
	pshowenemy_1->prev = pshowenemy_0; 
	pshowenemy_1->next = NULL;
	pshowenemy_1->hanshu = showenemy_showenemy_1; 
//	pshowenemy_1->id = -1;
//	pshowenemy_1->time = -1;
//	pshowenemy_1->name[0] = '\0';
//	pshowenemy_1->intimax = pshowenemy_1->floatimax = pshowenemy_1->floatshuzumax = pshowenemy_1->intshuzumax = 0; 
	assemble.showenemy.buff = pshowenemy_0->buff = pshowenemy_1->buff = xitong_buff;
	pshowenemy_0->buff.position = 100; //---------------------------- 展示数据	
	// position = 1000 技能1_2解读 2_7_2揭露 3_1集真赤 2_11_2斩杀线 敌人2_2 敌人3_5 敌人3_2,3_3 
	// 敌人 1_8 2_2 
	pshowenemy_1->buff.position = 2000; //---------------------------- 展示敌人血量	
	// 总回合开始 
	struct attribute_huihe *pbegin = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
	assemble.begin.prev = NULL;
	assemble.begin.next = pbegin;
	assemble.begin.hanshu = assemble_huihe_begin; 
//	assemble.begin.id = -1;
//	assemble.begin.time = -1;
//	assemble.begin.name[0] = '\0';
//	assemble.begin.position = 0;
//	assemble.begin.intimax = assemble.begin.floatimax = assemble.begin.floatshuzumax = assemble.begin.intshuzumax = 0; 
	pbegin->prev = & (assemble.begin); 
	pbegin->next = NULL;
	pbegin->hanshu = assemble_huihe_begin_end; 
//	pbegin->id = -1;
//	pbegin->time = -1;
//	pbegin->name[0] = '\0';
//	pbegin->intimax = pbegin->floatimax = pbegin->floatshuzumax = pbegin->intshuzumax = 0; 
	assemble.begin.buff = pbegin->buff = xitong_buff;
	// position = 100 总回合开始检测 cp1_1
	// position = 200 cp2_13
	pbegin->buff.position = 10000; //----------------------------	
	// 总回合结束 
	struct attribute_huihe * pend = (struct attribute_huihe *) malloc (sizeof (struct attribute_huihe)); 
	assemble.end.prev = NULL;
	assemble.end.next = pend;
	assemble.end.hanshu = assemble_huihe_end; 
//	assemble.end.id = -1;
//	assemble.end.time = -1;
//	assemble.end.name[0] = '\0';
//	assemble.end.position = 0;
//	assemble.end.intimax = assemble.end.floatimax = assemble.end.floatshuzumax = assemble.end.intshuzumax = 0; 
	pend->prev = & (assemble.end); 
	pend->next = NULL;
	pend->hanshu = assemble_huihe_end_time; 
//	pend->id = -1;
//	pend->time = -1;
//	pend->name[0] = '\0';
//	pend->intimax = pend->floatimax = pend->floatshuzumax = pend->intshuzumax = 0; 
	assemble.end.buff = pend->buff = xitong_buff;
	pend->buff.position = 2000; //----------------------------	
	// 敌人进场被添加buff 
	assemble.assemble_beginbeaddbuff.prev = NULL;
	assemble.assemble_beginbeaddbuff.next = NULL;
	assemble.assemble_beginbeaddbuff.hanshu = showenemy_assemble_beginbeaddbuff; 
//	assemble.assemble_beginbeaddbuff.id = -1;
//	assemble.assemble_beginbeaddbuff.time = -1;
//	assemble.assemble_beginbeaddbuff.name[0] = '\0';
//	assemble.assemble_beginbeaddbuff.position = 0;
//  position = 0: 1_2_3 2_7_2
	assemble.assemble_beginbeaddbuff.buff = xitong_buff;
	// position = 0 | 1_2_3 1_6_3 2_1_2 2_7_2 3_2 2_12 

//	assemble.assemble_beginbeaddbuff.intimax = assemble.assemble_beginbeaddbuff.floatimax = 0;
//	assemble.assemble_beginbeaddbuff.floatshuzumax = assemble.assemble_beginbeaddbuff.intshuzumax = 0; 
	
	for (int j = 0; j < 5; j ++) exchange_skill(0, 1, j); 
	//playskills[0] = playskills1_1_1 ;
	//playskills[1] = playskills1_1_1 ;
	//playskills[2] = playskills1_1_1 ;
	//playskills[3] = playskills1_1_1 ;
	//playskills[4] = playskills1_1_1 ;
	for(int i = 1; i < player_skills1_quantity ; i++) pool_add(player_skills_1_pool, player_skills_1_chance_pool, &player_skills_1_pool_max, 100 + i, 100);
	for(int i = 1; i < player_skills2_quantity ; i++) pool_add(player_skills_2_pool, player_skills_2_chance_pool, &player_skills_2_pool_max, 200 + i, 100);
	for(int i = 1; i < 6 ; i++) pool_add(player_skills_3_pool, player_skills_3_chance_pool, &player_skills_3_pool_max, 300 + i, 100);
	
	for(int i = 1; i < 12 ; i++) pool_add(collection_1_pool, collection_1_chance_pool, &collection_1_pool_max, collection_size_len + i, 100);
	for(int i = 15; i < 19 ; i++) pool_add(collection_1_pool, collection_1_chance_pool, &collection_1_pool_max, collection_size_len + i, 100);
	for(int i = 22; i < 30 ; i++) pool_add(collection_1_pool, collection_1_chance_pool, &collection_1_pool_max, collection_size_len + i, 100);
	pool_add(collection_1_pool, collection_1_chance_pool, &collection_1_pool_max, collection_size_len + 32, 100);
	pool_add(collection_1_pool, collection_1_chance_pool, &collection_1_pool_max, collection_size_len + 34, 100);
	
//	for(int i = 1; i < collection_2_quantity * 0 + 33 ; i++) pool_add(collection_2_pool, collection_2_chance_pool, &collection_2_pool_max, 200 + i, 100);
	for(int i = 1; i <= 16 ; i++) pool_add(collection_2_pool, collection_2_chance_pool, &collection_2_pool_max, collection_size_len * 2 + i, 100);
	for(int i = 18; i <= 19 ; i++) pool_add(collection_2_pool, collection_2_chance_pool, &collection_2_pool_max, collection_size_len * 2 + i, 100);
	pool_add(collection_2_pool, collection_2_chance_pool, &collection_2_pool_max, collection_size_len * 2 + 24, 100);
	for(int i = 26; i <= 30 ; i++) pool_add(collection_2_pool, collection_2_chance_pool, &collection_2_pool_max, collection_size_len * 2 + i, 100);
	
//	for(int i = 1; i < collection_3_quantity * 0 + 0 ; i++) pool_add(collection_3_pool, collection_3_chance_pool, &collection_3_pool_max, 300 + i, 100);
	pool_add(collection_3_pool, collection_3_chance_pool, &collection_3_pool_max, collection_size_len * 3 + 1, 100);
	pool_add(collection_3_pool, collection_3_chance_pool, &collection_3_pool_max, collection_size_len * 3 + 2, 100);
	pool_add(collection_3_pool, collection_3_chance_pool, &collection_3_pool_max, collection_size_len * 3 + 5, 100);
	pool_add(collection_3_pool, collection_3_chance_pool, &collection_3_pool_max, collection_size_len * 3 + 8, 100);
	
	// 事件池赋值 
	for(int i = 1; i <= 4 ; i++) pool_add(event_pool, event_chanse_pool, &event_pool_sum, i, 100);
	for(int i = 6; i <= 8 ; i++) pool_add(event_pool, event_chanse_pool, &event_pool_sum, i, 100);
//	int *player_skills_pool[3] = { player_skills_1_pool , player_skills_2_pool , player_skills_3_pool } ; // 三数组集合，简化代码 
//// player_skills_pool[等级 - 1] 对应技能池，存储数据只有中间两位，不包括等级和级别 
//
//int player_skills_1_pool_max , player_skills_2_pool_max , player_skills_3_pool_max ; // 技能池总个数 初始值由 game_produce_foundation_1 赋值 
//int player_skills_pool_max[3] = { player_skills_1_pool_max , player_skills_2_pool_max , player_skills_3_pool_max } 
//	for(int i = 0 ; i < 3 ; i ++ ) // 技能池总个数自动赋值 
//	{
//		
//		for(int p = 0 ; player_skills_pool[i][p] != 0 ; p ++ ) 
//		{
//			(*player_skills_pool_max[i]) ++ ;
//		}
//	}
	
	
}

void cause_damage_cause (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 造成伤害  的系统初始函数 
	c->sum = c->dead = 0;
//	c->add_damage = 1;     初始增伤为 1 //（改为自行赋值，一些技能可以天生自带增伤，免去再次添加Buff） 
//	c->reduce_damage = 1;  初始增伤为 1 
//	c->beadd_damage = 1;   初始易伤为 1   
//	if(b->next != NULL) 
	if (check_goal (a , c->target_damage , c->source_damage)) // 检测选择目标是否正确 
	b->next->hanshu (a , b->next , c); 
}
void cause_damage_cause_end (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 造成伤害最后 的系统初始函数 position = 10000 
	if (check_goal (a , c->target_damage , c->source_damage)) // 检测选择目标是否正确  
	a->play[ c->target_damage ].be.hanshu (a , & (a->play[ c->target_damage ].be) , c); //最终传递给目标的 受到伤害链 
}
void cause_damage_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 受到伤害  的系统初始函数 
//	if(b->next != NULL) 
	if (check_goal (a , c->target_damage , c->source_damage)) // 检测选择目标是否正确 
	b->next->hanshu (a , b->next , c);
//	if(c->dead){
//	print_all ("114514  1919180\n");
//	getch();
//	}
}
void cause_damage_be_count (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 计算伤害量给sum  position = 2000
	float i = c->number * c->magnification; // 数值 乘 倍率 
	if (i > 0 ) 
	{ 
		if (c->type_damage == physical_type) // 物理
		{ 
			if (c->defense > i * 0.95) i *= 0.05; // 防御超过 
			else i -= c->defense;
			i *= c->reduce_damage; // 减伤
		}
		else if (c->type_damage == spell_type) // 法术 
		{ 
			if (c->fakang*0.01 > 0.95) i *= 0.05; // 法抗超过 
			else i *= 1 - c->fakang*0.01;
			i *= c->reduce_damage; // 减伤 
		}
//	 	else if (c->type_damage == real_type) {// 真伤 无视目标减伤 享受增伤与易伤 贺州一样 
		if (c->type_damage != churn_type) // 流失 不受增伤减伤等多种影响 
		{ 
			i *= c->add_damage * c->beadd_damage; // 非流失情况下计算增伤  易伤  包括真伤也能吃到 
		}
		c->sum = i; // 将结果赋给  c->sum
print_all ("数值:@f  倍率:@f  护甲:@f  法抗:@f  增伤:@f  易伤:@f  减伤:@f  type:@d  直伤:@d  sk:@d  来源:@d  目标:@d  伤害:@f\n",
c->number,c->magnification,c->defense,c->fakang,c->add_damage,c->beadd_damage,c->reduce_damage,c->type_damage,
c->type_direct_damage,c->skills,c->source_damage,c->target_damage,c->sum);
	}
	else c->sum = 0; // 没伤害的情况 
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , c);
}
void cause_damage_be_hp (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 减少敌人血量 position = 4000
	if (c->sum > 0) // 有伤害 
	if (check_goal (a , c->target_damage , c->source_damage)) // 检测选择目标是否正确 
	{ 
		float i = a->play[ c->target_damage ].hp -= c->sum / tiqucanshu (a , c->target_damage , 3); // 目标血量减少 
		if ( c->target_damage ) print_all("第@d个敌人：@s 血量减少 @f \n" , c->target_damage , a->play[ c->target_damage ].name , c->sum);
		else print_all("玩家血量减少 @f \n" , c->sum);
		if (i <= 0) // 即便目标死亡，后续函数链也将继续执行 
		{ 
			c->dead = 1; // 最关键的一步 =================== 
			a->play[ c->target_damage ].die = 1;
			if ( c->target_damage ) print_all("第@d个敌人：@s 血量归0\n" , c->target_damage , a->play[ c->target_damage ].name);
			else print_all("玩家：@s 血量归0\n" , a->play[ c->target_damage ].name);
		}
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c); // 可以在后续接复活等其他死后函数 =====================
}

void parametersum_hanshu (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 计算参数 的初始系统函数 
	c->sum = 0;
	c->value = a->play[ b->buff.shenfen ].value[  b->buff.inti[0]]; // b->buff.inti[0] = 0.攻击力 1.防御力 2.法抗 3.生命上限
	c->magnification_ride = 1;
	c->magnification_add = 0; 
	if (a->play[ b->buff.shenfen ].die) return; // 都死了不用走后续程序了 
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , c);
}
void parametersum_hanshu_end (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // position = 1000
	c->sum = c->value * c->magnification_ride + c->magnification_add;
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
void parametersum_treatment (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { //受治疗  的初始系统函数
	c->sum = 0;
	c->magnification_ride = 1; // 初始为1
	c->magnification_add = 0; 
	if (a->play[ b->buff.shenfen ].die == 1) return; // 都死了不用走后续程序了
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , c);
}
void parametersum_treatment_1 (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // (治疗量不可为负数) position = 1000
	c->sum = c->value * c->magnification_ride + c->magnification_add; // 治疗量  
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , c);
}
void parametersum_treatment_end (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // (治疗量不可为负数) position = 2000
	int i = b->buff.shenfen;
	if (c->sum > 0) 
	{
		float *hpi = &a->play[ i ].hp;
	    *hpi += c->sum / tiqucanshu (a , i , 3); 
	    if (*hpi > 1) (*hpi) = 1; // 讲个笑话，这里曾经打成 *hpi > 0
	    if(i == 0) print_all("玩家回复@f血量\n" , c->sum );
		else print_all("第@d个敌人：@s 回复@f血量，血量提升至%@f\n" , i , a->play[ i ].name , c->sum , (* hpi) * 100);
	} // 考虑要不要吧溢出治疗量写在 c->magnification_add
	else 
	{
		if(i == 0) print_all("玩家受治疗失败\n");
		else print_all("第@d个敌人：@s 受治疗失败\n",i, a->play[ i ].name);
	}
		if(b->next != NULL) b->next->hanshu (a , b->next , c);
}

void beaddbuff_beaddbuff (struct assemble *a , struct beaddbuff *b , struct beaddbuff_transfer *c) { // 添加Buff的初始系统函数 
	c->success = 1; // 成功，默认为1即成功，为0时失败 ，当添加buff失败时，不执行后续函数链，直接返回 
	if (a->play[ b->buff.shenfen ].die == 1)  // 都死了不用走后续程序了
	{
		c->success = 0;
		return;
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}

void bedamage_bedamage (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 损伤的初始系统函数 
	c->sum = 0;        // 最终输出参数
//	c->magnification_ride = 1; // 乘算 c 初始为1
//	c->magnification_add = 0;  // 加算 d  （用的少）
	c->yichu = 0; 
	c->baofa = 0;
	if (a->play[ b->buff.shenfen ].die == 1) return; // 都死了不用走后续程序了
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , c);
}
void bedamage_bedamage_1 (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 损伤计算和 position = 1000
	c->sum = c->value * c->magnification_ride + c->magnification_add; // 计算造成的损伤 
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , c);
}
//void bedamage_qinshi_bedp (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 侵蚀损伤的50物理乘区 
//	if (c->type_damage == 1) c->magnification *= 1.5; // 受到物理伤害时，最终提升50% 
//	b->next->hanshu (a , b->next , c);
//}
void bedamage_shenjing (struct assemble *a , struct control * b , struct control_transfer *c) { // 眩晕 
	c->vertigo = 1; 
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}
//const int physical_type = 1 ; // 物理 
//const int spell_type    = 2 ; // 法术 
//const int real_type     = 3 ; // 真伤 
//const int churn_type    = 4 ; // 流失 
void bedamage_zhuoran_befakang (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 灼燃损伤的法术乘区 
	if (c->type_damage == spell_type) 
	{ // 法伤 
		float i = a->play[ c->target_damage ].value[ spell_type ]; 
		if (i > 0) c->magnification *= 1 + i * 0.01;
	}
	b->next->hanshu (a , b->next , c);
}
void bedamage_zhuoran_DoT (struct assemble *a , struct attribute_huihe *b) { // 灼燃损伤的dot  
//	if (a->play[ b->buff.shenfen ].die == 1) return; // 都死了不用走后续程序了
	add_cause_damage_max (a , 200 , 1 , 0 , -1 , b->buff.shenfen , -1 , spell_type , 1); // 200伤害 倍率1 附伤 无来源 目标b->buff.shenfen 技能无来源 法伤 dot 
	if(b->next != NULL) b->next->hanshu (a , b->next); // 200点法伤
}
void bedamage_silie_DoT (struct assemble *a , struct attribute_huihe *b) { // 撕裂损伤的dot  
//	if (a->play[ b->buff.shenfen ].die == 1) return; // 都死了不用走后续程序了
	add_cause_damage_max (a , tiqucanshu (a , b->buff.shenfen , 3) * 0.1 , 1 , 0 , -1 , b->buff.shenfen , -1 , physical_type , 1); // 伤害 倍率1 附伤 无来源 目标shenfen 技能无来源 物伤 dot 
	if(b->next != NULL) b->next->hanshu (a , b->next); // 10%血量上限的物伤 
}
//void bedamage_silie_be (struct assemble *a , struct cause_damage *b , struct cause_damage_transfer *c) { // 撕裂损伤的30直伤乘区 
//	if (c->type_direct_damage == 1) c->magnification *= 1.3; // 受到直伤时，最终提升30% 
//	b->next->hanshu (a , b->next , c);
//}
void bedamage_diaowang_DoT (struct assemble *a , struct attribute_huihe *b) { // 凋亡损伤的dot  
//	if (a->play[ b->buff.shenfen ].die == 1) return; // 都死了不用走后续程序了
	add_cause_damage_max (a , 100 , 1 , 0 , -1 , b->buff.shenfen , -1 , real_type , 1); // 100伤害 倍率1 附伤 无来源 目标b->buff.shenfen 技能无来源 真伤 dot 
	if(b->next != NULL) b->next->hanshu (a , b->next); 
}
void bedamage_diaowang_parametersum (struct assemble *a , struct parametersum *b , struct parametersum_transfer *c) { // 凋亡攻击力减半 
	if(b->next != NULL) b->next->hanshu (a , b->next , c); 
	if(b == NULL) return;
	c->sum *= 0.5 ; 
}
void bedamage_bedamage_end (struct assemble *a , struct bedamage *b , struct bedamage_transfer *c) { // 损伤爆发 position = 2000 还未完工 已完工 
// 为什么 add_buff_success必须内容在它定义前呢 
	int i = b->buff.shenfen;
	int lx = c->leixing ;
	int id = - 10 - lx; 
	int success = 0 ;
	if (c->sum > 0 && ! a->play[ b->buff.shenfen ].die ) // 判断是否有造成损伤 
	{ 
//print_13("@d  @f   114514\n",i,c->sum);
	    if (lx == 1)  // 侵蚀损伤 
		{ 
			a->play[ i ].bedamage_parametersum[ lx ] += c->sum ;
			while ( a->play[ i ].bedamage_parametersum[ lx ] >= 1000 ) 
			{ 
				if ( a->play[ b->buff.shenfen ].die )
				{
					a->play[ i ].bedamage_parametersum[ lx ] -= 1000; 
		            c->baofa ++; // 记录损伤爆发次数 
					continue;
				}
		    	print_all ("@s侵蚀损伤爆发\n", a->play[ i ].name ); 
//		    	print_all ("@s侵蚀损伤爆发 @f\n", a->play[ i ].name , a->play[ i ].bedamage_parametersum[ lx ]); 
				a->play[ i ].bedamage_parametersum[ lx ] -= 1000; 
		    	//添加减防 
//				add_buff_xitong(a, "侵蚀损伤的减防" , 11, -1, 4,   // skills1_3_3 的被添加dot
//				"shenfen", i, "id", id, "storeymax", -1, "assemble", "beaddbuff"); 
		    	struct beaddbuff_transfer p1;
		    	struct buff p5; 
				int storeydp = 0 ; 
				
				add_buff_xitong(a, "侵蚀损伤的物理乘区" , 15, 1, 6, // 受到物理伤害时，最终提升50% 
				"id", id, "qingchu", 0, "shenfen", i, "inti", 3, 1, 0, 0x31, "floati0", 1.5, "position", 1500);
				if(add_buff_xitong(a, "侵蚀损伤的减防" , 11, -1, 6, 
				"id", id, "qingchu", 0, "shenfen", i, "storeymax", -1, "inti0", 0, "floati0", float(-100)))
				{
					struct parametersum *p2 = xunzhao_parametersum (& (a->play[ i ].parametersum[1]) , id , 500 , &success ) ; 
					if (success) storeydp = p2->buff.storey;
				}
		    	//造成物伤 // 造成storeydp*100 的物理附伤 
				if(storeydp) add_cause_damage_max (a , 100 * storeydp , 1 , 0 , -1 , i , -1 , 1 , 0); // 伤害100storeydp 倍率1 附伤 无来源 目标shenfen 技能无来源 物伤 非dot 
	            c->baofa ++; // 记录损伤爆发次数 
			}
		} 
		else  // 检测是否处于损伤冷却期 
		{
			xunzhao_list (& (a->play[ i ].list) , id , 0 , &success) ;
			if (success) c->yichu = c->sum; // 已经处于爆发，直接将数值记录为溢出值 
			else  // 没冷却 
			{ 
				float * epi =& (a->play[ i ].bedamage_parametersum[ lx ]); // 提取目标现有对应已有的损伤值 
				* epi += c->sum; 
				if(* epi >= 1000) // 超过1000 损伤爆发 
				{     
		            switch ( lx )
					{
						case 0: print_all ("@s神经损伤爆发\n" , a->play[ i ].name ); break;
				    	case 2: print_all ("@s灼燃损伤爆发\n" , a->play[ i ].name ); break; 
				    	case 3: print_all ("@s撕裂损伤爆发\n" , a->play[ i ].name ); break; 
				    	case 4: print_all ("@s凋亡损伤爆发\n" , a->play[ i ].name ); break; 
					} 
					c->baofa = 1; // 记录损伤爆发 
			    	c->yichu = * epi - 1000; // 记录溢出值 
			    	* epi = 0; // 损伤清零 // 开始损伤爆发的效果 
				    struct buff p5; 
				    if ( lx ) // 除神经以外的添加dot 
				    {
				    	char name[30];
				    	void (*hanshu)(struct assemble *a , struct attribute_huihe *b) = NULL;
				    	if ( lx == 2 ) 
						{
							hanshu = bedamage_zhuoran_DoT; 
							strcpy (name , "灼燃损伤的持续伤害");
						}
				    	else if ( lx == 3 ) 
				    	{
							hanshu = bedamage_silie_DoT; 
							strcpy (name , "撕裂损伤的持续伤害");	
						}
				    	else if ( lx == 4 ) 
				    	{
							hanshu = bedamage_diaowang_DoT; 
							strcpy (name , "凋亡损伤的持续伤害");
						}
				    	else cuowu(0);
						add_buff_xitong(a, name, 18, 3, 3, "shenfen", i, "id", id, "hanshu_buff", hanshu);
					}
			    	if(lx == 0)  // 神经损伤 
					{   
						add_cause_damage_max (a , 200 , 1 , 0 , -1 , i , -1 , 3 , 0); // 两百点真伤 
						add_buff_xitong(a, "神经损伤的眩晕", 1, 1, 2, "shenfen", i, "id", id);
					}
					else if(lx == 2) // 灼燃损伤 
					{   
						add_buff_xitong(a, "灼燃损伤的20减抗", 12, 3, 5, 
						"shenfen", i, "id", id, "qingchu", 0, "inti0", 0, "floati0", float(-20));
						add_buff_xitong(a, "灼燃损伤的法术乘区", 15, 3, 5, 
						"shenfen", i, "id", id, "qingchu", 0, "hanshu_buff", bedamage_zhuoran_befakang, "position", 1500);
					}
					else if(lx == 3)  // 撕裂损伤 
					{ 
						add_buff_xitong(a, "撕裂损伤的直伤乘区" , 15, 3, 6, // 受到直伤时，最终提升30% 
						"id", id, "qingchu", 0, "shenfen", i, "inti", 3, 1, 0, 0x27, "floati0", 1.3, "position", 1500);
					}
					else if(lx == 4)// 凋亡损伤  
					{  
						add_buff_xitong(a, "凋亡损伤的最终受治疗减少50%", 21, 3, 7, 
						"id", id, "shenfen", i, "zhengfu", -1, "qingchu", 0, "position", 1500, "floati0", 0.5, 
						"hanshu_buff", treatment_beilv_hanshu_xitong);
						
						add_buff_xitong(a, "凋亡损伤的最终攻击力减少50%", 10, 3, 7, 
						"id", id, "shenfen", i, "zhengfu", -1, "qingchu", 0, "position", 900, "floati0", 0.5, 
						"hanshu_buff", parametersum_beilv_hanshu_xitong);
					}
					else cuowu(0); // 错误   
					// 开始给予目标损伤冷却
					// 神经损伤冷却为2 
					char name[20];
					if (lx == 0) strcpy (name , "神经损伤爆发中");
					else if (lx == 2) strcpy (name , "灼燃损伤爆发中");
					else if (lx == 3) strcpy (name , "撕裂损伤爆发中");
					else if (lx == 4) strcpy (name , "凋亡损伤爆发中");
					add_buff_xitong(a, name, 0, 3 - (!lx), 3, "id", id, "shenfen", i, "assemble", "list");
					
//					if (add_buff_success (a , &p5 , 3 - (!lx) , i , 0 , 0 , -1 , id , 0 , 0 , -1))  // 可以添加 
//					{
//						struct list *p2 = xunzhao_list ( & (a->play[ i ].list) , p5.id , p5.position , &success); 
//						if (success) p2->buff.time = 3 - (!lx) ;
//						else 
//						{ // 目标初始没有,进行添加 
//							struct list* p1 = (struct list*) malloc (sizeof (struct list));
//							hanshu_list(p2 , p1);
//							p1->buff = p5; 
//							if (lx == 0) strcpy (p1->buff.name , "神经损伤冷却中");
//							else if (lx == 2) strcpy (p1->buff.name , "灼燃损伤冷却中");
//							else if (lx == 3) strcpy (p1->buff.name , "撕裂损伤冷却中");
//							else if (lx == 4) strcpy (p1->buff.name , "凋亡损伤冷却中");
//						}
//					}
					
//					if (add_buff_success (a , &p5 , 3 - (!lx) , i , 0 , 0 , -1 , id , 0 , 1 , -1)) // 可以添加 
//					{ 
////	print_all ("@d   @d   114514 \n",i,id);
//					    struct list * p = & (a->play[ i ].list); 
//				    	struct list * p1 = (struct list *) malloc (sizeof (struct list)); //将损伤冷却buff存在无函数列表list
//				    	hanshu_list (p , p1);
//				    	p1->buff = p5;
//						//p->buff.intimax = p->buff.floatimax = p->buff.floatshuzumax = p->buff.intshuzumax = 0; 
//					}
				}
			}
		}

//print_13("  32  @f  23 \n",a->play[ i ].bedamage_parametersum[ lx ]);
	}
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}

void attribute_huihe_DoT (struct assemble *a , struct attribute_huihe *b) { // dot 的系统初始函数 
	if (a->play[ b->buff.shenfen ].die == 1) return; // 都死了不用走后续程序了 
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void attribute_huihe_begin_DoT (struct assemble *a , struct attribute_huihe *b) { // 回合开始dot   position = 2000
	a->play[ b->buff.shenfen ].DoT.hanshu (a , & (a->play[ b->buff.shenfen ].DoT)); 
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next); 
}

void attribute_huihe_begin (struct assemble *a , struct attribute_huihe *b) {  // 单位回合开始系统初始函数 若当前页面小于75%，则切换至下一页 
	if(! (a->play[ b->buff.shenfen ].die)) 
	{
		if ( ( length - 2 ) * 0.75 < length_now ) open_new_page_fight () ; // 若当前页面小于75%，则切换至下一页
		if( b->buff.shenfen ) print_all ( "\n第@d个敌人：@s回合开始\n" , b->buff.shenfen , a->play[ b->buff.shenfen ].name ) ;
		else print_all ( "\n@s回合开始\n" , a->play[ b->buff.shenfen ].name ) ;
	    b->next->hanshu (a , b->next);//b->next != NULL && 
	} 
}  // a->play[ b->buff.shenfen ].die 为死亡判定
void show_attribute_playhp (struct assemble *a , struct attribute_huihe *b) { // 回合开始时的状态展示 (血量) 玩家专用  position = 4000
	print_all ("玩家血量剩余 @f \n", a->play[0].hp * tiqucanshu (a , 0 , 3));
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void attribute_huihe_begin_end (struct assemble *a , struct attribute_huihe *b) {  // 回合开始最后的 的系统函数   position = 10000
	a->play[ b->buff.shenfen ].img.hanshu (a , &(a->play[ b->buff.shenfen ].img)); // 回合中 (控制判定在里面) 
	a->play[ b->buff.shenfen ].end.hanshu (a , &(a->play[ b->buff.shenfen ].end)); // 回合后
} // 后续没有链表了？ 

void attribute_huihe_img (struct assemble *a , struct attribute_huihe *b) { // 回合中 系统初始函数  ，有控制时跳过 
	if (kongzhipandaun (a , b->buff.shenfen) != -1)  // 控制判定 
	{
		if(b->next != NULL && ! (a->play[ b->buff.shenfen ].die)) b->next->hanshu (a , b->next);  
	}
	else print_all("受到控制效果，无法行动\n");
}
void attribute_huihe_img_1 (struct assemble *a , struct attribute_huihe *b) { // 回合中展示敌人数据  position = 1000  玩家专用 
	a->showenemy.hanshu (a , & (a->showenemy) , 1);
	b->next->hanshu (a , b->next);
}
void attribute_huihe_img_2 (struct assemble *a , struct attribute_huihe *b) { // 回合中选择技能  position = 2000 
	if (kongzhipandaun (a , b->buff.shenfen) != -1) 
	{ // 多次检测防止出错 
		a->play[ b->buff.shenfen ].chooseskills.hanshu (a , & (a->play[ b->buff.shenfen ].chooseskills)); 
		b->next->hanshu (a , b->next);
	}
}
void attribute_huihe_img_play (struct assemble *a , struct attribute_huihe *b) { // 回合中使用技能  position = 3000 玩家专用 还未完工
	if (kongzhipandaun (a , b->buff.shenfen) != -1) 
	{ // 使用技能 (-1时表示不能使用技能) 多次检测防止出错 
		int x = b->buff.shenfen;
		int i = a->play[ x ].choose; 
		if (i >= 0 && i < a->play[ x ].skillsmax) // 使用技能 
			a->play[ x ].skills[ i ].hanshu (a , & (a->play[ x ]) , & (a->play[ x ].skills[ i ])); 
		else // 其他情况 
		{ 
			if ( i == 5 ) // 嗑药 
			{
				if ( potion ) 
				{
					potion -- ; 
					print_all("@s 消耗一瓶药恢复血量\n", a->play[ x ].name );
					struct parametersum_transfer addhp; 
					addhp.value = tiqucanshu (a , b->buff.shenfen , 3) * 0.2; // 恢复20%生命上限的血量 
					a->play[ b->buff.shenfen ].treatment.hanshu (a , & (a->play[ b->buff.shenfen ].treatment) , & addhp);
				}
				else 
				{
					print_all ( "没有药瓶, 嗑药失败\n") ;
				}
			}
			else if ( i == 6 ) // 逃跑 
			{
				if ( a->escape != -1 ) 
				{
					print_all("@s 选择逃跑\n", a->play[ x ].name );
					a->escape = 1 ;
				}
				else 
				{
					print_all ( "本次战斗不能逃跑\n") ;
				}
			}
			else if ( i == 7 ) // 跳过 
			{
				print_all("@s 本回合不选择技能\n", a->play[ x ].name );
			}
		}
		if(b->next != NULL) b->next->hanshu (a , b->next);
	}
}
void attribute_huihe_img_enemy (struct assemble *a , struct attribute_huihe *b) { // 回合中使用技能  position = 3000 敌人专用 
	if (kongzhipandaun (a , b->buff.shenfen) != -1) // 使用技能 (-1时表示不能使用技能) 多次检测防止出错 
	{ 
		int x = b->buff.shenfen;
		int i = a->play[ x ].choose; 
		if (i >= 0 && i < a->play[ x ].skillsmax) 
			a->play[ x ].skills[ i ].hanshu (a , & (a->play[ x ]) , & (a->play[ x ].skills[ i ])); 
		if(b->next != NULL) b->next->hanshu (a , b->next);
	}
}

void attribute_huihe_end (struct assemble *a , struct attribute_huihe *b) { // 回合后 的 系统初始函数
	
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next);
}
void attribute_huihe_end_time (struct assemble *a , struct attribute_huihe *b) { // 回合后单位结算buff持续时间 position = 5000
	for ( int i = 0 ; i < a->play[ b->buff.shenfen ].skillsmax ; i ++ )
		if ( a->play[ b->buff.shenfen ].skills[ i ].cd > 0 ) a->play[ b->buff.shenfen ].skills[ i ].cd -- ;
	struct buff *buff_p; 
	
	struct cause_damage *p1 = & (a->play[ b->buff.shenfen ].cause);  
	while (p1->next != NULL) {
		p1 = p1->next; 
		buff_p = &p1->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_cause_damage (p1);  // 剩余持续时间为零 
	}
	p1 = & (a->play[ b->buff.shenfen ].be);
	while (p1->next != NULL) {
		p1 = p1->next; 
		buff_p = &p1->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_cause_damage (p1);  // 剩余持续时间为零 
	}
	struct parametersum * p2 = & (a->play[ b->buff.shenfen ].treatment);  
	while (p2->next != NULL) {
		p2 = p2->next; 
		buff_p = &p2->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_parametersum (p2);  // 剩余持续时间为零 
	}
	for (int i = 0; i < 4; i ++) {
		p2 = & (a->play[ b->buff.shenfen ].parametersum[ i ]);  
		while (p2->next != NULL) {
			p2 = p2->next; 
			buff_p = &p2->buff;
			if ( buff_p->hanshu(a, buff_p) ) clear_parametersum (p2);  // 剩余持续时间为零 
		}
	}
	struct beaddbuff *p3 = & (a->play[ b->buff.shenfen ].beaddbuff);  
	while (p3->next != NULL) {
		p3 = p3->next; 
		buff_p = &p3->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_beaddbuff (p3);  // 剩余持续时间为零 
	}
	struct bedamage *p4 = & (a->play[ b->buff.shenfen ].bedamage);  
	while (p4->next != NULL) {
		p4 = p4->next; 
		buff_p = &p4->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_bedamage (p4);  // 剩余持续时间为零 
	}
	struct attribute_huihe * p5 = & (a->play[ b->buff.shenfen ].DoT);  
	while (p5->next != NULL) {
		p5 = p5->next; 
		buff_p = &p5->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p5);  // 剩余持续时间为零 
	}
	p5 = & (a->play[ b->buff.shenfen ].begin);  
	while (p5->next != NULL) {
		p5 = p5->next; 
		buff_p = &p5->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p5);  // 剩余持续时间为零 
	}
	p5 = & (a->play[ b->buff.shenfen ].img);  
	while (p5->next != NULL) {
		p5 = p5->next; 
		buff_p = &p5->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p5);  // 剩余持续时间为零 
	}
	p5 = & (a->play[ b->buff.shenfen ].end);  
	while (p5->next != NULL) {
		p5 = p5->next; 
		buff_p = &p5->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p5);  // 剩余持续时间为零 
	}
	p5 = & (a->play[ b->buff.shenfen ].additional);  
	while (p5->next != NULL) {
		p5 = p5->next; 
		buff_p = &p5->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p5);  // 剩余持续时间为零 
	}
	p5 = & (a->play[ b->buff.shenfen ].chooseskills);  
	while (p5->next != NULL) {
		p5 = p5->next; 
		buff_p = &p5->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p5);  // 剩余持续时间为零 
	}
	p5 = & (a->play[ b->buff.shenfen ].choosegoal);  
	while (p5->next != NULL) {
		p5 = p5->next; 
		buff_p = &p5->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p5);  // 剩余持续时间为零 
	}
	struct control * p6 = & (a->play[ b->buff.shenfen ].control);  
	while (p6->next != NULL) {
		p6 = p6->next;
		buff_p = &p6->buff; 
		if ( buff_p->hanshu(a, buff_p) ) clear_control (p6);  // 剩余持续时间为零 
	}
	struct list * p7 = & (a->play[ b->buff.shenfen ].list);  
	while (p7->next != NULL) {
		p7 = p7->next;
		buff_p = &p7->buff; 
		if ( buff_p->hanshu(a, buff_p) ) clear_list (p7);  // 剩余持续时间为零 
	}
	if(b->next != NULL) b->next->hanshu (a , b->next);
}

void attribute_huihe_additional (struct assemble *a , struct attribute_huihe *b) { // 额外回合 系统初始函数 若玩家当前页面小于75%，则切换至下一页
	if(! (a->play[ b->buff.shenfen ].die)) 
	{
		if ( (! b->buff.shenfen) && ( length - 2 ) * 0.75 < length_now ) open_new_page_fight () ; // 若当前页面小于75%，则切换至下一页
	    if(b->next != NULL) b->next->hanshu (a , b->next); 
	}
}
void attribute_huihe_additional_img (struct assemble *a , struct attribute_huihe *b) { // 额外回合进行中  position = 5000
	a->play[ b->buff.shenfen ].img.hanshu (a , &(a->play[ b->buff.shenfen ].img)); // 回合中 (控制判定在里面) 
	if(b->next != NULL) b->next->hanshu (a , b->next); 
} 

void attribute_huihe_chooseskills (struct assemble *a , struct attribute_huihe *b) { // 选择技能  系统初始函数  和选药水一样还未完工
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next);
	int i = b->buff.shenfen; 
//		print_all ("@d\n",a->play[ i ].choose);
//		if ( a->play[ i ].choose < 0 || a->play[ i ].choose >= a->play[ i ].skillsmax ) print_all ("@s 选择技能失败\n" , a->play[ i ].name ); 
	if ( a->play[ i ].choose == -1 ) print_all ("@s 选择技能失败\n" , a->play[ i ].name ); // 选择技能失败时， choose == -1 ，不能释放技能 
	else if ( a->play[ i ].choose >= 0 && a->play[ i ].choose < a->play[ i ].skillsmax )
	{
		print_all("@s 使用 @s \n", a->play[ i ].name , a->play[ i ].skills[ a->play[ i ].choose ].skillsname);
	}
	else if ( !i )
	{
		if ( a->play[ i ].choose == 5 ) // 嗑药 
		{
			print_all("@s 本回合选择嗑药\n", a->play[ i ].name );
		}
		else if ( a->play[ i ].choose == 6 ) // 逃跑 
		{
			print_all("@s 本回合选择逃跑\n", a->play[ i ].name );
		}
		else if ( a->play[ i ].choose == 7 ) // 跳过 
		{
//			print_all("@s 本回合不选择技能\n", a->play[ i ].name );
		}
		else 
		{
			a->play[ i ].choose == -1 ;
			print_all ("@s 选择技能失败\n" , a->play[ i ].name );
		}
	}
}
void menu_from_fight ( struct assemble *a ) { // 战斗菜单 还未完成 
	int now = 0 , now_i = 0 ;
	char charp1 ;
while( 1 )
{
	big_broder ();
	print_13 ( " 输入X退出菜单");
	text_interval (); 
	print_13 ( "输入T调节屏幕");
	text_interval (); 
	print_13 ( "输入P打印敌人数据");
	text_interval (); 
	print_13 ( "输入C详细查看敌人");
	text_interval (); 
	print_13 ( "输入Z查看该单位buff\n");
//	for ( int i = 0 ; i < width - 1 ; i ++ ) printf ( "￣" ) ; //这玩意两字节 v
//	length_now ++ ;
//	gotoxy ( width_now , length_now ) ; 
	print_zi_toend ( -93 , -2 , -1 );
	int i_length[6] = { 0 } , i_width[6] = { 0 } , i_succes[6] = { 0 } ;
	for ( int j = 0 ; j < 6 ; j ++ ) 
	{
		i_length[ j ] = length_now ;
		i_width[ j ] = width_now ;
		if ( a->play[j].die && j != 0 ) i_succes[ j ] = 0 ;
		else
		{
			i_succes[ j ] = 1 ;
			print_13("    @s \n",a->play[j].name);  // 给箭头留空间 
		}
	}
	open_new_line ( -1 ) ;
	print_all(" 输入w/s更换目标\n");
//	for ( int i = 0 ; i < ( width_end - width_now ) / 2 ; i ++ ) printf ( "￣" ) ; //这玩意两字节 	
//	gotoxy ( width_now , length_now + 1 ) ; 
	print_zi_toend ( -93 , -2 , -1 );
//	for( int i = 0 ; i < width_end - width_now ; i ++ ) printf( "_" ) ; // 这玩意一字节 
	print_character_toend ( '_' , -1 );
//	length_now += 2 ;
	gotoxy ( width_now , length_now ) ; 
//getch();
	print_all (" @d:名称：@s  生命值：@f  攻击力：@f  防御力:@f  法抗：@f\n", now, a->play[now].name, tiqucanshu (a, now, 3) * a->play[now].hp,
	tiqucanshu (a, now, 0) , tiqucanshu (a, now, 1) , tiqucanshu (a, now, 2) );
	print_all ("当前血量百分比：@f  生命值上限：@f  基础生命值：@f  基础攻击力：@f  基础防御力:@f  基础法抗：@f\n", 
	a->play[now].hp, tiqucanshu (a, now, 3) , a->play[now].value[3],a->play[now].value[0], a->play[now].value[1], a->play[now].value[2]);
	for(int i = 0; i < a->play[now].skillsmax; i++) if(a->play[now].skills[i].cd) 
		print_all ("技能: @s 冷却中: @d  ",a->play[now].skills[i].skillsname, a->play[now].skills[i].cd);
	open_new_line ( -1 ) ;
	 
	for ( int x1 = 0 ; x1 < 5 ; x1 ++ ) if ( a->play[now].bedamage_parametersum[ x1 ]) 
	{
		switch ( x1 ) 
		{
		    	case 0: print_all ("神经损伤：@f   " , a->play[now].bedamage_parametersum[ x1 ]); break; 
		    	case 1: print_all ("侵蚀损伤：@f   " , a->play[now].bedamage_parametersum[ x1 ]); break; 
		    	case 2: print_all ("灼燃损伤：@f   " , a->play[now].bedamage_parametersum[ x1 ]); break; 
		    	case 3: print_all ("撕裂损伤：@f   " , a->play[now].bedamage_parametersum[ x1 ]); break; 
		    	case 4: print_all ("凋亡损伤：@f" , a->play[now].bedamage_parametersum[ x1 ]); break; 
		}
	}
	open_new_line ( -1 ) ; // 若打印指针不在开头，则换行 
	if(now > 0)
	{
		enemy_description(a->play[now].id, 0);//打印敌人简单描述 
	}
	
	while (1) 
	{
		if ( now != now_i ) 
		{
			now_i = now ; 
			break ;
		}
		charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
		if ( charp1 == 'w' ) // 往上 
		{
			for ( int i = now - 1 ; i >= 0 ; i -- ) if ( i_succes[ i ]) 
			{
				now = i ;
				break ;
			} 
		}
		else if ( charp1 == 's' ) // 往下 
		{
			for ( int i = now + 1 ; i < 6 ; i ++ ) if ( i_succes[ i ]) 
			{
				now = i ;
				break ;
			} 
		}
		else
		{
			if ( charp1 == 'x' || charp1 == 'p' ) break ;
			else if ( charp1 == 't' ) 
			{
				screen_debug () ; // 调节屏幕
				break ;
			}
			else if ( charp1 == 'c' ) 
			{
				enemy_description(a->play[now].id, 1);//打印敌人详细描述 
				break ;
			}
			else if ( charp1 == 'z' ) 
			{
				system("cls"); //清屏
				printf (" %d:名称：%s | 生命值：%.2f\n", now, a->play[now].name, tiqucanshu (a, now, 3) * a->play[now].hp);
				printf ("  造成伤害----\n");
				struct cause_damage *p1 = & (a->play[ now ].cause);  
				while (p1->next != NULL) {
					p1 = p1->next; 
					if (p1->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p1->buff.name , p1->buff.storey , p1->buff.time ); 
				}
				printf ("  受到伤害----\n");
				p1 = & (a->play[ now ].be);
				while (p1->next != NULL) {
					p1 = p1->next; 
					if (p1->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p1->buff.name , p1->buff.storey , p1->buff.time ); 
				}
				printf ("  受治疗----\n");
				struct parametersum * p2 = & (a->play[ now ].treatment);  
				while (p2->next != NULL) {
					p2 = p2->next; 
					if (p2->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p2->buff.name , p2->buff.storey , p2->buff.time ); //这里曾经p1没改成p2导致流萤技能测试时名字时间层数对不上 
				}
				printf ("  数值加成----\n");
				for (int i = 0; i < 4; i ++) {
					p2 = & (a->play[ now ].parametersum[ i ]);  
					while (p2->next != NULL) {
						p2 = p2->next; 
						if (p2->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p2->buff.name , p2->buff.storey , p2->buff.time ); 
					}
				}
				printf ("  被添加buff----\n");
				struct beaddbuff *p3 = & (a->play[ now ].beaddbuff);  
				while (p3->next != NULL) {
					p3 = p3->next; 
					if (p3->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p3->buff.name , p3->buff.storey , p3->buff.time ); 
				}
				printf ("  被添加损伤----\n");
				struct bedamage *p4 = & (a->play[ now ].bedamage);  
				while (p4->next != NULL) {
					p4 = p4->next; 
					if (p4->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p4->buff.name , p4->buff.storey , p4->buff.time ); 
				}
				printf ("  dot----\n");
				struct attribute_huihe * p5 = & (a->play[ now ].DoT);  
				while (p5->next != NULL) {
					p5 = p5->next; 
					if (p5->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p5->buff.name , p5->buff.storey , p5->buff.time ); 
				}
				printf ("  回合开始----\n");
				p5 = & (a->play[ now ].begin);  
				while (p5->next != NULL) {
					p5 = p5->next; 
					if (p5->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p5->buff.name , p5->buff.storey , p5->buff.time ); 
				}
				printf ("  回合进行----\n");
				p5 = & (a->play[ now ].img);  
				while (p5->next != NULL) {
					p5 = p5->next; 
					if (p5->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p5->buff.name , p5->buff.storey , p5->buff.time ); 
				}
				printf ("  回合结束----\n");
				p5 = & (a->play[ now ].end);  
				while (p5->next != NULL) {
					p5 = p5->next; 
					if (p5->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p5->buff.name , p5->buff.storey , p5->buff.time ); 
				}
				printf ("  额外回合----\n");
				p5 = & (a->play[ now ].additional);  
				while (p5->next != NULL) {
					p5 = p5->next; 
					if (p5->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p5->buff.name , p5->buff.storey , p5->buff.time ); 
				}
				printf ("  选择技能----\n");
				p5 = & (a->play[ now ].chooseskills);  
				while (p5->next != NULL) {
					p5 = p5->next; 
					if (p5->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p5->buff.name , p5->buff.storey , p5->buff.time ); 
				}
				printf ("  选择目标----\n");
				p5 = & (a->play[ now ].choosegoal);  
				while (p5->next != NULL) {
					p5 = p5->next; 
					if (p5->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p5->buff.name , p5->buff.storey , p5->buff.time ); 
				}
				printf ("  控制----\n");
				struct control * p6 = & (a->play[ now ].control);  
				while (p6->next != NULL) {
					p6 = p6->next; 
					if (p6->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p6->buff.name , p6->buff.storey , p6->buff.time ); 
				}
				printf ("  列表----\n");
				struct list * p7 = & (a->play[ now ].list);  
				while (p7->next != NULL) {
					p7 = p7->next; 
					if (p7->buff.id != -1) printf ( "%s: 层数%d, 持续时间%d\n" , p7->buff.name , p7->buff.storey , p7->buff.time ); 
				}
				wait_to_touch ();
//				printf("输入任意键退出");
//				getch();
				system("cls"); //清屏
			}
			else continue ; // 除了ad进入到这里后选了上面的就要清屏 
			break ;
	//	print_13 ( "输入X退出菜单  |  ");
	//	print_13 ( "输入P调节屏幕  |  ");
	//	print_13 ( "输入C查看该单位技能  |  ");
	//	print_13 ( "输入Z查看该单位buff  |  ");
		}
	}
	if ( charp1 == 'x' || charp1 == 'p' ) break ;
}
	produce_big_broder_1 () ; 
	if ( charp1 == 'p' ) a->showenemy.hanshu (a , & (a->showenemy) , 1);
}
void attribute_huihe_chooseskills_play (struct assemble *a , struct attribute_huihe *b) { // 选择技能  position = 1000 玩家专用 还未完工
	open_new_line ( -1 ) ;
	int now = 7 ; // 记录选择 初始默认选择跳过 
	while ( 1 )
	{
		int i_length[ 8 ] = { 0 } , i_width[ 8 ] = { 0 } , i_succes[ 8 ] = { 0 } , weiji = -2 ; 
		// 5+3表示最多5个技能和嗑药 逃跑 跳过 i_succes存储对应技能能否被选 
//		int i_length[ a->play[ b->buff.shenfen ].skillsmax ] = { 0 } , i_width[ a->play[ b->buff.shenfen ].skillsmax ] = { 0 } ; // VAL
//		int i_succes[ a->play[ b->buff.shenfen ].skillsmax ] = { 0 } , weiji = -2 ; // 5表示最多5个技能 
		while  ( 1 )
		{
			int shibai = 0 ; // 重新循环判断 
			weiji ++ ; // 最多循环两次 只有屏幕溢出才跳出循环 需要跳两次说明屏幕长度不够了 
			if ( weiji > 0 ) 
			{
				print_all ("警告，屏幕长度不够！");
				cuowu(10);
			}
			int i1 = length_now , i2 = width_now , j ; // 记录数据 
			for ( j = 0 ; j < a->play[ b->buff.shenfen ].skillsmax ; j ++ ) 
			{
				i_length[ j ] = length_now , i_width[ j ] = width_now ; // 记录打印位置 
				if ( a->play[ b->buff.shenfen ].skills[ j ].cd > 0 ) // cd中 
				{
					i_succes[ j ] = 0 ; // 不会选到该技能 
					color(8);
					print_all("    @d: @s (冷却中 @d) ", j + 1 , a->play[ b->buff.shenfen ].skills[ j ].skillsname , a->play[ b->buff.shenfen ].skills[ j ].cd );
					if ( j >= 0 && j < a->play[ b->buff.shenfen ].skillsmax && a->play[ b->buff.shenfen ].skills[ j ].showskills != playskills_NULL ) 
					a->play[ b->buff.shenfen ].skills[ j ].showskills ( a , & ( a->play[ b->buff.shenfen ]) , & ( a->play[ b->buff.shenfen ].skills[ j ]) ) ;
					color( color_now );
				}
				else
				{
					i_succes[ j ] = 1 ; // 可以选到该技能
					print_all("    @d: @s ", j + 1 , a->play[ b->buff.shenfen ].skills[ j ].skillsname);
					if ( j >= 0 && j < a->play[ b->buff.shenfen ].skillsmax && a->play[ b->buff.shenfen ].skills[ j ].showskills != playskills_NULL ) 
					a->play[ b->buff.shenfen ].skills[ j ].showskills ( a , & ( a->play[ b->buff.shenfen ]) , & ( a->play[ b->buff.shenfen ].skills[ j ]) ) ;
				}
				open_new_line (-1); // 开启新的一行 
				if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
				{
					shibai = 1 ; // 准备重新循环 
					break ;
				}
			}
			
			i_length[5] = length_now , i_width[5] = width_now ; // 记录打印位置 
			if ( potion ) // 还有药 
			{
				i_succes[5] = 1 ;
				print_all ( "    @d: 使用药瓶恢复血量(当前拥有: @d)", j + 1 , potion ) ;
			}
			else // 没药了 
			{
				i_succes[5] = 0 ;
				color(8);
				print_all ( "    @d: 没有药瓶了", j + 1) ;
				color( color_now );
			}
			j ++ ;
			if ( length_now < i1 ) shibai = 1 ; // 准备重新循环 
			open_new_line (-1); // 开启新的一行 
			
			i_length[6] = length_now , i_width[6] = width_now ; // 记录打印位置 
			if ( a->escape != -1 ) // 能跑 
			{
				i_succes[6] = 1 ;
				print_all ( "    @d: 逃跑", j + 1 ) ;
			}
			else // 没药了 
			{
				i_succes[6] = 0 ;
				color(8);
				print_all ( "    @d: 本次战斗不能逃跑", j + 1) ;
				color( color_now );
			}
			j ++ ;
			if ( length_now < i1 ) shibai = 1 ; // 准备重新循环 
			open_new_line (-1); // 开启新的一行 
			
			i_length[ 7 ] = length_now , i_width[ 7 ] = width_now ; // 记录打印位置 
			i_succes[ 7 ] = 1 ;
			print_all ( "    @d: 跳过, 不选择技能", j + 1) ;
			if ( length_now < i1 ) shibai = 1 ; // 准备重新循环 
			open_new_line (-1); // 开启新的一行 
			
			if ( shibai ) // 重新循环 
			{
				produce_big_broder_1 (); // 重新打印边框 
				continue ; 
			}
			print_all("输入选择的技能(通过ws上下移动)，输入换行进行确定\n");
			if ( length_now < i1 ) // 检测到下一页 
			{
				produce_big_broder_1 ();
			}
			else break ; // 跳出该循环的唯一方式 
		}
		int choose = a->play[ b->buff.shenfen ].choose , max = 8 ; 
		if ( choose >= 0 && choose < max && i_succes[ choose ]) now = choose ; // 如果玩家当前选择没毛病，则选择为该值 
		else // 有毛病 
			for ( int i = 0 ; i < max ; i ++ ) // 从0开始找一个行的 
			if ( i_succes[ i ]) 
			{
				now = i ;
				break ;
			} 
		char charp1 ; // 箭头选择存储 
		while (1) 
		{
			charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
			if ( charp1 == 'w' ) // 往上 
			{
				for ( int i = now - 1 + max ; i > now - 1 ; i -- ) if ( i_succes[ i % max ]) 
				{
					now = i % max ;
					break ;
				} 
			}
			else if ( charp1 == 's' ) // 往下 
			{
				for ( int i = now + 1 ; i < now + 1 + max ; i ++ ) if ( i_succes[ i % max ]) 
				{
					now = i % max ;
					break ;
				} 
			}
			else if ( charp1 == 13 ) break ;// 换行 已选择完毕 退出选择 
			else if ( charp1 == 't' ) // 进入菜单 
			{ 
				menu_from_fight ( a ) ; 
				break ;
			}
		}
		if ( charp1 == 13 ) break ;// 换行 已选择完毕 退出选择
	}
	a->play[ b->buff.shenfen ].choose = now ;
	open_new_line ( 0 ) ;
	gotoxy ( width_begin , length_now ) ;
//	if ( a->play[ b->buff.shenfen ].skills[ a->play[ b->buff.shenfen ].choose ].cd ) 
//	{
//		a->play[ b->buff.shenfen ].choose = -1 ;
//		print_all("技能处于冷却中\n");
//	}
//	scanf ("%d", & (a->play[ b->buff.shenfen ].choose));
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void attribute_huihe_chooseskills_enemy (struct assemble *a , struct attribute_huihe *b) { // 选择技能  position = 1000 敌人专用 (可以修改) 
	a->play[ b->buff.shenfen ].choose = rand() % a->play[ b->buff.shenfen ].skillsmax ;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}

void attribute_huihe_choosegoal (struct assemble *a , struct attribute_huihe *b) { // 选择目标 系统初始函数
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next);
	if (!b->buff.shenfen && a->play[ b->buff.shenfen ].goal == -1 ) { // 选择目标失败时， goal == -1 ，此时不能 
		print_all ("@s选择目标失败\n",a->play[ b->buff.shenfen ].name);
	}
}
void attribute_huihe_choosegoal_play (struct assemble *a , struct attribute_huihe *b) { // 选择目标  position = 1000 玩家专用 
	int now = 0 , goal = a->play[ b->buff.shenfen ].goal ;
	if ( goal > 0 && goal < 6 && ! a->play[ goal ].die ) now = goal ;
	else for ( int i = 1 ; i < 6 ; i ++ ) if ( !a->play[i].die ) 
	{
		now = i ;
		break ;
	} 
	if ( now )
	{
		while ( 1 )
		{
			open_new_line ( -1 ) ; // 下面的6均表示为玩家加最多5个敌人=6，虽然玩家不出现数值有效只有5个 
			int i_length[6] = { 0 } , i_width[6] = { 0 } , i_succes[6] = { 0 } , weiji = -2 ;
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
				for ( int j = 1 ; j < 6 ; j ++ ) 
				{
					i_length[ j ] = length_now ;
					i_width[ j ] = width_now ;
					if ( a->play[j].die ) i_succes[ j ] = 0 ;
					else
					{
						i_succes[ j ] = 1 ;
						print_all("    ");  // 给箭头留空间 
						a->showenemy.next->hanshu (a , a->showenemy.next , j);
					}
					if ( length_now < i1 ) // 检测到下一页 open_new_page_fight ()
					{
						produce_big_broder_1 ();
						shibai = 1 ;
						break ;
					}
				}
				if ( shibai ) continue ;
				print_all("输入选择的目标(通过ws上下移动)，输入换行进行确定\n");
				if ( length_now < i1 ) // 检测到下一页 
				{
					produce_big_broder_1 ();
				}
				else break ;
			}
			char charp1 ;
			while (1) 
			{
				charp1 = jiantou ( i_width[ now ] + 1 , i_length[ now ]); 
				if ( charp1 == 'w' ) // 往上 
				{
					for ( int i = now - 1 + 6 ; i > now - 1 ; i -- ) if ( i_succes[ i % 6 ]) 
					{
						now = i % 6 ;
						break ;
					} 
				}
				else if ( charp1 == 's' ) // 往下 
				{
					for ( int i = now + 1 ; i < now + 1 + 6 ; i ++ ) if ( i_succes[ i % 6 ]) 
					{
						now = i % 6 ;
						break ;
					} 
				}
				else if ( charp1 == 13 ) break ;// 换行 
				else if ( charp1 == 't' ) // 进入菜单 
				{ 
					// 进入菜单
					menu_from_fight ( a ) ; 
					break ;
				}
			}
			if ( charp1 == 13 ) break ;
		}
		a->play[ b->buff.shenfen ].goal = now ;
		open_new_line ( 0 ) ;
		gotoxy ( width_begin , length_now ) ;
	} 
	else print_all("没有可选择目标，跳过选择\n");
//	int leng = length_now ;
//    print_all("输入选择的目标\n");
//    a->play[ b->buff.shenfen ].goal = getch() - 48;
//    while ( a->play[ b->buff.shenfen ].goal < 0 || a->play[ b->buff.shenfen ].goal > 5  ) // 小于0 或大于9 
//    {
//    	length_now = leng ; 
//    	gotoxy ( width_begin , length_now ) ;
//    	print_all("请输入正确的目标\n");
//    	a->play[ b->buff.shenfen ].choose = getch() - 48 - 1;
//	}
    if ( a->play[ b->buff.shenfen ].goal < 0 || a->play[ b->buff.shenfen ].goal > 5 ) a->play[ b->buff.shenfen ].goal = -1 ;
//	scanf ("%d", & (a->play[ b->buff.shenfen ].goal));
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void attribute_huihe_choosegoal_enemy (struct assemble *a , struct attribute_huihe *b) { // 选择目标  position = 1000 敌人专用 一般不修改 
	a->play[ b->buff.shenfen ].goal = 0 ; // 敌人选择一般都为玩家 
	if(b->next != NULL) b->next->hanshu (a , b->next);
}

void control_control (struct assemble *a , struct control * b , struct control_transfer * c) { // 控制  的系统初始函数 
	c->vertigo = c->frost = 0;   // 眩晕与冰冻  初始设定 0 
	if(b->next != NULL) b->next->hanshu (a , b->next , c);
}

void showenemy_showenemy (struct assemble *a , struct showenemy *b , int i) { // 展示敌人数据 (在选择技能前触发) 函数实现为 i 1 到 5 的顺序实现 
//	if(b->next != NULL) {
		for (int ii = 1; ii < 6; ii ++) 
			if ( !a->play[ii].die ) b->next->hanshu (a , b->next , ii); // 最好不要在此结构体有自毁 
//	}
}
void showenemy_showenemy_0 (struct assemble *a , struct showenemy *b , int i) { // 展示数据 position = 100
	print_all("第@d个敌人：@s " , i , a->play[ i ].name );
//	if(b->next != NULL) 
	b->next->hanshu (a , b->next , i);
}
void showenemy_showenemy_1 (struct assemble *a , struct showenemy *b , int i) { // 展示敌人血量  position = 2000
//	print_all("血量剩余 @f\n" , a->play[ i ].hp * tiqucanshu (a , i , 3));
	print_13("血量剩余 @f" , a->play[ i ].hp * tiqucanshu (a , i , 3));
	open_new_line ( 0 ) ; // 开启新的一行 
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}

void assemble_huihe_begin (struct assemble *a , struct attribute_huihe *b) { // 总回合开始 的系统初始函数
	gotoxy ( ( width_end + width_begin - 14 ) / 4 , length_now ) ; // 调整到左中间 
	print_all ("第 @d 回合开始\n", a->huihe); // 大约14格 
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void assemble_huihe_begin_end (struct assemble *a , struct attribute_huihe *b) { //总回合开始最后 的系统初始函数 position = 10000
	for (int i = 0; i < 6; i ++) 
	for (int j = 0; j < 6; j ++) 
	if (a->play[ j ].shunxu == i && a->play[ j ].die != 1) { // 按shunxu 
	a->play[ j ].begin.hanshu (a , & (a->play[ j ].begin)); // 执行单位 
		break; 
	}
	a->end.hanshu (a , & (a->end)); // 执行 总回合结束 函数 
}

void assemble_huihe_end (struct assemble *a , struct attribute_huihe *b) { // 总回合结束 的系统初始函数
	a->huihe ++ ;
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void assemble_huihe_end_time (struct assemble *a , struct attribute_huihe *b) { // 结算总回合的buff时间 position = 2000
	struct buff *buff_p; 
	struct attribute_huihe *p1 = & (a->begin);  
	while (p1->next != NULL) {
		p1 = p1->next; 
		buff_p = &p1->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p1);  // 剩余持续时间为零 
	}
	p1 = & (a->end);  
	while (p1->next != NULL) {
		p1 = p1->next; 
		buff_p = &p1->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_attribute_huihe (p1);  // 剩余持续时间为零 
	}
	struct showenemy *p2 = & (a->showenemy);  
	while (p2->next != NULL) {
		p2 = p2->next; 
		buff_p = &p2->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_showenemy (p2);  // 剩余持续时间为零 
	}
//p2 = & (a->assemble_beginbeaddbuff);  
//	while (p2 != NULL) {
//		print_all("   @d  123321  \n",p2->position );
//		p2 = p2->next; 
//	}
//getch();
	p2 = & (a->assemble_beginbeaddbuff);  
	while (p2->next != NULL) {
		p2 = p2->next; 
		buff_p = &p2->buff;
		if ( buff_p->hanshu(a, buff_p) ) clear_showenemy (p2);  // 剩余持续时间为零 
	}
//print_all("   114514    \n");
//getch();
	if(b->next != NULL) b->next->hanshu (a , b->next);
}
void showenemy_assemble_beginbeaddbuff (struct assemble *a , struct showenemy *b , int i) { // 敌人进入时添加buff i 为敌人进入的位置 
	if(b->next != NULL) b->next->hanshu (a , b->next , i);
}

// xunzhao函数原本返回值为 success，即原本没有*success 参数，但是发现不能通过参数指针改变指针指向，
// 导致改变指向只能通过返回值，进而导致success需要通过指针参数获取结果 ，最终形成这个样子 
struct parametersum * xunzhao_parametersum (struct parametersum *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) {// 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
}
    return p2; // 空了，没有添加 
}
struct cause_damage *xunzhao_cause_damage (struct cause_damage *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct bedamage *xunzhao_bedamage (struct bedamage *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct beaddbuff *xunzhao_beaddbuff (struct beaddbuff *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct attribute_huihe * xunzhao_attribute_huihe (struct attribute_huihe *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
//if(p2==)
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
//if ( id == 1013 ) printf("%d 321\n",position);
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct control * xunzhao_control (struct control *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct list * xunzhao_list (struct list *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
//print_all ("114514       @d   @d   \n",position,p2->buff.id);
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) 
		{
//print_all ("114514  114514     @d   @d   \n",p2->buff.position,p2->buff.id);
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
//print_all ("114514   4545140    @d   @d   \n",p2->buff.position,p2->buff.id);
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
//struct assemble_huihe * xunzhao_assemble_huihe (struct assemble_huihe *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
//	if ( success != NULL ) *success = 0 ;
//	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
//    if (p2->next->position < position) p2 = p2->next; 
//    else 
//	{ // 找到大致位置 
//    	p2 = p2->next; // 不考虑原指针 
//    	while (p2->position == position) 
//		if (p2->id == id) 
//		{
//			if ( success != NULL ) *success = 1; // 找到了
//			return p2 ;
//		}
//        else {
//        	if ( p2->next == NULL) return p2; // 空了，没有添加 
//        	p2 = p2->next;
//		}
//    	return p2->prev; 
//	}
//    return p2; // 空了，没有添加 
//}
struct showenemy * xunzhao_showenemy (struct showenemy *p2 , int id , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
void hanshu_cause_damage (struct cause_damage *a1 , struct cause_damage *a2) { // 将a2插在a1后面 
	a2->next = a1->next; 
	if (a1->next != NULL) a1->next->prev = a2; 
	a1->next = a2; 
	a2->prev = a1;
}
void hanshu_parametersum (struct parametersum * a1 , struct parametersum * a2) { // 将a2插在a1后面 
	a2->next = a1->next; 
	if (a1->next != NULL) a1->next->prev = a2; 
	a1->next = a2; 
	a2->prev = a1;
}
void hanshu_bedamage (struct bedamage *a1 , struct bedamage *a2) { // 将a2插在a1后面 
	a2->next = a1->next; 
	if (a1->next != NULL) a1->next->prev = a2; 
	a1->next = a2; 
	a2->prev = a1;
}
void hanshu_beaddbuff (struct beaddbuff *a1 , struct beaddbuff *a2) { // 将a2插在a1后面 
	a2->next = a1->next; 
	if (a1->next != NULL) a1->next->prev = a2; 
	a1->next = a2; 
	a2->prev = a1;
}
void hanshu_attribute_huihe (struct attribute_huihe * a1 , struct attribute_huihe * a2) { // 将a2插在a1后面 
	a2->next = a1->next; 
	if (a1->next != NULL) a1->next->prev = a2; 
	a1->next = a2; 
	a2->prev = a1;
}
void hanshu_control (struct control * a1 , struct control * a2) { // 将a2插在a1后面 
	a2->next = a1->next; 
	if (a1->next != NULL) a1->next->prev = a2; 
	a1->next = a2; 
	a2->prev = a1;
}
void hanshu_list (struct list * a1 , struct list * a2) { // 将a2插在a1后面 
	a2->next = a1->next; 
	if (a1->next != NULL) a1->next->prev = a2; 
	a1->next = a2; 
	a2->prev = a1;
}
void hanshu_showenemy (struct showenemy * a1 , struct showenemy * a2) { // 将a2插在a1后面 
	a2->next = a1->next; 
	if (a1->next != NULL) a1->next->prev = a2; 
	a1->next = a2; 
	a2->prev = a1;
}
void clear_cause_damage (struct cause_damage *p) { // 将 p 与前后断开，并将他的前后相互链接 
	if(p == NULL)
	{
		cuowu(10001);
		return;
	}
	p->prev->next = p->next; 
	if (p->next != NULL) p->next->prev = p->prev; 
	free(p); 
	p = NULL;
}
void clear_parametersum (struct parametersum * p) { // 将 p 与前后断开，并将他的前后相互链接 
	if(p == NULL)
	{
		cuowu(10001);
		return;
	}
	p->prev->next = p->next; 
	if (p->next != NULL) p->next->prev = p->prev; 
	free(p); 
	p = NULL;
}
void clear_bedamage (struct bedamage *p) { // 将 p 与前后断开，并将他的前后相互链接 
	if(p == NULL)
	{
		cuowu(10001);
		return;
	}
	p->prev->next = p->next; 
	if (p->next != NULL) p->next->prev = p->prev; 
	free(p); 
	p = NULL;
}
void clear_beaddbuff (struct beaddbuff *p) { // 将 p 与前后断开，并将他的前后相互链接 
	if(p == NULL)
	{
		cuowu(10001);
		return;
	}
	p->prev->next = p->next; 
	if (p->next != NULL) p->next->prev = p->prev; 
	free(p); 
	p = NULL;
}
void clear_attribute_huihe (struct attribute_huihe * p) { // 将 p 与前后断开，并将他的前后相互链接
	if(p == NULL)
	{
		cuowu(10001);
		return;
	}
	p->prev->next = p->next; 
	if (p->next != NULL) p->next->prev = p->prev; 
	free(p); 
	p = NULL;
}
void clear_control (struct control * p) { // 将 p 与前后断开，并将他的前后相互链接 
	if(p == NULL)
	{
		cuowu(10001);
		return;
	}
	p->prev->next = p->next; 
	if (p->next != NULL) p->next->prev = p->prev; 
	free(p); 
	p = NULL;
}
void clear_list (struct list * p) { // 将 p 与前后断开，并将他的前后相互链接 
	if(p == NULL)
	{
		cuowu(10001);
		return;
	}
	p->prev->next = p->next; 
	if (p->next != NULL) p->next->prev = p->prev; 
	free(p); 
	p = NULL;
}
void clear_showenemy (struct showenemy * p) { // 将 p 与前后断开，并将他的前后相互链接 
	if(p == NULL)
	{
		cuowu(10001);
		return;
	}
	p->prev->next = p->next; 
	if (p->next != NULL) p->next->prev = p->prev; 
	free(p); 
	p = NULL;
}

struct parametersum * xunzhao_mark_parametersum (struct parametersum *p2 , int id , int mark , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) {// 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id && p2->buff.mark == mark) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
}
    return p2; // 空了，没有添加 
}
struct cause_damage *xunzhao_mark_cause_damage (struct cause_damage *p2 , int id , int mark , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id && p2->buff.mark == mark) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct bedamage *xunzhao_mark_bedamage (struct bedamage *p2 , int id , int mark , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id && p2->buff.mark == mark) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct beaddbuff *xunzhao_mark_beaddbuff (struct beaddbuff *p2 , int id , int mark , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id && p2->buff.mark == mark) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct attribute_huihe * xunzhao_mark_attribute_huihe (struct attribute_huihe *p2 , int id , int mark , int position , int *success) { // p2 需要提前赋值目标链表头地址 
//if(p2==)
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id && p2->buff.mark == mark) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
//if ( id == 1013 ) printf("%d 321\n",position);
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct control * xunzhao_mark_control (struct control *p2 , int id , int mark , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id && p2->buff.mark == mark) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct list * xunzhao_mark_list (struct list *p2 , int id , int mark , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
//print_all ("114514       @d   @d   \n",position,p2->buff.id);
    	while (p2->buff.position == position) 
		if (p2->buff.id == id && p2->buff.mark == mark) 
		{
//print_all ("114514  114514     @d   @d   \n",p2->buff.position,p2->buff.id);
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
//print_all ("114514   4545140    @d   @d   \n",p2->buff.position,p2->buff.id);
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}
struct showenemy * xunzhao_mark_showenemy (struct showenemy *p2 , int id , int mark , int position , int *success) { // p2 需要提前赋值目标链表头地址 
	if ( success != NULL ) *success = 0 ;
	while (p2->next != NULL) // 如果返回一格指针NULL的地址，就无法通过返回的信息获取上下地址 ，position，id 及大致位置 
    if (p2->next->buff.position < position) p2 = p2->next; 
    else 
	{ // 找到大致位置 
    	p2 = p2->next; // 不考虑原指针 
    	while (p2->buff.position == position) 
		if (p2->buff.id == id && p2->buff.mark == mark) 
		{
			if ( success != NULL ) *success = 1; // 找到了
			return p2 ;
		}
        else {
        	if ( p2->next == NULL) return p2; // 空了，没有添加 
        	p2 = p2->next;
		}
    	return p2->prev; 
	}
    return p2; // 空了，没有添加 
}


