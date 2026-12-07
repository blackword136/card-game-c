
static void event_1(){
	print_all("你看到了一片迷雾笼罩的密林，空气中充斥着刺鼻难闻的气味，\n"); 
	print_all("透过令人窒息的瘴气，你看到远处树木环绕的泥坑中散落着一些货物，\n");
	print_all("不知道是哪个倒霉蛋留在这里的。\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[ 0 ] = length_now ;
	print_all("    一点迷雾而已，没什么问题。（消耗当前%20血量，获得11块钱）\n");
	i_length[ 1 ] = length_now ;
	print_all("    还是另寻他路\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13); // 检测换行输入
	big_broder (); // 生成边框  有清屏 
	if(now == 0)
	{
		print_all("刺鼻的迷雾腐蚀了你的皮肤，树林里的荆棘抽动着对你发起攻击，你现在明白为什么有人会把货物丢在这里了。\n");
		player_hp *= 0.8;
		get_money(11);
	}
	else print_all("没有必要为了这点东西冒险。\n");
}

static void event_2(){
	print_all("长途跋涉使队伍精疲力竭，你不得不选择停下脚步，扎营休憩，望着远方大地上的风景，想起那些还等着你们胜利消息的伙伴，这一切似乎都是值得的。\n");
	print_all("好好睡一觉。（血量回满,获得6瓶药瓶）\n");
	wait_to_touch();
	player_hp = 1; 
	get_potion(6);
	print_all("你感到思绪安静了下来，某种如火的意志在你休息的时候无声燃烧。直到你重新睁眼，你知道自己准备好了。\n");
}

static void event_3(){
	print_all("你在空地上发现了小绵羊的聚落。白色的小家伙们团在一起，就像一床绒被子。\n");
	print_all("它们并没有被你吓跑，相反，你隐约觉得它们在邀请你。\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[ 0 ] = length_now ;
	print_all("    和小绵羊们玩（获得块7钱）\n");
	i_length[ 1 ] = length_now ;
	print_all("    扑进去！（随机学习一个一级技能）\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13); // 检测换行输入
	big_broder (); // 生成边框  有清屏 
	if(now == 1)
	{
		print_all("哪怕隔着防寒服，你也能完全地体会到这份柔软、这份温暖。\n");
		print_all("那个下午，你趴在那里，思考着天空、森林、雪山和大地，什么事情也没有干。\n"); 
		print_all("随机获得一个一级技能\n");
		wait_to_touch ();
		get_skill(0, get_now_skill( 0 , NULL , 1));
	}
	else 
	{
		print_all("你度过了快乐的时光，你握了许多小爪子，你的脖子里也塞进了绒毛。\n");
		print_all("过了一阵，羊群散去了，在原先那床“绒被子”所在的地方，留下了一些亮晶晶的东西。\n");
		get_money(7);
	}
}

static void event_4(){
	print_all("你看到了一台锈蚀斑驳的奇怪机器，孤零零地产立在荒地上，\n几乎全部脱落的表面涂装上写着“有五分之一的概率获得神秘奖品”的字样，\n");
	int i = 4, now = 0;
//	print_all("输入对应数字选择对应选项\n");
	int success_i[] = {1, 1};
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[ 0 ] = length_now ;
	if(money >= 3) print_all("    一定概率......试试看呗? （消耗3块钱，20%概率获得“那个东西”）\n");
	else 
	{
		success_i[0] = 0; 
		print_all("    一定概率......试试看呗? （消耗3块钱，20%概率获得“那个东西”）(钱不足)\n");
	}
	i_length[ 1 ] = length_now ;
	print_all("    离开\n");
	while(1)
	{
		char charp1;
		while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13); // 检测换行输入
		if(money < 3) break;
		
		if(now == 0 && money >= 3) 
		{
			money -= 3;
		 	if(rand() >= 6553 * i)
			{
				big_broder (); // 生成边框 有清屏 
				print_all("机器显示“已售罄”，但是没有把钱还给你。\n");
				i--;
//				print_all("输入对应数字选择对应选项\n");
				i_length[ 0 ] = length_now ;
	            if(money >= 3) print_all("    再试试看呗? （消耗3块钱，@d概率获得“那个东西”）\n", (5-i) * 20);
				else 
				{
					success_i[0] = 0; 
					print_all("    再试试看呗? （消耗3块钱，@d概率获得“那个东西”）(钱不足)\n", (5-i) * 20);
				}
				i_length[ 1 ] = length_now ;
	            print_all("    离开\n");
			}
			else 
			{
				print_all("机器在一阵剧烈的晃动后，吐出一个沉甸甸的金属罐子。\n");
				get_collection(1, 81); // 无限续杯瓶
				break;
			}
		}
		else 
		{
			print_all("赌博有害生命健康\n");
			break;
		}
	}
}

static void event_5(){
	print_all("你在村庄里看见了一家店名为“程序员酒吧”\n好奇心驱使着你进入后，衣着朴素的调酒员问你有什么需求？\n");
//	print_all("输入对应数字选择对应选项\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[11] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    要一杯啤酒（花费一块钱）\n");
	i_length[1] = length_now ;
	print_all("    要一杯咖啡（花费两块钱）\n");
	i_length[2] = length_now ;
	print_all("    要0.7杯啤酒（花费0.7块钱）\n");
	i_length[3] = length_now ;
	print_all("    要-1杯啤酒（花费-1块钱）\n");
	i_length[4] = length_now ;
	print_all("    要2^32杯啤酒\n"); 
	i_length[5] = length_now ;
	print_all("    你走出酒吧又走进来又走出去又走进来\n");
	i_length[6] = length_now ;
	print_all("    要一杯烫烫烫的锟斤烤\n要NaN杯Null\n");
	i_length[7] = length_now ;
	print_all("    要一份asdfQwer@24dg!&*(@\n");
	i_length[8] = length_now ;
	print_all("    你并没有说话，什么也没要\n");
	i_length[9] = length_now ;
	print_all("    来一碗炒饭\n");
	i_length[10] = length_now ;
	
//	max = 11
//	scanf("%d",&ch);while(getchar()!='\n');
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 11) != 13); // 检测换行输入
	big_broder (); // 生成边框  有清屏 
	
	switch(now + 1)
	{
		case 1:
			print_all("你恢复了%30血量\n");
			player_hp += 0.3; 
			if(player_hp > 1) player_hp = 1;
			break;
		case 2:
			print_all("你恢复了%100血量\n");
			player_hp = 1;
			break;
		case 3:
			print_all("你没有恢复血量，但是也没有花费钱\n"); 
			break;
		case 4:
			print_all("你恢复了-%30血量\n");
			player_hp -= 0.3;
			if(player_hp < 0.01) player_hp = 0.01;
			break;
		case 5:
			print_all("随着眼前桌面上的啤酒不断增多，直至到地面上也开始出现，最后把你挤出门外（获得6瓶药瓶）\n");
			get_potion(6);
			break; 
		case 6:
			print_all("最后你在外面被老板打了一顿（减少%30当前血量）\n");
			player_hp *= 0.7;
			break;
		case 7:
			print_all("老板：那你的锟斤烤真是烫烫烫啊（战斗结束后属性略微提升）\n");
//			shuxing+=1;
			break;
		case 8:
			print_all("你的眼前开始闪起白光，直到最后什么都看不清时\n你回到了大街上，酒吧不见了（经验获取效率略微增加）\n");
//			expma+=0.1;
			break;
		case 9:
			print_all("虽然什么都没有发生，但是你的口袋里还是多了几块钱（获得6块钱）");
			get_money(6);
			break;
		case 10:
		{
			print_all("突然间酒吧发生了爆炸，并且你似乎听到有人在嘶吼，随着眼前灰尘消去，你学习到了一个二级技能\n");
			print_all("学到一个二级技能\n");
//			skp_2[20]=1;
//			skp2(20);
			break;
		}
		default :
		{
			print_all("小孩子才做选择，奖励我全都要（但平常还是不要打出无选项哦）\n");
//			money+=moneyma*6, expma+=0.1,shuxing+=1,durg+=6,hpa=hpamax;
//			print_all("学到一个二级技能\n");
//	    	skp_2[20]=1;
//			skp2(20);
		}
	}
	
}

static void event_6(){
	print_all("你走到一排垃圾桶前，想到当地流浪汉将垃圾桶称作百宝箱\n"); // 应该是b战的杀心酱而不是铁的 
	print_all("或许你可以试一试\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[ 0 ] = length_now ;
	print_all("    谁会去掏垃圾啊\n");
	i_length[ 1 ] = length_now ;
	print_all("    我会\n"); // 这个应该就是铁的了 
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13); // 检测换行输入
	if(now == 1) 
	{
//		int i[4]={1,2,3,4},ii,iii;
		big_broder (); // 生成边框  有清屏 
		print_all("你的前面有蓝色，红色，绿色，黑色的垃圾桶，要选哪一个\n");
		int i_succes[5] = {1, 1, 1, 1, 0}, sum = 4;
		while(1)
		{
			open_new_line ( -1 ) ; // 切换至行头 
			int i_length[5] = { 0 }, width_begin_i = width_begin + 1;
			if(i_succes[0])
			{
				i_length[ 0 ] = length_now ;
				print_all("    啥也看不出来的黑色垃圾桶\n");
			}
			if(i_succes[1])
			{
				i_length[ 1 ] = length_now ;
				print_all("    很脏的绿色垃圾桶\n");
			}
			if(i_succes[2])
			{
				i_length[ 2 ] = length_now ;
				print_all("    普通的红色垃圾桶\n");
			}
			if(i_succes[3])
			{
				i_length[ 3 ] = length_now ;
				print_all("    干净的蓝色垃圾桶\n");
			}
			if(sum != 4)
			{
				now = 4;
				i_succes[4] = 1;
				i_length[ 4 ] = length_now ;
				print_all("    算了，到此为止\n");
			}
			if(collection_2[81]) print_all("来自派蒙的提示:选第三个只有扣血\n");
			while(keyboard_move_success_sw(jiantou(width_begin_i, i_length[now]), &now, 5, i_succes) != 13); // 检测换行输入
			if(now == 4) 
			{
				
				break;
			}
			else if(i_succes[now])
			{
				i_succes[now] = 0;
				sum--;
				if(now == 0)
				{
					print_all("黑色垃圾桶里什么都有，正如流浪汉说的一样\n随机获得一件收藏品\n");
					wait_to_touch();
				}
				else if(now == 1)
				{
					print_all("绿色垃圾桶里面全是厨余垃圾，你强忍着恶心，收集到一些药瓶,获得8瓶药瓶\n");
					get_potion(8);
					wait_to_touch();
				}
				else if(now == 2)
				{
					print_all("红色垃圾桶里面有玻璃片，各式各样金属等，不仅并没有什么好东西还使你的手受伤了\n");
					player_hp *= 0.7;
					wait_to_touch();
				}
				else if(now == 3)
				{
					big_broder (); // 生成边框  有清屏 
					print_all("为什么这个蓝色垃圾桶会这么干净\n你带着疑惑，把手放在翻盖上却发现打不开？\n");
					print_all("要不要再试试？\n");
//					open_new_line ( -1 ) ; // 切换至行头 
					int i_length[2] = { 0 }, width_begin_i = width_begin + 1, now = 1;
					i_length[0] = length_now ;
					print_all("    用大点力气\n");
					i_length[1] = length_now ;
			        print_all("    算了吧，可能只是卡住了，没必要\n");
					while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
					big_broder (); // 生成边框  有清屏 
					if(now == 0)
					{
						print_all("你用更大的力气推动翻盖，然而翻盖只是微微晃动\n正当你想放弃时，蓝色垃圾桶里从翻盖中飞出几枚硬币\n");
						get_money(2);
						print_all("此时你意识到这个垃圾桶不一般\n");
						int i_length[3] = { 0 }, width_begin_i = width_begin + 1, i_succes[3] = {1, 1, 1};
						i_length[0] = length_now ;
						print_all("    再试试看?\n");
						i_length[1] = length_now ;
						if(potion >= 10) print_all("    尝试往垃圾桶中投喂食物（需要消耗10瓶药瓶）\n");
						else 
						{
							print_all("    尝试往垃圾桶中投喂食物（需要消耗10瓶药瓶）(药瓶不足)\n");
							i_succes[1] = 0;
						}
						i_length[2] = length_now ;
				        print_all("    算了\n");
						print_all("当前有@d个药瓶\n",potion);
				        if(collection_2[81]) print_all("来自派蒙的提示:选第二个可以习得一个二级技能并且获得一个收藏品\n");
						while(keyboard_move_success_sw(jiantou(width_begin_i, i_length[now]), &now, 3, i_succes) != 13); 
						big_broder (); // 生成边框  有清屏 
						if(now == 0)
						{
						  	print_all("你再次晃动这个蓝色垃圾桶，虽然她依旧纹丝不动，但还是吐出了一个东西\n");	
						  	print_all("随机获得一件收藏品\n");
						  	get_rand_collection();
							print_all("还要不要再试试看？\n");
							int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
							i_length[0] = length_now ;
						  	print_all("    还要再试试看吗?\n");
							i_length[1] = length_now ;
					        print_all("    算了\n");
							while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
					        if(now == 0)
					        {
					        	print_all("当你刚再次走近时，突然垃圾桶里冲出一把蓝色的狙击枪\n并瞄准了你的头部开枪，你不得不慌忙的逃离现场\n");
					        	player_hp *= 0.5;
					        	break;
							}
						}
						else if(now == 1 && potion >= 10)
						{
							potion -= 10;
							print_all("你将食物放在翻盖上，或许是闻到食物的味道，翻盖迅速打开并合并将食物吞入\n没过多久，蓝色垃圾桶吐出一些东西\n");
						  	print_all("随机获得一件收藏品\n");
							get_rand_collection();
						  	print_all("学到一个二级技能\n"); // 39式步枪
						  	get_skill(1, 11); 
						}
					}
				}
				
				if(!sum) 
				{
					break;
				}
			}
			big_broder (); // 生成边框  有清屏 
			print_all("要到此为止，还是继续呢\n");
		}
	}
	else print_all("还是要保持个人卫生\n");
}

static void event_7(){
	print_all("你遇到了一个湖，旁边牌子写着“蒙得湖，花一块钱可以钓一次鱼”\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	int i_succes[2] = {1, 1};
	int i=1,ii=6;
	while(1)
	{
		int now = 0;
		print_all("当前剩余 @d 块钱\n\n",money);
		i_length[0] = length_now ;
		if(money > 0) print_all("    摸一次吧(花费一块钱)\n");
		else
		{
			print_all("    摸一次吧(花费一块钱) 钱不足\n");
			i_succes[1] = 0;
		}
		i_length[1] = length_now ;
		print_all("    不要浪费时间了\n");
		while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
		if(now == 0 && money > 0)
		{
			money--;
			if(!(rand()%3)) print_all("你拿起钓竿等了很久，然而钓竿并没有什么动静\n");
		    else 
			{
			    if(rand()%5)
				{
				    switch(rand()%3)
					{
				   	case 0: 
					   	print_all("随着水面震动，你钓到了一条有价值的鱼\n");
						get_money(3);
						break;
				   	case 2: 
					    print_all("随着水面震动，你钓到了一条普通的鱼\n");
						get_money(2);
					  	break;
				   	case 1: 
					   	print_all("随着水面震动，你钓到了一条无价值的鱼\n");
						get_money(1);
					   	break;
				   }
				}
			    else 
				{
				    if(rand()%ii) 
					{
						print_all("随着水面震动，你钓到了一个宝箱\n");
						print_all("随机获得一件收藏品\n");
						get_rand_collection();
						ii--;
					}
				   	else 
					{
						print_all("随着水面剧烈震动，你钓到了一只......派蒙？\n由于“应急(pai)食品(meng)”状况情况不太好，你中止了钓鱼\n");
						i=0;
					   	get_collection(1, 82); // “应急食品”
					    return;
					}
			    }
		    }
		}
		else break;
		wait_to_touch();
		big_broder (); // 生成边框  有清屏 
	}
	if(i==0) print_all("先离开这里抢救一下派蒙\n");
	else if(i==1) print_all("不要浪费时间了\n");
}

static void event_8(){
	print_all("在前进的路上，你看到路边有一个突兀的宝箱\n这个宝箱看起来平平无奇\n");
	print_all("要不要打开呢？\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    不开白不开\n");
	i_length[1] = length_now ;
    print_all("    看起来不对劲，还是不要为好\n");
	if(collection_2[81]) print_all("来自派蒙的提示:选第一个会获得一个收藏品\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
//	big_broder (); // 生成边框  有清屏 
	if(now) print_all("小心为妙\n");
	else
	{
		print_all("宝箱里仍有可以使用的东西，即便看起来已经很老旧了\n");
		print_all("随机获得一件收藏品\n");
		get_rand_collection();
	}
}

static void event_9(){
	print_all("在前进的路上，你看到路边有一个突兀的宝箱\n这个宝箱看起来平平无奇\n");
	print_all("要不要打开呢？\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    不开白不开\n");
	i_length[1] = length_now ;
    print_all("    看起来不对劲，还是不要为好\n");
	if(collection_2[81]) print_all("来自派蒙的提示:选第二个会受伤并进入一场艰难的战斗\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
	if(now == 0)
	{
		big_broder (); // 生成边框  有清屏 
//		print_all("你刚把手放在宝箱上，宝箱便张开了嘴并像你袭来（损失%%50当前血量）\n");hpa-=hpa*0.5;
		print_all("进入一场艰难的战斗\n");
//		print_all("输入换行键后继续\n");

//		ttk ( 0 );
		
	}
	else print_all("小心为妙\n");
}

static void event_10(){
	print_all("你听到远处有什么人在呼救，走进一看发现是一位少女被落下的金属重物压住了脚\n");
	print_all("她看到了你，急切地向你求助。\n为什么这种荒郊野岭会有一个落单的少女?\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    别想了，快去帮帮她\n");
	i_length[1] = length_now ;
	print_all("    有点可疑，还是别靠近了\n");
	if(collection_2[81]) print_all("来自派蒙的提示:选第一个会进入一场艰难的战斗\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
	if(now == 0)
	{
		big_broder (); // 生成边框  有清屏 
		print_all("当你靠近之后，卡特斯少女一脸坏笑地站了起来，并且掏出了武器，\n随后废墟里钻出了一群彪形大汉。\n");
		print_all("遭遇一场艰难的战斗\n");
		
		
	}
	else print_all("看到你离去，对方骂骂咧咧地站了起来。果然还是谨慎一点好。\n");
	
}

static void event_11(){
	print_all("你在一个阴暗的监牢中，你看到几根巨大的锁链将一个身材瘦小的少女束缚在石柱上。\n");
	print_all("看到你的靠近，少女自称是血魔王庭的成员\n 她向你祈求一点血液，这样就能让自己恢复力量，挣脱监牢的束缚。\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("选项一，尝试去帮帮她\n");
	i_length[1] = length_now ;
	print_all("选项二，别找麻烦，这个人被锁链拴住肯定是有原因的\n");
	if(collection_2[81]) print_all("来自派蒙的提示:选第一个会进入一场艰难的战斗\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
	if(now == 0)
	{
		big_broder (); // 生成边框  有清屏 
		print_all("在一阵轰鸣声中，你看到少女扯断了粗壮的锁链，肆意狂笑着。\n遭遇一场艰难的战斗\n");
		print_all("你看到她精致的五官突然崩解成三瓣，露出了形态可怖的尖牙利齿。\n随后监牢的阴影凝聚成人型，数个体态扭曲的生物向你袭来。\n");
		print_all("遭遇一场艰难的战斗\n");
		
		
	}
	else print_all("看到你毫不关心地离去，锁链中的少女发出了恐怖骇人的尖啸，你庆幸自己没有多管闲事。\n");
}

static void event_12(){
	print_all("一群人正围着各式各样的宝箱唱歌跳舞，其中有几个宝箱正随着她们的舞蹈一开一合。\n");
	print_all("他们似乎没什么敌意，或许你可以和他们一起唱唱跳跳放松一下心情\n其中一位女性舞者跳着跳着便凑到了你身边，想要拉着你一起去跳舞\n");
//	print_all("输入对应数字选择对应选项\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    我去！我喜欢跳舞！\n");
	i_length[1] = length_now ;
	print_all("    还是算了，多一事不如少一事\n");
	if(collection_2[81]) print_all("来自派蒙的提示:选第一个会进入一场艰难的战斗\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
	if(now == 0)
	{
		big_broder (); // 生成边框  有清屏 
		print_all("你被舞者拉近宝箱堆，看见宝箱里的一些金币逐渐变成虫子\n");
		print_all("你突然意识到，这群人不对劲!\n当你回头时，她们都已取出武器，不怀好意地盯着你。\n");
		print_all("遭遇一场艰难的战斗\n");
		
		
//	print_all("至少宝箱里仍有一些金币是真的\n");
//	战斗成功后加50块钱
	}
	else 
	{
		print_all("你躲过舞者伸出的手，只是远远看着她们舞蹈\n");
		print_all("你不想去深究为什么她们为什么会在这里跳舞这样的蠢问题，\n你只想看看别人跳舞放松身心，然后继续面对路途上的难题。\n");
	}
}

static void event_13(){
	print_all("你无论如何也没想到，半个人影都见不到的平原上会有一座小木屋\n屋子的主人会是一位通晓多国语言、礼貌得体的女士。\n");
	print_all("她邀请你进屋休息，还为你准备了茶水和甜点。随后，她就带上篮子，出门采摘植物，\n");
	print_all("临走前，她嘱咐你就在屋子里好好休息，不要胡乱走动，也可以休息好后直接离开。\n");
	print_all("总之，她似乎不希望你探查她藏在屋子里的秘密。\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[3] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    随意走动触摸,简单转转不会有事的\n");
	i_length[1] = length_now ;
	print_all("    乖乖照做\n");
	i_length[2] = length_now ;
	print_all("    那就赶紧走吧，小命要紧\n");
	if(collection_2[81]) print_all("来自派蒙的提示:选第一个会进入一场艰难的战斗\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 3) != 13);
	if(now == 0)
	{
		print_all("房子似乎被你的无礼激怒了。它分裂开来，变成了人形怪物?!\n");
		print_all("这可怕的女人难道是什么王庭里的重要人物吗?!\n不然哪有正常人会用这些东西建房子!\n");
		print_all("进入一场艰难的战斗\n");
		
	}
	else if(now == 1)
	{
		print_all("没过多久，女人就回来了，她为你准备了一顿丰盛的大餐，还为你准备了些口粮。\n");
		print_all("你好奇她为什么要对自己那么好，她只用一句“您使命重大”的托词就含糊敷衍了过去。\n");
		print_all("既然没发生什么坏事，你也就安然接受了。至于她的初衷?谁知道呢，反正不是一见钟情。\n");
		print_all("血量回满并获得12块钱\n");
		player_hp = 1;
		get_money(12);
	}
	else 
	{
		print_all("你听说过许多当地的奇闻异事，听说一些可怕的女人会把人骗进屋子中，然后让活体房屋把人吃掉。\n");
		print_all("你越想越觉得可怕，趁着这房子还没什么动静，女巫她也还没对你做些什么，还是赶紧离开比较好。\n");
	}
}

static void event_14(){
	print_all("你在荒漠中吃力前行的时候遭遇了一支正在袭击贵族运输队伍的武装份子\n");
	print_all("这只名为锈锤的武装队伍仅仅看到你的装备和衣着就将你认作敌人。\n");
	print_all("现在，他们的重弩对向了你。\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    准备战斗！\n");
	i_length[1] = length_now ;
	print_all("    立即后撤！\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
	if(now == 0)
	{
		
		
	}
	else print_all("你知道避开冲突的重要性，在所知情报过少的情况下，没必要和这些流窜四方的野蛮暴徒纠缠。\n");
}

static void event_15(){
	print_all("你来到了一个名为‘东方神灵庙’的庙里查看，目前庙里空无一人\n");
	print_all("据说以前这个庙人满为患，如今却...\n你周围的东西除了头上的风铃，还有眼前的塞钱箱\n");
	print_all("或许你可以做点什么\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[3] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    看看塞钱箱里有多少钱？\n");
	i_length[1] = length_now ;
	print_all("    奉献一块钱(消耗一块钱)\n");
	i_length[2] = length_now ;
	print_all("    单纯进行祈祷神灵\n");
	if(collection_2[81]) print_all("来自派蒙的提示:选第一个会进入一场艰难的战斗\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 3) != 13);
	if(now == 0)
	{
		print_all("你刚轻轻的打开箱子的盖子，突然冲出一群自称车万人的人\n");
		print_all("以他们冲刺的速度，看来他们对你的行为很不满意\n");
		print_all("进入一场艰难的战斗\n");
	
//	emeries=3,mt[0].type =1,mt[0].id =0,mt[1].type =1,mt[1].id =0,mt[2].type =1,mt[2].id =0;	
//enemysuds(0);
//enemysuds(1);	
//enemysuds(2);	
//		/*dskill[1]=ski1,dskill[2]=ski2,dskill[3]=ski1,dskill[4]=ski2,dskill[5]=ski1,dskill[6]=ski2;
//	print_all("第一个敌人,血量%.0f,攻击力%.0f，防御力%.0f\n",mt[0].hpmax,mt[0].attmax,mt[0].dpmax);
//	print_all("特性：技能一：使玩家获得血量上限%%10的持续伤害，buff持续三回合。\n技能二：造成攻击力%%200的法术伤害并获得%50减伤buff，持续三回合\n\n");
//	print_all("第二个敌人,血量%.0f,攻击力%.0f，防御力%.0f\n",mt[1].hpmax,mt[1].attmax,mt[1].dpmax);
//	print_all("特性：技能一：使玩家获得血量上限%%10的持续伤害，buff持续三回合。\n技能二：造成攻击力%%200的法术伤害并获得%50减伤buff，持续三回合\n\n");
//	print_all("第三个敌人,血量%.0f,攻击力%.0f，防御力%.0f\n",mt[2].hpmax,mt[2].attmax,mt[2].dpmax);
//	print_all("特性：技能一：使玩家获得血量上限%%10的持续伤害，buff持续三回合。\n技能二：造成攻击力%%200的法术伤害并获得%50减伤buff，持续三回合\n\n");*/
//enemyds(0);
//enemyds(1);	
//enemyds(2);	
//		while(1){
//print_all("\n输入对应数字选择对应选项\n");
//print_all("选项一，直接上去干\n");
//print_all("选项二，先准备一下（改技能，看藏品，喝药瓶回血）\n");
//scanf("%d",&ch);while(getchar()!='\n');
//	if(ch==2) xuanzei();
//	else break;}
//enemyds(0);
//enemyds(1);	
//enemyds(2);	
//		fight();
//	if(hpa>0){print_all("\n战斗胜利，经验值增加20点，获得0块钱,获得8瓶药水\n");
//	exp+=20*expma,durg+=8;
//	jingyan();print_all("获得");huodecp();}
//	print_all("你看了一眼钱箱，这个钱箱正如刚才这个庙一样的清净\n");
	}
//	else if(ch==2&&money>0)
//	{
//		money--;
//		print_all("你将一块钱投进钱箱，听着风吹草动，你感觉到自己获得了力量\n获得一级藏品");
//		cp_1(17);
//		print_all("要继续投吗?\n"); 
//		print_all("选项一，投个10块钱\n");
//		print_all("选项二，再投20块钱吧\n");
//		print_all("选项三，投30块钱！\n");
//		print_all("选项四，还是先走算了\n");
//		scanf("%d",&ch);while(getchar()!='\n');
//		if(ch==1&&money>9){print_all("获得二级藏品,");cp_2(25);}
//		else if(ch==2&&money>19){print_all("获得三级藏品,");cp_3(11);}
//		else if(ch==3&&money>29){print_all("获得二级藏品,");cp_2(25);print_all("获得三级藏品,");cp_3(11);}
//		else 
//		{
//			print_all("你在这里休息恢复了体力\n");
//			player_hp = 1; 
//			print_all("这座庙的辉煌并不是我们一个人就可以实现的\n");
//		}
//	}
	else 
	{
		print_all("你祈祷后在这里休息恢复了体力\n");
		print_all("不禁想象这个庙曾经的辉煌，但也感慨如今的现状\n");
		print_all("不过你还有事情还做，不能在这里停留太长时间\n");
		player_hp = 1; 
	}
}

static void event_16(){
	print_all("从昨天晚上你就感觉有什么人一直跟着你，但是每次你回头查看却什么都没看到，这也太不寻常了。\n");
	print_all("在简单的埋伏之后你发现了跟踪者的真面目，一只衣着奇怪的..........鸭子?\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	print_all("    干嘛跟着我？\n");
	i_length[1] = length_now ;
	print_all("    算了，随他去吧\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
	if(now == 0)
	{
		print_all("先打一顿再说\n"); 
		print_all("进入一场特殊的战斗\n");
		
		
	}
	else print_all("反正他也不敢咬我\n");
}

static void event_17(){
	printf("有只鸭子现在冠冕堂皇地站在你的面前，你根本不知道他是怎么出现的\n");
	printf("仿佛他一直就在你的身边。他对你夸夸其谈，让你不胜其烦。\n");
	printf("从他的举止上来说，他大概只想戏弄你，然后拖着箱子跑路。\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	printf("    你想来就来想走就走？\n");
	i_length[1] = length_now ;
	printf("    算了，随他去吧\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
	if(now == 0)
	{
		printf("进入一场特殊的战斗\n");
	}
}

static void event_18(){
	printf("你的面前......你看到那只鸭子不怀好意地嘲笑着你,这一次他背后站的人很魁梧\n");
	printf("你的视野开始被鸭毛遮蔽，动弹不得，你听见水滴破碎的声响，你就像落入猎人陷阱的猎物，大汗淋漓.....\n");
	printf(".然后你被难听的笑声拖回了现实，那只鸭子朝你比了个手势，那些人向你冲了过来。\n");
	open_new_line ( -1 ) ; // 切换至行头 
	int i_length[2] = { 0 }, width_begin_i = width_begin + 1;
	i_length[0] = length_now ;
	printf("    不要以为换个人我就怕你！\n");
	i_length[1] = length_now ;
	printf("    算了，请他喝杯汽水吧\n");
	int now = 0;
	while(keyboard_move_sw(jiantou(width_begin_i, i_length[now]), &now, 2) != 13);
	if(now == 0)
	{
		printf("不知为何，你的确觉得追着他打是你们共同的义务，他很高兴陪你玩\n");
		printf("他还表示这次会特地准备更丰厚的礼物，赚钱就是为了快乐的人生!\n");
		printf("进入一场特殊的战斗\n");
		
	}	
}


void event_effect ( int id ) { // 实现事件   这样子上面的函数都可以设置为静态的 
	big_broder (); // 生成边框  有清屏 
	if ( id <= 10 ) 
	{
		switch( id )
		{
			case 1: 
			{
				event_1();
				break; 
			}
			case 2: 
			{
				event_2();
				break; 
			}
			case 3: 
			{
				event_3();
				break; 
			}
			case 4: 
			{
				event_4();
				break; 
			}
			case 5: 
			{
				event_5();
				break; 
			}
			case 6: 
			{
				event_6();
				break; 
			}
			case 7: 
			{
				event_7();
				break; 
			}
			case 8: 
			{
				event_8();
				break; 
			}
			case 9: 
			{
				event_9();
				break; 
			}
			case 10: 
			{
				event_10();
				break; 
			}
		}
	}
	else if ( id <= 20 ) 
	{
		switch( id )
		{
			case 11: 
			{
				event_11();
				break; 
			}
			case 12: 
			{
				event_12();
				break; 
			}
			case 13: 
			{
				event_13();
				break; 
			}
			case 14: 
			{
				event_14();
				break; 
			}
			case 15: 
			{
				event_15();
				break; 
			}
			case 16: 
			{
				event_16();
				break; 
			}
			case 17: 
			{
				event_17();
				break; 
			}
			case 18: 
			{
				event_18();
				break; 
			}
//			case 19: 
//			{
//				event_19();
//				break; 
//			}
//			case 20: 
//			{
//				event_20();
//				break; 
//			}
		}
	}
	else cuowu(10010); 
	
	if(!game_over) jiange(); // 每次事件结束时，要停顿一下 
}
