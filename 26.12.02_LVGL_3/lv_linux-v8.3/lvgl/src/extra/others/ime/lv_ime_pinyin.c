/**
 * @file lv_ime_pinyin.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_ime_pinyin.h"
#if LV_USE_IME_PINYIN != 0

#include <stdio.h>

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS &lv_ime_pinyin_class

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_ime_pinyin_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_ime_pinyin_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_ime_pinyin_style_change_event(lv_event_t * e);
static void lv_ime_pinyin_kb_event(lv_event_t * e);
static void lv_ime_pinyin_cand_panel_event(lv_event_t * e);

static void init_pinyin_dict(lv_obj_t * obj, lv_pinyin_dict_t * dict);
static void pinyin_input_proc(lv_obj_t * obj);
static void pinyin_page_proc(lv_obj_t * obj, uint16_t btn);
static char * pinyin_search_matching(lv_obj_t * obj, char * py_str, uint16_t * cand_num);
static void pinyin_ime_clear_data(lv_obj_t * obj);

#if LV_IME_PINYIN_USE_K9_MODE
static void pinyin_k9_init_data(lv_obj_t * obj);
static void pinyin_k9_get_legal_py(lv_obj_t * obj, char * k9_input, const char * py9_map[]);
static bool pinyin_k9_is_valid_py(lv_obj_t * obj, char * py_str);
static void pinyin_k9_fill_cand(lv_obj_t * obj);
static void pinyin_k9_cand_page_proc(lv_obj_t * obj, uint16_t dir);
#endif

/**********************
 *  STATIC VARIABLES
 **********************/
const lv_obj_class_t lv_ime_pinyin_class = {.constructor_cb = lv_ime_pinyin_constructor,
                                            .destructor_cb  = lv_ime_pinyin_destructor,
                                            .width_def      = LV_SIZE_CONTENT,
                                            .height_def     = LV_SIZE_CONTENT,
                                            .group_def      = LV_OBJ_CLASS_GROUP_DEF_TRUE,
                                            .instance_size  = sizeof(lv_ime_pinyin_t),
                                            .base_class     = &lv_obj_class};

#if LV_IME_PINYIN_USE_K9_MODE
static char * lv_btnm_def_pinyin_k9_map[LV_IME_PINYIN_K9_CAND_TEXT_NUM + 20] = {",\0",
                                                                                "1#\0",
                                                                                "abc \0",
                                                                                "def\0",
                                                                                LV_SYMBOL_BACKSPACE "\0",
                                                                                "\n\0",
                                                                                ".\0",
                                                                                "ghi\0",
                                                                                "jkl\0",
                                                                                "mno\0",
                                                                                LV_SYMBOL_KEYBOARD "\0",
                                                                                "\n\0",
                                                                                "?\0",
                                                                                "pqrs\0",
                                                                                "tuv\0",
                                                                                "wxyz\0",
                                                                                LV_SYMBOL_NEW_LINE "\0",
                                                                                "\n\0",
                                                                                LV_SYMBOL_LEFT "\0",
                                                                                "\0"};

static lv_btnmatrix_ctrl_t default_kb_ctrl_k9_map[LV_IME_PINYIN_K9_CAND_TEXT_NUM + 16]            = {1};
static char lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM + 2][LV_IME_PINYIN_K9_MAX_INPUT] = {0};
#endif

static char lv_pinyin_cand_str[LV_IME_PINYIN_CAND_TEXT_NUM][4];
static char * lv_btnm_def_pinyin_sel_map[LV_IME_PINYIN_CAND_TEXT_NUM + 3];

#if LV_IME_PINYIN_USE_DEFAULT_DICT
lv_pinyin_dict_t lv_ime_pinyin_def_dict[] = {
    {"a", "啊阿呵"},
    {"ai", "爱挨矮碍哀"},
    {"an", "暗案按岸"},
    {"ang", "昂肮盎"},
    {"ao", "奥袄傲凹熬翱澳懊"},
    {"ba", "吧把八爸巴拔霸扒靶坝罢疤芭捌"},
    {"bai", "百白败拜摆佰柏"},
    {"ban", "半办班般版搬板伴扮瓣颁拌绊"},
    {"bang", "帮棒榜膀绑磅蚌镑傍谤"},
    {"bao", "保包报抱宝饱爆薄豹暴堡苞胞鲍褒剥雹"},
    {"bei", "被北备背悲杯辈贝倍卑碑惫焙钡狈"},
    {"ben", "本奔笨苯"},
    {"beng", "蹦崩绷甭泵迸"},
    {"bi", "比必笔避鼻彼毕闭弊碧壁臂逼鄙痹泌庇毖敝"},
    {"bian", "便边变遍辨辩辫贬扁卞"},
    {"biao", "表标彪膘"},
    {"bie", "别憋瘪鳖"},
    {"bin", "宾滨彬斌濒摈"},
    {"bing", "病并冰丙饼秉柄炳屏"},
    {"bo", "波博播伯驳泊勃搏薄铂箔舶脖膊菠钵"},
    {"bu", "不步部布补捕卜簿怖哺埠"},
    {"ca", "擦"},
    {"cai", "才菜财猜材采彩踩蔡裁"},
    {"can", "参残餐蚕惨灿惭"},
    {"cang", "藏仓苍舱沧"},
    {"cao", "草操曹槽糙"},
    {"ce", "策侧册测厕"},
    {"ceng", "曾层蹭"},
    {"cha", "查差茶察插叉茬碴诧刹岔"},
    {"chai", "差拆柴豺"},
    {"chan", "产缠馋掺蝉颤搀"},
    {"chang", "长常场唱厂尝昌畅倡偿肠敞猖"},
    {"chao", "超朝潮炒吵巢钞嘲"},
    {"che", "车扯彻撤掣澈"},
    {"chen", "沉陈晨臣尘衬趁辰忱郴"},
    {"cheng", "成程称城诚承乘盛呈惩澄逞秤撑橙"},
    {"chi", "吃持尺迟池赤齿翅斥炽痴弛驰耻匙"},
    {"chong", "充重冲虫崇宠种"},
    {"chou", "抽仇丑愁臭筹酬稠瞅畴踌绸"},
    {"chu", "出初处除触楚础储矗橱厨锄雏滁"},
    {"chuan", "川传船穿串喘椽"},
    {"chuang", "窗床创疮幢闯"},
    {"chui", "吹垂捶锤炊椎"},
    {"chun", "春纯唇醇蠢淳椿"},
    {"chuo", "戳绰"},
    {"ci", "此次词雌辞瓷慈磁伺刺赐"},
    {"cong", "从丛聪葱匆囱"},
    {"cou", "凑"},
    {"cu", "粗促醋簇卒"},
    {"cuan", "窜篡蹿攒"},
    {"cui", "脆翠催摧粹瘁崔"},
    {"cun", "存村寸"},
    {"cuo", "错措挫搓撮磋"},
    {"da", "大答打达搭瘩"},
    {"dai", "代带待袋戴殆贷歹傣大"},
    {"dan", "但单担蛋淡弹胆旦诞郸惮掸石"},
    {"dang", "当党挡档荡"},
    {"dao", "到道倒刀岛盗导稻悼捣蹈祷"},
    {"de", "的得德地"},
    {"deng", "等灯登邓凳瞪蹬"},
    {"di", "地低底第弟的敌笛迪滴抵帝递缔狄翟涤嫡"},
    {"dian", "点电店典淀垫颠碘奠殿惦佃滇"},
    {"diao", "调掉吊钓叼雕碉"},
    {"die", "跌迭碟蝶叠谍爹"},
    {"ding", "定顶订丁钉盯鼎锭叮"},
    {"diu", "丢"},
    {"dong", "东懂动冬洞栋冻董侗恫"},
    {"dou", "都斗豆抖陡逗痘"},
    {"du", "度独读毒堵杜渡镀肚督睹妒犊"},
    {"duan", "段短断缎端锻"},
    {"dui", "对队堆兑"},
    {"dun", "吨顿蹲敦盾囤钝遁"},
    {"duo", "多夺朵躲堕舵惰跺掇"},
    {"e", "饿恶额俄鹅蛾峨讹厄扼鄂"},
    {"en", "恩"},
    {"er", "二而儿耳尔饵洱贰"},
    {"fa", "发法罚乏伐阀筏珐"},
    {"fan", "反饭犯番烦翻范凡繁泛贩帆藩樊钒"},
    {"fang", "方放房防访芳妨仿纺坊肪"},
    {"fei", "非飞费肥废菲肺沸匪诽吠"},
    {"fen", "分份纷奋愤坟焚粉忿芬酚氛吩汾"},
    {"feng", "风封丰疯蜂锋峰冯凤缝奉枫烽逢讽"},
    {"fo", "佛"},
    {"fou", "否"},
    {"fu", "父服富福夫付附府副复幅负妇伏符扶浮赴傅俯辅釜斧脯腑腐敷肤孵拂辐氟俘涪弗甫阜讣缚咐"},
    {"gai", "该改概钙盖溉"},
    {"gan", "干感敢赶甘杆肝秆柑赣"},
    {"gang", "刚钢港岗纲杠缸肛冈"},
    {"gao", "高告稿糕搞羔膏皋镐篙"},
    {"ge", "个各格哥歌革隔阁葛割鸽胳蛤疙铬"},
    {"gei", "给"},
    {"gen", "跟根"},
    {"geng", "更耕庚羹梗耿埂"},
    {"gong", "工共公功供攻宫弓恭龚拱巩汞贡躬"},
    {"gou", "够构购沟苟狗钩勾垢"},
    {"gu", "古故鼓骨谷顾雇孤姑估咕辜箍沽蛊股固"},
    {"gua", "挂瓜刮寡剐"},
    {"guai", "怪拐乖"},
    {"guan", "关官管观馆惯贯罐冠灌棺"},
    {"guang", "光广逛"},
    {"gui", "规归贵鬼柜桂跪轨诡龟圭闺瑰癸刽硅"},
    {"gun", "滚棍辊"},
    {"guo", "国果过锅郭裹卧"},
    {"ha", "哈蛤"},
    {"hai", "还海孩害骇咳骸"},
    {"han", "汉寒含喊汗旱韩涵罕撼捍憾悍焊酣憨邯函翰"},
    {"hang", "航行杭巷夯"},
    {"hao", "好号浩耗壕嚎豪郝毫貉"},
    {"he", "和合河何喝贺赫鹤荷核禾盒涸褐"},
    {"hei", "黑嘿"},
    {"hen", "很恨狠痕"},
    {"heng", "行横恒衡亨哼"},
    {"hong", "红洪宏轰虹鸿弘烘哄"},
    {"hou", "后厚候侯吼猴喉"},
    {"hu", "户湖呼乎护胡互虎壶糊弧狐忽瑚葫蝴唬沪"},
    {"hua", "化话画花华划哗猾滑"},
    {"huai", "坏怀淮槐徊"},
    {"huan", "还换欢环缓唤焕患幻宦涣豢"},
    {"huang", "黄皇荒慌晃煌谎惶簧凰恍幌磺蝗"},
    {"hui", "会回惠慧灰辉悔汇挥绘诲徽恢毁烩讳卉贿秽蛔"},
    {"hun", "混婚魂浑昏荤"},
    {"huo", "活或火获货祸豁伙霍惑"},
    {"ji", "机几集己记级及即急既济计技继寄纪挤基鸡极积吉激季疾击籍绩脊饥迹肌讥圾棘辑嫉"},
    {"jia", "家加假价架甲佳嘉驾嫁夹颊钾贾枷荚稼茄"},
    {"jian", "件见建间简坚减捡检尖键箭剑监渐煎兼俭剪柬碱贱肩艰歼荐涧鉴舰健饯笺缄茧拣"},
    {"jiang", "将讲江降奖匠姜酱浆僵疆蒋桨"},
    {"jiao", "叫教交脚角较觉胶浇娇骄矫狡饺缴轿搅剿嚼蕉礁酵"},
    {"jie", "结接节姐解街界阶皆截洁捷劫戒届揭桔睫竭"},
    {"jin", "进近金今紧尽仅禁劲晋浸筋斤津巾谨锦烬"},
    {"jing", "经京精景静竟境敬警井径镜竞晶鲸荆兢粳靖"},
    {"jiu", "就久九酒究旧救纠舅疚揪厩灸咎"},
    {"ju", "局句具举居据距剧聚拒惧锯拘驹菊咀矩沮"},
    {"juan", "卷娟倦眷捐鹃"},
    {"jue", "觉绝决角掘倔爵诀抉攫"},
    {"jun", "军均君俊菌钧竣峻骏浚郡"},
    {"ka", "卡咖喀"},
    {"kai", "开凯楷慨揩"},
    {"kan", "看刊砍堪勘坎"},
    {"kang", "康抗扛亢炕糠慷"},
    {"kao", "考靠烤拷"},
    {"ke", "可课克刻客科壳咳渴坷苛柯棵颗磕"},
    {"ken", "肯啃垦恳"},
    {"keng", "坑吭"},
    {"kong", "空控恐孔"},
    {"kou", "口扣寇抠"},
    {"ku", "苦库裤酷枯哭窟"},
    {"kua", "夸跨垮挎胯"},
    {"kuai", "快块筷侩"},
    {"kuan", "宽款"},
    {"kuang", "况矿框狂旷眶筐"},
    {"kui", "亏愧溃盔窥葵魁傀馈"},
    {"kun", "困昆捆坤"},
    {"kuo", "扩阔括廓"},
    {"la", "拉啦辣落腊蜡垃喇"},
    {"lai", "来赖莱"},
    {"lan", "蓝兰烂懒栏拦篮阑澜揽览滥缆"},
    {"lang", "浪郎狼廊朗琅榔"},
    {"lao", "老劳牢捞姥酪烙涝勒"},
    {"le", "了乐勒雷"},
    {"lei", "类累雷泪垒擂蕾磊儡镭"},
    {"leng", "冷棱楞"},
    {"li", "里力理李利立例礼离历丽黎隶荔吏栗厉励砾俐痢粒璃哩鲤"},
    {"lian", "连联练脸莲链恋怜廉帘敛涟镰"},
    {"liang", "两亮量良梁凉辆粮粱谅"},
    {"liao", "了料聊辽疗寥僚镣廖潦燎"},
    {"lie", "列烈裂猎劣"},
    {"lin", "林临邻淋琳鳞凛吝赁霖磷"},
    {"ling", "领零令另灵铃龄凌陵菱伶羚玲"},
    {"liu", "六留流刘柳溜硫瘤琉"},
    {"long", "龙隆笼聋咙窿拢垄陇"},
    {"lou", "楼漏陋搂娄篓"},
    {"lu", "路录陆鹿炉卢庐鲁碌露赂禄戮颅"},
    {"luan", "乱卵孪峦滦"},
    {"lun", "论轮伦沦纶"},
    {"luo", "落罗络骆螺逻萝锣骡裸洛烙"},
    {"lv", "旅绿律率虑铝侣履屡缕氯滤"},
    {"ma", "吗妈马麻骂嘛抹"},
    {"mai", "买卖麦埋迈脉"},
    {"man", "满慢漫蛮瞒馒曼谩蔓"},
    {"mang", "忙芒盲茫氓莽"},
    {"mao", "毛猫冒帽茂貌贸矛茅铆卯"},
    {"me", "么"},
    {"mei", "没美每妹眉梅枚霉煤玫昧寐镁"},
    {"men", "们门闷"},
    {"meng", "梦猛盟蒙萌孟锰檬"},
    {"mi", "米密迷谜弥秘觅泌蜜棉眯幂糜靡"},
    {"mian", "面免绵眠棉勉冕缅"},
    {"miao", "秒苗庙妙描瞄渺藐"},
    {"min", "民敏闽悯皿抿"},
    {"ming", "明名命鸣铭螟"},
    {"mo", "莫末模磨墨默摸魔抹沫漠寞陌蘑膜摩"},
    {"mou", "某谋牟"},
    {"mu", "母木目牧墓幕穆慕睦牡亩拇姆暮募"},
    {"na", "那哪拿纳钠娜呐"},
    {"nai", "奶耐乃"},
    {"nan", "男南难"},
    {"nang", "囊"},
    {"nao", "脑恼闹挠淖"},
    {"ne", "呢"},
    {"nei", "内馁"},
    {"neng", "能"},
    {"ni", "你呢泥拟逆溺匿腻倪霓"},
    {"nian", "年念粘碾撵捻蔫"},
    {"niang", "娘酿"},
    {"niao", "鸟尿"},
    {"nie", "捏涅聂镍孽啮镊"},
    {"nin", "您"},
    {"ning", "宁凝拧柠泞"},
    {"niu", "牛扭钮纽"},
    {"nong", "农浓弄脓"},
    {"nu", "女努怒奴"},
    {"nuan", "暖"},
    {"nuo", "诺挪懦糯"},
    {"nve", "虐疟"},
    {"o", "哦"},
    {"ou", "欧偶藕殴呕鸥沤"},
    {"pa", "怕爬帕趴琶啪扒"},
    {"pai", "排派拍牌迫徘湃"},
    {"pan", "盘判盼攀潘畔叛磐"},
    {"pang", "旁胖庞磅"},
    {"pao", "跑炮泡抛袍刨咆"},
    {"pei", "配陪赔培佩沛胚裴"},
    {"pen", "盆喷"},
    {"peng", "朋碰彭捧棚蓬硼澎膨篷"},
    {"pi", "皮批疲脾匹劈坯屁僻毗琵霹譬痞"},
    {"pian", "片偏篇骗便扁"},
    {"piao", "票漂飘瓢"},
    {"pie", "瞥撇"},
    {"pin", "品贫拼频聘"},
    {"ping", "平评瓶凭乒萍坪屏"},
    {"po", "破迫坡泼婆朴魄泊粕"},
    {"pu", "普仆扑铺朴浦谱瀑曝莆葡菩"},
    {"qi", "起其七气期齐奇骑妻启器汽泣企契漆欺棋旗祈岂歧祁乞砌"},
    {"qia", "掐卡"},
    {"qian", "前钱浅签铅迁欠谦潜牵钳乾遣歉纤"},
    {"qiang", "强抢枪墙腔羌蔷"},
    {"qiao", "桥敲巧瞧翘窍撬悄锹侨峭俏壳"},
    {"qie", "切且窃茄怯"},
    {"qin", "亲琴勤侵秦禽寝沁芹擒"},
    {"qing", "请情青清轻庆晴倾氢擎卿氰顷"},
    {"qiong", "穷琼"},
    {"qiu", "求秋球丘囚酋泅邱"},
    {"qu", "去取曲区趣驱屈渠趋躯蛆龋"},
    {"quan", "全权利泉拳犬劝券圈痊颧醛"},
    {"que", "缺确却雀鹊瘸榷"},
    {"qun", "群裙"},
    {"ran", "然燃染冉瓤"},
    {"rang", "让嚷壤攘瓤"},
    {"rao", "绕扰饶"},
    {"re", "热惹"},
    {"ren", "人认任忍仁刃韧妊纫"},
    {"reng", "仍扔"},
    {"ri", "日"},
    {"rong", "容荣融熔溶绒戎蓉冗茸"},
    {"rou", "肉柔揉"},
    {"ru", "如入乳儒茹辱褥孺蠕汝"},
    {"ruan", "软阮"},
    {"rui", "瑞锐蕊"},
    {"run", "润闰"},
    {"ruo", "若弱"},
    {"sa", "撒洒萨"},
    {"sai", "赛塞腮鳃"},
    {"san", "三散伞叁"},
    {"sang", "桑丧嗓"},
    {"sao", "扫骚嫂搔"},
    {"se", "色涩瑟塞"},
    {"sen", "森"},
    {"seng", "僧"},
    {"sha", "杀沙傻啥刹砂纱煞筛"},
    {"shai", "晒筛"},
    {"shan", "山善闪衫删扇陕杉擅赡膳汕煽"},
    {"shang", "上尚商伤赏裳晌"},
    {"shao", "少烧稍勺绍哨韶邵捎梢"},
    {"she", "社设射蛇舌舍涉摄赦慑奢赊"},
    {"shei", "谁"},
    {"shen", "什深身神甚肾申伸渗慎婶娠绅沈审"},
    {"sheng", "生声胜盛圣升省剩牲甥绳"},
    {"shi", "是十时事世市师使石式识实始史势士示视食失施诗室试氏柿拭誓逝适释饰殖湿狮尸虱什蚀"},
    {"shou", "手首受收守瘦授售寿兽熟"},
    {"shu", "书数树束术输叔熟属暑署鼠殊竖梳蔬抒舒淑赎孰薯曙蜀黍戍墅庶漱恕"},
    {"shua", "刷耍"},
    {"shuai", "帅摔甩衰率"},
    {"shuan", "拴栓"},
    {"shuang", "双爽霜"},
    {"shui", "水谁睡税"},
    {"shun", "顺瞬舜"},
    {"shuo", "说硕朔烁"},
    {"si", "四思死私司似丝寺斯肆饲伺嗣巳"},
    {"song", "送松宋颂诵耸讼怂"},
    {"sou", "搜艘擞"},
    {"su", "速素苏俗诉宿肃塑溯粟僳"},
    {"suan", "算酸蒜"},
    {"sui", "随虽岁碎隋遂隧髓绥祟"},
    {"sun", "孙损笋"},
    {"suo", "所锁索缩梭唆琐蓑"},
    {"ta", "他她它塔踏塌獭挞蹋"},
    {"tai", "太台态抬泰胎苔酞汰"},
    {"tan", "谈探弹叹坛炭潭谭痰滩檀毯袒碳坍贪摊瘫"},
    {"tang", "堂糖唐躺汤趟烫塘搪棠膛倘淌"},
    {"tao", "套逃桃淘陶讨涛滔掏萄"},
    {"te", "特"},
    {"teng", "疼腾藤誊"},
    {"ti", "体提题替踢蹄啼剃涕惕屉锑"},
    {"tian", "天田甜填添腆舔佃"},
    {"tiao", "条调跳挑眺迢"},
    {"tie", "铁帖贴"},
    {"ting", "听停厅庭亭挺艇廷汀烃"},
    {"tong", "同通统痛童铜彤桐筒桶捅瞳"},
    {"tou", "头投透偷"},
    {"tu", "土图涂途兔吐徒屠秃突"},
    {"tuan", "团湍"},
    {"tui", "推退腿颓蜕褪"},
    {"tun", "吞屯臀囤"},
    {"tuo", "脱拖托驮妥拓唾鸵陀驼椭"},
    {"wa", "娃挖瓦蛙洼袜哇凹"},
    {"wai", "外歪"},
    {"wan", "万完晚玩碗弯湾丸腕挽皖惋宛婉蔓豌"},
    {"wang", "王忘望亡往网旺妄枉"},
    {"wei", "为位未围微味喂维伟危违胃卫畏谓魏慰韦委威巍苇纬渭唯惟遗"},
    {"wen", "文问温闻稳纹蚊吻紊瘟"},
    {"weng", "翁嗡瓮"},
    {"wo", "我卧握窝蜗沃斡"},
    {"wu", "五物无武屋午务吴悟误污乌舞伍侮坞雾戊钨巫呜诬芜梧毋"},
    {"xi", "西习喜系洗息希悉惜戏吸锡溪稀膝析夕昔席袭媳檄晰熄汐犀矽"},
    {"xia", "下夏吓狭霞暇侠峡瞎虾匣辖"},
    {"xian", "先现线县显险限鲜献嫌贤弦咸陷腺仙纤衔舷闲涎馅羡宪"},
    {"xiang", "想向相香响像乡项象祥详享翔巷橡厢湘襄镶箱"},
    {"xiao", "小笑校效消萧销晓宵霄肖嚣啸哮削"},
    {"xie", "些写谢解协斜鞋携邪械卸蟹屑泻懈楔"},
    {"xin", "心新信欣辛芯薪锌忻衅"},
    {"xing", "行形性兴星型姓醒幸刑邢猩惺腥"},
    {"xiong", "雄兄胸凶熊匈汹"},
    {"xiu", "休修秀绣袖羞锈嗅宿"},
    {"xu", "需许续须虚叙蓄絮绪婿徐吁戌墟嘘"},
    {"xuan", "选宣悬旋玄轩眩绚癣券"},
    {"xue", "学雪血穴靴薛削"},
    {"xun", "寻训讯迅巡询循汛逊驯殉熏"},
    {"ya", "呀压牙鸦雅哑亚讶芽蚜崖衙丫"},
    {"yan", "言研严眼沿盐演烟颜岩延验宴艳燕堰雁厌焰谚阎炎奄掩衍"},
    {"yang", "样阳养央羊洋杨扬痒仰漾秧佯疡氧"},
    {"yao", "要药摇咬腰邀窑谣遥姚耀尧瑶舀"},
    {"ye", "也夜业叶野页液爷冶咽掖曳腋耶"},
    {"yi", "一以已意义议医衣依易艺益异移宜遗亿亦抑役毅忆绎夷姨椅蚁倚矣屹逸疫裔翌"},
    {"yin", "因音引银隐印饮阴姻吟殷淫茵荫尹"},
    {"ying", "应影英营迎赢盈映颖硬萤莹荧蝇婴樱鹰缨"},
    {"yo", "哟"},
    {"yong", "用永勇拥泳涌庸咏雍踊蛹恿"},
    {"you", "有又右友由优游油尤犹悠邮幽佑诱釉幼酉"},
    {"yu", "与于语雨鱼欲玉育余遇愈域预御誉寓吁愚舆愉逾渔虞予娱宇羽芋郁浴裕豫驭"},
    {"yuan", "元原员园远院愿援缘源圆冤渊袁猿辕苑"},
    {"yue", "月越约乐阅跃岳粤曰钥"},
    {"yun", "云运允韵孕匀陨蕴酝晕耘"},
    {"za", "杂砸咱咋"},
    {"zai", "在再载灾栽宰哉"},
    {"zan", "暂赞攒咱"},
    {"zang", "脏葬藏"},
    {"zao", "早造遭枣澡灶糟凿藻噪躁皂燥"},
    {"ze", "则责择泽"},
    {"zei", "贼"},
    {"zen", "怎"},
    {"zeng", "增曾赠憎"},
    {"zha", "扎炸渣眨榨栅咋札轧铡闸喳"},
    {"zhai", "宅摘窄债斋寨翟"},
    {"zhan", "站战展占栈沾粘盏斩崭绽瞻毡詹蘸"},
    {"zhang", "张长丈章掌涨帐账仗杖彰樟障瘴"},
    {"zhao", "找着照招赵罩召兆肇爪"},
    {"zhe", "这着哲折浙遮蛰辙蔗锗"},
    {"zhen", "真阵针震振镇珍贞侦枕疹斟甄砧臻"},
    {"zheng", "正整政争证征挣睁郑症拯怔"},
    {"zhi", "之只知直指至治制纸支志质置止智值职植殖执旨址脂织肢汁芝侄帜峙秩稚掷窒滞痔挚"},
    {"zhong", "中重种众终钟忠肿仲衷"},
    {"zhou", "周州洲粥轴肘舟宙昼帚咒皱骤"},
    {"zhu", "主住助注猪竹逐筑珠株蛛朱诸柱铸嘱贮驻拄蛀著"},
    {"zhuan", "专转赚砖篆传桩"},
    {"zhuang", "状装壮庄撞妆幢桩"},
    {"zhui", "追坠锥缀赘椎"},
    {"zhun", "准谆"},
    {"zhuo", "着卓桌捉灼浊琢茁酌啄拙"},
    {"zi", "子自字紫资姿滋籽孜咨渍"},
    {"zong", "总宗综踪棕鬃纵"},
    {"zou", "走奏揍邹"},
    {"zu", "足组阻族祖租卒"},
    {"zuan", "钻纂"},
    {"zui", "最嘴醉罪"},
    {"zun", "尊遵"},
    {"zuo", "左做坐座作昨佐柞凿"},
    {"aide", "矮的"},
    {"anshi", "按时"},
    {"baibai", "拜拜"},
    {"baise", "白色"},
    {"bange", "半个"},
    {"bangmang", "帮忙"},
    {"bangwan", "傍晚"},
    {"baogao", "报告"},
    {"baozheng", "保证"},
    {"beizhu", "备注"},
    {"beizi", "杯子"},
    {"benlai", "本来"},
    {"bianhua", "变化"},
    {"biaozhun", "标准"},
    {"biedanxin", "别担心"},
    {"bihua", "笔画"},
    {"bixu", "必须"},
    {"bobo", "伯伯"},
    {"bucuo", "不错"},
    {"buhao", "不好"},
    {"buhaoyisi", "不好意思"},
    {"bukeqi", "不客气"},
    {"bushi", "不是"},
    {"buxing", "不行"},
    {"buyong", "不用"},
    {"buzhidao", "不知道"},
    {"buzhou", "步骤"},
    {"cankao", "参考"},
    {"cehua", "策划"},
    {"changde", "长的"},
    {"changge", "唱歌"},
    {"changshi", "尝试"},
    {"chayi", "差异"},
    {"chedi", "彻底"},
    {"chenggong", "成功"},
    {"chengse", "橙色"},
    {"chengshi", "诚实"},
    {"chengshiren", "城市人"},
    {"chezi", "车子"},
    {"chifan", "吃饭"},
    {"chifanle", "吃饭了"},
    {"chifanma", "吃饭吗"},
    {"chixu", "持续"},
    {"chongfen", "充分"},
    {"choubei", "筹备"},
    {"chuanghu", "窗户"},
    {"chuangzao", "创造"},
    {"chuanshuo", "传说"},
    {"chulai", "出来了"},
    {"chunjiekuaile", "春节快乐"},
    {"chushenruhua", "出神入化"},
    {"cujin", "促进"},
    {"cuode", "错的"},
    {"daan", "答案"},
    {"dabufen", "大部分"},
    {"dadao", "达到"},
    {"dade", "大的"},
    {"daibiao", "代表"},
    {"dajia", "大家"},
    {"dajiahao", "大家好"},
    {"dangran", "当然"},
    {"danqie", "胆怯"},
    {"danshi", "但是"},
    {"danwei", "单位"},
    {"danxin", "担心"},
    {"daozhi", "导致"},
    {"dengfengzaoji", "登峰造极"},
    {"dengji", "等级"},
    {"dianhua", "电话"},
    {"diannao", "电脑"},
    {"dianxing", "典型"},
    {"dianying", "电影"},
    {"didi", "弟弟"},
    {"dingdan", "订单"},
    {"dingyue", "订阅"},
    {"diqu", "地区"},
    {"dizhi", "地址"},
    {"dongde", "懂得"},
    {"dongxi", "东西"},
    {"douzheng", "斗争"},
    {"duande", "短的"},
    {"duanlian", "锻炼"},
    {"duanwujiekuaile", "端午节快乐"},
    {"duibi", "对比"},
    {"duibuqi", "对不起"},
    {"duide", "对的"},
    {"duoshao", "多少"},
    {"duoshu", "多数"},
    {"fangan", "方案"},
    {"fangfa", "方法"},
    {"fangshi", "方式"},
    {"fangxiang", "方向"},
    {"fangxin", "放心"},
    {"fangzi", "房子"},
    {"fanmen", "烦闷"},
    {"fanwan", "饭碗"},
    {"fanwei", "范围"},
    {"faxian", "发现"},
    {"feichang", "非常"},
    {"fengfu", "丰富"},
    {"fenghuaxueyue", "风花雪月"},
    {"fense", "粉色"},
    {"fenxi", "分析"},
    {"fumu", "父母"},
    {"fuqin", "父亲"},
    {"fuwu", "服务"},
    {"fuze", "负责"},
    {"gaikuo", "概括"},
    {"gainian", "概念"},
    {"gandong", "感动"},
    {"ganggang", "刚刚"},
    {"ganjin", "赶紧"},
    {"ganjue", "感觉"},
    {"gankuai", "赶快"},
    {"gaode", "高的"},
    {"gaodu", "高度"},
    {"gaoxing", "高兴"},
    {"gege", "哥哥"},
    {"gege", "各个"},
    {"genju", "根据"},
    {"gongsi", "公司"},
    {"gongtong", "共同"},
    {"gongxifacai", "恭喜发财"},
    {"gongzuo", "工作"},
    {"gongzuoshunli", "工作顺利"},
    {"goucheng", "构成"},
    {"gouwai", "购物"},
    {"guangfan", "广泛"},
    {"guanxi", "关系"},
    {"guanyu", "关于"},
    {"guding", "固定"},
    {"gugu", "姑姑"},
    {"guihua", "规划"},
    {"guize", "规则"},
    {"guoji", "国际"},
    {"guojia", "国家"},
    {"guoqingjiekuaile", "国庆节快乐"},
    {"haipa", "害怕"},
    {"haixiu", "害羞"},
    {"haobuhao", "好不好"},
    {"haode", "好的"},
    {"haohaizi", "好孩子"},
    {"heise", "黑色"},
    {"henduo", "很多"},
    {"henshao", "很少"},
    {"heyanyuese", "和颜悦色"},
    {"hongse", "红色"},
    {"houtian", "后天"},
    {"huaidan", "坏蛋"},
    {"huangse", "黄色"},
    {"huangzhang", "慌张"},
    {"huanjie", "环节"},
    {"huanjing", "环境"},
    {"huantianxidi", "欢天喜地"},
    {"huilai", "回来了"},
    {"huodong", "活动"},
    {"huoqu", "获取"},
    {"hushi", "忽视"},
    {"huxiang", "互相"},
    {"jiade", "假的"},
    {"jianchi", "坚持"},
    {"jianding", "坚定"},
    {"jianglai", "将来"},
    {"jiankang", "健康"},
    {"jiaoao", "骄傲"},
    {"jiaren", "家人"},
    {"jiayou", "加油"},
    {"jiben", "基本"},
    {"jichu", "基础"},
    {"jide", "记得"},
    {"jiegou", "结构"},
    {"jiejie", "姐姐"},
    {"jige", "几个"},
    {"jihua", "计划"},
    {"jinbu", "进步"},
    {"jineng", "技能"},
    {"jingcha", "警察"},
    {"jingji", "经济"},
    {"jingli", "经历"},
    {"jingya", "惊讶"},
    {"jingyan", "经验"},
    {"jinqule", "进去了"},
    {"jintian", "今天"},
    {"jiong", "激动"},
    {"jishu", "技术"},
    {"jiude", "旧的"},
    {"jiujiu", "舅舅"},
    {"jiushi", "就是"},
    {"juece", "决策"},
    {"juede", "觉得"},
    {"jueding", "决定"},
    {"jujinghuishen", "聚精会神"},
    {"kaifa", "开发"},
    {"kaishi", "开始"},
    {"kaixin", "开心"},
    {"keshi", "可是"},
    {"kexue", "科学"},
    {"keyi", "可以"},
    {"kongzhi", "控制"},
    {"kouruoxuanhe", "口若悬河"},
    {"kuaide", "快的"},
    {"kuaile", "快乐"},
    {"kunnan", "困难"},
    {"langlangshangkou", "朗朗上口"},
    {"lanse", "蓝色"},
    {"laodong", "劳动"},
    {"laonianren", "老年人"},
    {"laoshi", "老师"},
    {"laoshimen", "老师们"},
    {"lianghao", "良好"},
    {"lianxi", "联系"},
    {"like", "立刻"},
    {"lilai", "历来"},
    {"lingdao", "领导"},
    {"liulianwangfan", "流连忘返"},
    {"lixiang", "理想"},
    {"lizhi", "理智"},
    {"lunwen", "论文"},
    {"luoji", "逻辑"},
    {"lvse", "绿色"},
    {"lvxing", "旅行"},
    {"lvyou", "旅游"},
    {"madaochenggong", "马到成功"},
    {"mande", "慢的"},
    {"manzu", "满足"},
    {"maodun", "矛盾"},
    {"maozi", "帽子"},
    {"mashang", "马上"},
    {"meibushengshou", "美不胜收"},
    {"meige", "每个"},
    {"meiguanxi", "没关系"},
    {"meimei", "妹妹"},
    {"meiti", "媒体"},
    {"meiwenti", "没问题"},
    {"meiyou", "没有"},
    {"mengxiang", "梦想"},
    {"menkou", "门口"},
    {"mianji", "面积"},
    {"mianmianjudao", "面面俱到"},
    {"mingbai", "明白"},
    {"mingfuqishi", "名副其实"},
    {"mingtian", "明天"},
    {"mingzi", "名字"},
    {"mubiao", "目标"},
    {"mudi", "目的"},
    {"muqin", "母亲"},
    {"nage", "哪个"},
    {"nainai", "奶奶"},
    {"nanguo", "难过"},
    {"naozhong", "闹钟"},
    {"nenggou", "能够"},
    {"nengli", "能力"},
    {"nianling", "年龄"},
    {"nianqingren", "年轻人"},
    {"nihao", "你好"},
    {"nihaoma", "你好吗"},
    {"nongcunren", "农村人"},
    {"nonghou", "浓厚"},
    {"paichu", "排除"},
    {"paobu", "跑步"},
    {"peiyang", "培养"},
    {"pengyou", "朋友"},
    {"pengyoumen", "朋友们"},
    {"pingjia", "评价"},
    {"pingjing", "平静"},
    {"pinglun", "评论"},
    {"pingyijinren", "平易近人"},
    {"poqie", "迫切"},
    {"qianbao", "钱包"},
    {"qianchengsijin", "前程似锦"},
    {"qiantian", "前天"},
    {"qianxu", "谦虚"},
    {"qidai", "期待"},
    {"qilaile", "起来了"},
    {"qingbuzijin", "情不自禁"},
    {"qingjin", "请进"},
    {"qingkuang", "情况"},
    {"qingse", "青色"},
    {"qingshaodeng", "请稍等"},
    {"qingwen", "请问"},
    {"qingzuo", "请坐"},
    {"qipian", "欺骗"},
    {"qixinxieli", "齐心协力"},
    {"quanguo", "全国"},
    {"quanli", "权利"},
    {"quanliyifu", "全力以赴"},
    {"quanmian", "全面"},
    {"queren", "确认"},
    {"renshanrenhai", "人山人海"},
    {"renwei", "认为"},
    {"renyuan", "人员"},
    {"renzhen", "认真"},
    {"riqi", "日期"},
    {"rixinyueyi", "日新月异"},
    {"ruci", "如此"},
    {"ruguo", "如果"},
    {"ruhe", "如何"},
    {"sanbu", "散步"},
    {"shangbanle", "上班了"},
    {"shangsi", "上司"},
    {"shangwang", "上网"},
    {"shangwu", "上午"},
    {"shangxin", "伤心"},
    {"shanqingshuixiu", "山清水秀"},
    {"shebei", "设备"},
    {"shehui", "社会"},
    {"shei", "谁"},
    {"shengchan", "生产"},
    {"shenghuo", "生活"},
    {"shengjibobo", "生机勃勃"},
    {"shengming", "生命"},
    {"shengqi", "生气"},
    {"shengri", "生日"},
    {"shengrikuaile", "生日快乐"},
    {"shenke", "深刻"},
    {"shenme", "什么"},
    {"shenqing", "申请"},
    {"shentijiankang", "身体健康"},
    {"shenye", "深夜"},
    {"shide", "是的"},
    {"shihou", "时候"},
    {"shiji", "实际"},
    {"shijian", "时间"},
    {"shijian", "实践"},
    {"shishiqiushi", "实事求是"},
    {"shiwang", "失望"},
    {"shixian", "实现"},
    {"shiyan", "实验"},
    {"shiyong", "使用"},
    {"shouduan", "手段"},
    {"shouji", "手机"},
    {"shubao", "书包"},
    {"shuijiao", "睡觉"},
    {"shuijiaole", "睡觉了"},
    {"shuijiaoma", "睡觉吗"},
    {"shunengshengqiao", "熟能生巧"},
    {"shunli", "顺利"},
    {"shuoming", "说明"},
    {"shushu", "叔叔"},
    {"shuyu", "属于"},
    {"siji", "司机"},
    {"sikao", "思考"},
    {"siqianxianghou", "思前想后"},
    {"suanfa", "算法"},
    {"suiran", "虽然"},
    {"suoyi", "所以"},
    {"suoyou", "所有"},
    {"suzhi", "素质"},
    {"taideng", "台灯"},
    {"tangxiale", "躺下了"},
    {"taolun", "讨论"},
    {"taoyan", "讨厌"},
    {"tezheng", "特征"},
    {"tianyiwufeng", "天衣无缝"},
    {"tiaojian", "条件"},
    {"tiaowu", "跳舞"},
    {"tiaozheng", "调整"},
    {"tijian", "体检"},
    {"tongchang", "通常"},
    {"tongguo", "通过"},
    {"tongshi", "同时"},
    {"tongshi", "同事"},
    {"tongxue", "同学"},
    {"tongxuemen", "同学们"},
    {"tongyi", "统一"},
    {"tongzhimen", "同志们"},
    {"tuanjie", "团结"},
    {"tuice", "推测"},
    {"tuijian", "推荐"},
    {"waibiao", "外表"},
    {"waigong", "外公"},
    {"waipo", "外婆"},
    {"wancheng", "完成"},
    {"wangji", "忘记"},
    {"wangluo", "网络"},
    {"wanshang", "晚上"},
    {"wanshanghao", "晚上好"},
    {"wanshiruyi", "万事如意"},
    {"weiji", "危机"},
    {"weilai", "未来"},
    {"weishenme", "为什么"},
    {"weiyi", "唯一"},
    {"wenhua", "文化"},
    {"wenti", "问题"},
    {"woaini", "我爱你"},
    {"wode", "我的"},
    {"wuyouwulv", "无忧无虑"},
    {"wuzhi", "物质"},
    {"xiabanle", "下班了"},
    {"xiangfa", "想法"},
    {"xiangfuxiangcheng", "相辅相成"},
    {"xiangguan", "相关"},
    {"xianghu", "相互"},
    {"xiangmu", "项目"},
    {"xiangxiang", "想象"},
    {"xiangxin", "相信"},
    {"xiansheng", "先生"},
    {"xianzai", "现在"},
    {"xiaode", "小的"},
    {"xiaoguo", "效果"},
    {"xiaojie", "小姐"},
    {"xiaolv", "效率"},
    {"xiaopengyou", "小朋友"},
    {"xiaoxinyiyi", "小心翼翼"},
    {"xiashu", "下属"},
    {"xiawu", "下午"},
    {"xiawuhao", "下午好"},
    {"xichuwangwai", "喜出望外"},
    {"xiexie", "谢谢"},
    {"xiexiele", "谢谢了"},
    {"xiexieni", "谢谢你"},
    {"xiezhu", "协助"},
    {"xiezi", "鞋子"},
    {"xiezuo", "写作"},
    {"xihuan", "喜欢"},
    {"xijie", "细节"},
    {"xinde", "新的"},
    {"xingge", "性格"},
    {"xingshi", "形式"},
    {"xingwei", "行为"},
    {"xinhao", "辛苦了"},
    {"xinnian", "信念"},
    {"xinnianhao", "新年好"},
    {"xinniankuaile", "新年快乐"},
    {"xinxi", "信息"},
    {"xinxiangshicheng", "心想事成"},
    {"xinxinxiangrong", "欣欣向荣"},
    {"xiongwei", "雄伟"},
    {"xiwang", "希望"},
    {"xuanze", "选择"},
    {"xuduoren", "许多人"},
    {"xuesheng", "学生"},
    {"xuexi", "学习"},
    {"xuexiao", "学校"},
    {"xuexijinbu", "学习进步"},
    {"xuezhongsongtan", "雪中送炭"},
    {"xunlian", "训练"},
    {"xuqiu", "需求"},
    {"xuyao", "需要"},
    {"yangguang", "阳光"},
    {"yanjiu", "研究"},
    {"yaodian", "要点"},
    {"yaoshi", "钥匙"},
    {"yaosu", "要素"},
    {"yewu", "业务"},
    {"yeye", "爷爷"},
    {"yiban", "一般"},
    {"yiding", "一定"},
    {"yidong", "移动"},
    {"yiduier", "一对儿"},
    {"yifanfengshun", "一帆风顺"},
    {"yifu", "衣服"},
    {"yige", "一个"},
    {"yihou", "以后"},
    {"yihuir", "一会儿"},
    {"yijian", "意见"},
    {"yijing", "已经"},
    {"yiliao", "医疗"},
    {"yima", "姨妈"},
    {"yimingjingren", "一鸣惊人"},
    {"yindizhiyi", "因地制宜"},
    {"yinggai", "应该"},
    {"yingxiang", "影响"},
    {"yinhang", "银行"},
    {"yinian", "一年"},
    {"yinqi", "引起"},
    {"yinsu", "因素"},
    {"yinwei", "因为"},
    {"yinyue", "音乐"},
    {"yiqi", "一起"},
    {"yiqian", "以前"},
    {"yisheng", "医生"},
    {"yitian", "一天"},
    {"yizi", "椅子"},
    {"youtiaobuwen", "有条不紊"},
    {"youxi", "游戏"},
    {"youxian", "优先"},
    {"youxiu", "优秀"},
    {"youyu", "忧郁"},
    {"yuangong", "员工"},
    {"yuanli", "原理"},
    {"yuanwang", "愿望"},
    {"yuanxiaojiekuaile", "元宵节快乐"},
    {"yuanyi", "愿意"},
    {"yuedu", "阅读"},
    {"yundong", "运动"},
    {"yunshu", "运输"},
    {"yushijujin", "与时俱进"},
    {"zaijian", "再见"},
    {"zainali", "在哪里"},
    {"zaizaijieli", "再接再厉"},
    {"zaochen", "早晨"},
    {"zaoshang", "早上"},
    {"zaoshanghao", "早上好"},
    {"zengqiang", "增强"},
    {"zenme", "怎么"},
    {"zenmeban", "怎么办"},
    {"zenmeyang", "怎么样"},
    {"zhangai", "障碍"},
    {"zhanqilai", "站起来了"},
    {"zhaopin", "招聘"},
    {"zhaoqipengbo", "朝气蓬勃"},
    {"zhege", "这个"},
    {"zhencheng", "真诚"},
    {"zhende", "真的"},
    {"zhengce", "政策"},
    {"zhengfu", "政府"},
    {"zhengque", "正确"},
    {"zhengshi", "正式"},
    {"zhenxinshiyi", "真心实意"},
    {"zhexue", "哲学"},
    {"zhidao", "知道"},
    {"zhiliang", "质量"},
    {"zhiming", "指明"},
    {"zhitongdaohe", "志同道合"},
    {"zhixiang", "志向"},
    {"zhiyao", "只要"},
    {"zhiyou", "只有"},
    {"zhongdian", "重点"},
    {"zhongqiujiekuaile", "中秋节快乐"},
    {"zhongwu", "中午"},
    {"zhongxin", "中心"},
    {"zhongyao", "重要"},
    {"zhongzhichengcheng", "众志成城"},
    {"zhuangtai", "状态"},
    {"zhuanjia", "专家"},
    {"zhunque", "准确"},
    {"zhuoyouchengxiao", "卓有成效"},
    {"zhuozhong", "着重"},
    {"ziben", "资本"},
    {"ziji", "自己"},
    {"ziqiangbuxi", "自强不息"},
    {"zise", "紫色"},
    {"zonghe", "综合"},
    {"zongti", "总体"},
    {"zoulema", "走了吗"},
    {"zoulu", "走路"},
    {"zoumaguanhua", "走马观花"},
    {"zuotian", "昨天"},
    {"zuoxiale", "坐下了"},
    {"zuoyong", "作用"},
    {"zuoyoufengyuan", "左右逢源"},
    {NULL, NULL}};
#endif

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
lv_obj_t * lv_ime_pinyin_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

/*=====================
 * Setter functions
 *====================*/

/**
 * Set the keyboard of Pinyin input method.
 * @param obj  pointer to a Pinyin input method object
 * @param dict pointer to a Pinyin input method keyboard
 */

void lv_ime_pinyin_set_keyboard(lv_obj_t * obj, lv_obj_t * kb)
{
    if(kb) {
        LV_ASSERT_OBJ(kb, &lv_keyboard_class);
    }

    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    pinyin_ime->kb = kb;
    lv_obj_add_event_cb(pinyin_ime->kb, lv_ime_pinyin_kb_event, LV_EVENT_VALUE_CHANGED, obj);
    lv_obj_align_to(pinyin_ime->cand_panel, pinyin_ime->kb, LV_ALIGN_OUT_TOP_MID, 0, 0);
}

/**
 * Set the dictionary of Pinyin input method.
 * @param obj  pointer to a Pinyin input method object
 * @param dict pointer to a Pinyin input method dictionary
 */
void lv_ime_pinyin_set_dict(lv_obj_t * obj, lv_pinyin_dict_t * dict)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    init_pinyin_dict(obj, dict);
}

/**
 * Set mode, 26-key input(k26) or 9-key input(k9).
 * @param obj  pointer to a Pinyin input method object
 * @param mode   the mode from 'lv_keyboard_mode_t'
 */
void lv_ime_pinyin_set_mode(lv_obj_t * obj, lv_ime_pinyin_mode_t mode)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    LV_ASSERT_OBJ(pinyin_ime->kb, &lv_keyboard_class);

    pinyin_ime->mode = mode;

#if LV_IME_PINYIN_USE_K9_MODE
    if(pinyin_ime->mode == LV_IME_PINYIN_MODE_K9) {
        pinyin_k9_init_data(obj);
        lv_keyboard_set_map(pinyin_ime->kb, LV_KEYBOARD_MODE_USER_1, (const char *)lv_btnm_def_pinyin_k9_map,
                            (const)default_kb_ctrl_k9_map);
        lv_keyboard_set_mode(pinyin_ime->kb, LV_KEYBOARD_MODE_USER_1);
    }
#endif
}

/*=====================
 * Getter functions
 *====================*/

/**
 * Set the dictionary of Pinyin input method.
 * @param obj  pointer to a Pinyin IME object
 * @return     pointer to the Pinyin IME keyboard
 */
lv_obj_t * lv_ime_pinyin_get_kb(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    return pinyin_ime->kb;
}

/**
 * Set the dictionary of Pinyin input method.
 * @param obj  pointer to a Pinyin input method object
 * @return     pointer to the Pinyin input method candidate panel
 */
lv_obj_t * lv_ime_pinyin_get_cand_panel(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    return pinyin_ime->cand_panel;
}

/**
 * Set the dictionary of Pinyin input method.
 * @param obj  pointer to a Pinyin input method object
 * @return     pointer to the Pinyin input method dictionary
 */
lv_pinyin_dict_t * lv_ime_pinyin_get_dict(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    return pinyin_ime->dict;
}

/*=====================
 * Other functions
 *====================*/

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_ime_pinyin_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    uint16_t py_str_i = 0;
    uint16_t btnm_i   = 0;
    for(btnm_i = 0; btnm_i < (LV_IME_PINYIN_CAND_TEXT_NUM + 3); btnm_i++) {
        if(btnm_i == 0) {
            lv_btnm_def_pinyin_sel_map[btnm_i] = "<";
        } else if(btnm_i == (LV_IME_PINYIN_CAND_TEXT_NUM + 1)) {
            lv_btnm_def_pinyin_sel_map[btnm_i] = ">";
        } else if(btnm_i == (LV_IME_PINYIN_CAND_TEXT_NUM + 2)) {
            lv_btnm_def_pinyin_sel_map[btnm_i] = "";
        } else {
            lv_pinyin_cand_str[py_str_i][0]    = ' ';
            lv_btnm_def_pinyin_sel_map[btnm_i] = lv_pinyin_cand_str[py_str_i];
            py_str_i++;
        }
    }

    pinyin_ime->mode     = LV_IME_PINYIN_MODE_K26;
    pinyin_ime->py_page  = 0;
    pinyin_ime->ta_count = 0;
    pinyin_ime->cand_num = 0;
    lv_memset_00(pinyin_ime->input_char, sizeof(pinyin_ime->input_char));
    lv_memset_00(pinyin_ime->py_num, sizeof(pinyin_ime->py_num));
    lv_memset_00(pinyin_ime->py_pos, sizeof(pinyin_ime->py_pos));

    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);

    lv_obj_set_size(obj, LV_PCT(100), LV_PCT(55));
    lv_obj_align(obj, LV_ALIGN_BOTTOM_MID, 0, 0);

#if LV_IME_PINYIN_USE_DEFAULT_DICT
    init_pinyin_dict(obj, lv_ime_pinyin_def_dict);
#endif

    /* Init pinyin_ime->cand_panel */
    pinyin_ime->cand_panel = lv_btnmatrix_create(lv_scr_act());
    lv_btnmatrix_set_map(pinyin_ime->cand_panel, (const char **)lv_btnm_def_pinyin_sel_map);
    lv_obj_set_size(pinyin_ime->cand_panel, LV_PCT(100), LV_PCT(5));
    lv_obj_add_flag(pinyin_ime->cand_panel, LV_OBJ_FLAG_HIDDEN);

    lv_btnmatrix_set_one_checked(pinyin_ime->cand_panel, true);
    lv_obj_clear_flag(pinyin_ime->cand_panel, LV_OBJ_FLAG_CLICK_FOCUSABLE);

    /* Set cand_panel style*/
    // Default style
    lv_obj_set_style_bg_opa(pinyin_ime->cand_panel, LV_OPA_0, 0);
    lv_obj_set_style_border_width(pinyin_ime->cand_panel, 0, 0);
    lv_obj_set_style_pad_all(pinyin_ime->cand_panel, 8, 0);
    lv_obj_set_style_pad_gap(pinyin_ime->cand_panel, 0, 0);
    lv_obj_set_style_radius(pinyin_ime->cand_panel, 0, 0);
    lv_obj_set_style_pad_gap(pinyin_ime->cand_panel, 0, 0);
    lv_obj_set_style_base_dir(pinyin_ime->cand_panel, LV_BASE_DIR_LTR, 0);

    // LV_PART_ITEMS style
    lv_obj_set_style_radius(pinyin_ime->cand_panel, 12, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(pinyin_ime->cand_panel, lv_color_white(), LV_PART_ITEMS);
    lv_obj_set_style_bg_opa(pinyin_ime->cand_panel, LV_OPA_0, LV_PART_ITEMS);
    lv_obj_set_style_shadow_opa(pinyin_ime->cand_panel, LV_OPA_0, LV_PART_ITEMS);

    // LV_PART_ITEMS | LV_STATE_PRESSED style
    lv_obj_set_style_bg_opa(pinyin_ime->cand_panel, LV_OPA_COVER, LV_PART_ITEMS | LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(pinyin_ime->cand_panel, lv_color_white(), LV_PART_ITEMS | LV_STATE_PRESSED);

    /* event handler */
    lv_obj_add_event_cb(pinyin_ime->cand_panel, lv_ime_pinyin_cand_panel_event, LV_EVENT_VALUE_CHANGED, obj);
    lv_obj_add_event_cb(obj, lv_ime_pinyin_style_change_event, LV_EVENT_STYLE_CHANGED, NULL);

#if LV_IME_PINYIN_USE_K9_MODE
    pinyin_ime->k9_input_str_len  = 0;
    pinyin_ime->k9_py_ll_pos      = 0;
    pinyin_ime->k9_legal_py_count = 0;
    lv_memset_00(pinyin_ime->k9_input_str, LV_IME_PINYIN_K9_MAX_INPUT);

    pinyin_k9_init_data(obj);

    _lv_ll_init(&(pinyin_ime->k9_legal_py_ll), sizeof(ime_pinyin_k9_py_str_t));
#endif
}

static void lv_ime_pinyin_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    if(lv_obj_is_valid(pinyin_ime->kb)) lv_obj_del(pinyin_ime->kb);

    if(lv_obj_is_valid(pinyin_ime->cand_panel)) lv_obj_del(pinyin_ime->cand_panel);
}

static void lv_ime_pinyin_kb_event(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * kb        = lv_event_get_target(e);
    lv_obj_t * obj       = lv_event_get_user_data(e);

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

#if LV_IME_PINYIN_USE_K9_MODE
    static const char * k9_py_map[8] = {"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
#endif

    if(code == LV_EVENT_VALUE_CHANGED) {
        uint16_t btn_id = lv_btnmatrix_get_selected_btn(kb);
        if(btn_id == LV_BTNMATRIX_BTN_NONE) return;

        const char * txt = lv_btnmatrix_get_btn_text(kb, lv_btnmatrix_get_selected_btn(kb));
        if(txt == NULL) return;

#if LV_IME_PINYIN_USE_K9_MODE
        if(pinyin_ime->mode == LV_IME_PINYIN_MODE_K9) {
            lv_obj_t * ta            = lv_keyboard_get_textarea(pinyin_ime->kb);
            uint16_t tmp_btn_str_len = strlen(pinyin_ime->input_char);
            if((btn_id >= 16) && (tmp_btn_str_len > 0) && (btn_id < (16 + LV_IME_PINYIN_K9_CAND_TEXT_NUM))) {
                tmp_btn_str_len = strlen(pinyin_ime->input_char);
                lv_memset_00(pinyin_ime->input_char, sizeof(pinyin_ime->input_char));
                strcat(pinyin_ime->input_char, txt);
                pinyin_input_proc(obj);

                for(int index = 0; index < (pinyin_ime->ta_count + tmp_btn_str_len); index++) {
                    lv_textarea_del_char(ta);
                }

                pinyin_ime->ta_count         = tmp_btn_str_len;
                pinyin_ime->k9_input_str_len = tmp_btn_str_len;
                lv_textarea_add_text(ta, pinyin_ime->input_char);

                return;
            }
        }
#endif

        if(strcmp(txt, "Enter") == 0 || strcmp(txt, LV_SYMBOL_NEW_LINE) == 0) {
            pinyin_ime_clear_data(obj);
            lv_obj_add_flag(pinyin_ime->cand_panel, LV_OBJ_FLAG_HIDDEN);
        } else if(strcmp(txt, LV_SYMBOL_BACKSPACE) == 0) {
            // del input char
            if(pinyin_ime->ta_count > 0) {
                if(pinyin_ime->mode == LV_IME_PINYIN_MODE_K26) pinyin_ime->input_char[pinyin_ime->ta_count - 1] = '\0';
#if LV_IME_PINYIN_USE_K9_MODE
                else
                    pinyin_ime->k9_input_str[pinyin_ime->ta_count - 1] = '\0';
#endif

                pinyin_ime->ta_count = pinyin_ime->ta_count - 1;
                if(pinyin_ime->ta_count <= 0) {
                    lv_obj_add_flag(pinyin_ime->cand_panel, LV_OBJ_FLAG_HIDDEN);
#if LV_IME_PINYIN_USE_K9_MODE
                    lv_memset_00(lv_pinyin_k9_cand_str, sizeof(lv_pinyin_k9_cand_str));
                    strcpy(lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM], LV_SYMBOL_RIGHT "\0");
                    strcpy(lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM + 1], "\0");
#endif
                } else if(pinyin_ime->mode == LV_IME_PINYIN_MODE_K26) {
                    pinyin_input_proc(obj);
                }
#if LV_IME_PINYIN_USE_K9_MODE
                else if(pinyin_ime->mode == LV_IME_PINYIN_MODE_K9) {
                    pinyin_ime->k9_input_str_len = strlen(pinyin_ime->input_char) - 1;
                    pinyin_k9_get_legal_py(obj, pinyin_ime->k9_input_str, k9_py_map);
                    pinyin_k9_fill_cand(obj);
                    pinyin_input_proc(obj);
                }
#endif
            }
        } else if((strcmp(txt, "ABC") == 0) || (strcmp(txt, "abc") == 0) || (strcmp(txt, "1#") == 0)) {
            pinyin_ime->ta_count = 0;
            lv_memset_00(pinyin_ime->input_char, sizeof(pinyin_ime->input_char));
            return;
        } else if(strcmp(txt, LV_SYMBOL_KEYBOARD) == 0) {
            if(pinyin_ime->mode == LV_IME_PINYIN_MODE_K26) {
                lv_ime_pinyin_set_mode(pinyin_ime, LV_IME_PINYIN_MODE_K9);
            } else {
                lv_ime_pinyin_set_mode(pinyin_ime, LV_IME_PINYIN_MODE_K26);
                lv_keyboard_set_mode(pinyin_ime->kb, LV_KEYBOARD_MODE_TEXT_LOWER);
            }
            pinyin_ime_clear_data(obj);
        } else if(strcmp(txt, LV_SYMBOL_OK) == 0) {
            pinyin_ime_clear_data(obj);
        } else if((pinyin_ime->mode == LV_IME_PINYIN_MODE_K26) &&
                  ((txt[0] >= 'a' && txt[0] <= 'z') || (txt[0] >= 'A' && txt[0] <= 'Z'))) {
            strcat(pinyin_ime->input_char, txt);
            pinyin_input_proc(obj);
            pinyin_ime->ta_count++;
        }
#if LV_IME_PINYIN_USE_K9_MODE
        else if((pinyin_ime->mode == LV_IME_PINYIN_MODE_K9) && (txt[0] >= 'a' && txt[0] <= 'z')) {
            for(uint16_t i = 0; i < 8; i++) {
                if((strcmp(txt, k9_py_map[i]) == 0) || (strcmp(txt, "abc ") == 0)) {
                    if(strcmp(txt, "abc ") == 0)
                        pinyin_ime->k9_input_str_len += strlen(k9_py_map[i]) + 1;
                    else
                        pinyin_ime->k9_input_str_len += strlen(k9_py_map[i]);
                    pinyin_ime->k9_input_str[pinyin_ime->ta_count] = 50 + i;

                    break;
                }
            }
            pinyin_k9_get_legal_py(obj, pinyin_ime->k9_input_str, k9_py_map);
            pinyin_k9_fill_cand(obj);
            pinyin_input_proc(obj);
        } else if(strcmp(txt, LV_SYMBOL_LEFT) == 0) {
            pinyin_k9_cand_page_proc(obj, 0);
        } else if(strcmp(txt, LV_SYMBOL_RIGHT) == 0) {
            pinyin_k9_cand_page_proc(obj, 1);
        }
#endif
    }
}

static void lv_ime_pinyin_cand_panel_event(lv_event_t * e)
{
    lv_event_code_t code  = lv_event_get_code(e);
    lv_obj_t * cand_panel = lv_event_get_target(e);
    lv_obj_t * obj        = (lv_obj_t *)lv_event_get_user_data(e);

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    if(code == LV_EVENT_VALUE_CHANGED) {
        uint32_t id = lv_btnmatrix_get_selected_btn(cand_panel);
        if(id == 0) {
            pinyin_page_proc(obj, 0);
            return;
        }
        if(id == (LV_IME_PINYIN_CAND_TEXT_NUM + 1)) {
            pinyin_page_proc(obj, 1);
            return;
        }

        const char * txt = lv_btnmatrix_get_btn_text(cand_panel, id);
        lv_obj_t * ta    = lv_keyboard_get_textarea(pinyin_ime->kb);
        uint16_t index   = 0;
        for(index = 0; index < pinyin_ime->ta_count; index++) lv_textarea_del_char(ta);

        lv_textarea_add_text(ta, txt);

        pinyin_ime_clear_data(obj);
    }
}

static void pinyin_input_proc(lv_obj_t * obj)
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    pinyin_ime->cand_str = pinyin_search_matching(obj, pinyin_ime->input_char, &pinyin_ime->cand_num);
    if(pinyin_ime->cand_str == NULL) {
        return;
    }

    pinyin_ime->py_page = 0;

    for(uint8_t i = 0; i < LV_IME_PINYIN_CAND_TEXT_NUM; i++) {
        memset(lv_pinyin_cand_str[i], 0x00, sizeof(lv_pinyin_cand_str[i]));
        lv_pinyin_cand_str[i][0] = ' ';
    }

    // fill buf
    for(uint8_t i = 0; (i < pinyin_ime->cand_num && i < LV_IME_PINYIN_CAND_TEXT_NUM); i++) {
        for(uint8_t j = 0; j < 3; j++) {
            lv_pinyin_cand_str[i][j] = pinyin_ime->cand_str[i * 3 + j];
        }
    }

    lv_obj_clear_flag(pinyin_ime->cand_panel, LV_OBJ_FLAG_HIDDEN);
}

static void pinyin_page_proc(lv_obj_t * obj, uint16_t dir)
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;
    uint16_t page_num            = pinyin_ime->cand_num / LV_IME_PINYIN_CAND_TEXT_NUM;
    uint16_t sur                 = pinyin_ime->cand_num % LV_IME_PINYIN_CAND_TEXT_NUM;

    if(dir == 0) {
        if(pinyin_ime->py_page) {
            pinyin_ime->py_page--;
        }
    } else {
        if(sur == 0) {
            page_num -= 1;
        }
        if(pinyin_ime->py_page < page_num) {
            pinyin_ime->py_page++;
        } else
            return;
    }

    for(uint8_t i = 0; i < LV_IME_PINYIN_CAND_TEXT_NUM; i++) {
        memset(lv_pinyin_cand_str[i], 0x00, sizeof(lv_pinyin_cand_str[i]));
        lv_pinyin_cand_str[i][0] = ' ';
    }

    // fill buf
    uint16_t offset = pinyin_ime->py_page * (3 * LV_IME_PINYIN_CAND_TEXT_NUM);
    for(uint8_t i = 0; (i < pinyin_ime->cand_num && i < LV_IME_PINYIN_CAND_TEXT_NUM); i++) {
        if((sur > 0) && (pinyin_ime->py_page == page_num)) {
            if(i > sur) break;
        }
        for(uint8_t j = 0; j < 3; j++) {
            lv_pinyin_cand_str[i][j] = pinyin_ime->cand_str[offset + (i * 3) + j];
        }
    }
}

static void lv_ime_pinyin_style_change_event(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj       = lv_event_get_target(e);

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    if(code == LV_EVENT_STYLE_CHANGED) {
        const lv_font_t * font = lv_obj_get_style_text_font(obj, LV_PART_MAIN);
        lv_obj_set_style_text_font(pinyin_ime->cand_panel, font, 0);
    }
}

static void init_pinyin_dict(lv_obj_t * obj, lv_pinyin_dict_t * dict)
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    char headletter       = 'a';
    uint16_t offset_sum   = 0;
    uint16_t offset_count = 0;
    uint16_t letter_calc  = 0;

    pinyin_ime->dict = dict;

    for(uint16_t i = 0;; i++) {
        if((NULL == (dict[i].py)) || (NULL == (dict[i].py_mb))) {
            headletter                      = dict[i - 1].py[0];
            letter_calc                     = headletter - 'a';
            pinyin_ime->py_num[letter_calc] = offset_count;
            break;
        }

        if(headletter == (dict[i].py[0])) {
            offset_count++;
        } else {
            headletter                          = dict[i].py[0];
            letter_calc                         = headletter - 'a';
            pinyin_ime->py_num[letter_calc - 1] = offset_count;
            offset_sum += offset_count;
            pinyin_ime->py_pos[letter_calc] = offset_sum;

            offset_count = 1;
        }
    }
}

static char * pinyin_search_matching(lv_obj_t * obj, char * py_str, uint16_t * cand_num)
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    lv_pinyin_dict_t * cpHZ;
    uint8_t index, len = 0, offset;
    volatile uint8_t count = 0;

    if(*py_str == '\0') return NULL;
    if(*py_str == 'i') return NULL;
    if(*py_str == 'u') return NULL;
    if(*py_str == 'v') return NULL;

    offset = py_str[0] - 'a';
    len    = strlen(py_str);

    cpHZ  = &pinyin_ime->dict[pinyin_ime->py_pos[offset]];
    count = pinyin_ime->py_num[offset];

    while(count--) {
        for(index = 0; index < len; index++) {
            if(*(py_str + index) != *((cpHZ->py) + index)) {
                break;
            }
        }

        // perfect match
        if(len == 1 || index == len) {
            // The Chinese character in UTF-8 encoding format is 3 bytes
            *cand_num = strlen((const char *)(cpHZ->py_mb)) / 3;
            return (char *)(cpHZ->py_mb);
        }
        cpHZ++;
    }
    return NULL;
}

static void pinyin_ime_clear_data(lv_obj_t * obj)
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

#if LV_IME_PINYIN_USE_K9_MODE
    if(pinyin_ime->mode == LV_IME_PINYIN_MODE_K9) {
        pinyin_ime->k9_input_str_len  = 0;
        pinyin_ime->k9_py_ll_pos      = 0;
        pinyin_ime->k9_legal_py_count = 0;
        lv_memset_00(pinyin_ime->k9_input_str, LV_IME_PINYIN_K9_MAX_INPUT);
        lv_memset_00(lv_pinyin_k9_cand_str, sizeof(lv_pinyin_k9_cand_str));
        strcpy(lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM], LV_SYMBOL_RIGHT "\0");
        strcpy(lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM + 1], "\0");
    }
#endif

    pinyin_ime->ta_count = 0;
    lv_memset_00(lv_pinyin_cand_str, (sizeof(lv_pinyin_cand_str)));
    lv_memset_00(pinyin_ime->input_char, sizeof(pinyin_ime->input_char));

    lv_obj_add_flag(pinyin_ime->cand_panel, LV_OBJ_FLAG_HIDDEN);
}

#if LV_IME_PINYIN_USE_K9_MODE
static void pinyin_k9_init_data(lv_obj_t * obj)
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    uint16_t py_str_i = 0;
    uint16_t btnm_i   = 0;
    for(btnm_i = 19; btnm_i < (LV_IME_PINYIN_K9_CAND_TEXT_NUM + 21); btnm_i++) {
        if(py_str_i == LV_IME_PINYIN_K9_CAND_TEXT_NUM) {
            strcpy(lv_pinyin_k9_cand_str[py_str_i], LV_SYMBOL_RIGHT "\0");
        } else if(py_str_i == LV_IME_PINYIN_K9_CAND_TEXT_NUM + 1) {
            strcpy(lv_pinyin_k9_cand_str[py_str_i], "\0");
        } else {
            strcpy(lv_pinyin_k9_cand_str[py_str_i], " \0");
        }

        lv_btnm_def_pinyin_k9_map[btnm_i] = lv_pinyin_k9_cand_str[py_str_i];
        py_str_i++;
    }

    default_kb_ctrl_k9_map[0]                                   = LV_KEYBOARD_CTRL_BTN_FLAGS | 1;
    default_kb_ctrl_k9_map[4]                                   = LV_KEYBOARD_CTRL_BTN_FLAGS | 1;
    default_kb_ctrl_k9_map[5]                                   = LV_KEYBOARD_CTRL_BTN_FLAGS | 1;
    default_kb_ctrl_k9_map[9]                                   = LV_KEYBOARD_CTRL_BTN_FLAGS | 1;
    default_kb_ctrl_k9_map[10]                                  = LV_KEYBOARD_CTRL_BTN_FLAGS | 1;
    default_kb_ctrl_k9_map[14]                                  = LV_KEYBOARD_CTRL_BTN_FLAGS | 1;
    default_kb_ctrl_k9_map[15]                                  = LV_KEYBOARD_CTRL_BTN_FLAGS | 1;
    default_kb_ctrl_k9_map[LV_IME_PINYIN_K9_CAND_TEXT_NUM + 16] = LV_KEYBOARD_CTRL_BTN_FLAGS | 1;
}

static void pinyin_k9_get_legal_py(lv_obj_t * obj, char * k9_input, const char * py9_map[])
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    uint16_t len = strlen(k9_input);

    if((len == 0) || (len >= LV_IME_PINYIN_K9_MAX_INPUT)) {
        return;
    }

    char py_comp[LV_IME_PINYIN_K9_MAX_INPUT] = {0};
    int mark[LV_IME_PINYIN_K9_MAX_INPUT]     = {0};
    int index                                = 0;
    int flag                                 = 0;
    int count                                = 0;

    uint32_t ll_len                   = 0;
    ime_pinyin_k9_py_str_t * ll_index = NULL;

    ll_len   = _lv_ll_get_len(&pinyin_ime->k9_legal_py_ll);
    ll_index = _lv_ll_get_head(&pinyin_ime->k9_legal_py_ll);

    while(index != -1) {
        if(index == len) {
            if(pinyin_k9_is_valid_py(obj, py_comp)) {
                if((count >= ll_len) || (ll_len == 0)) {
                    ll_index = _lv_ll_ins_tail(&pinyin_ime->k9_legal_py_ll);
                    strcpy(ll_index->py_str, py_comp);
                } else if((count < ll_len)) {
                    strcpy(ll_index->py_str, py_comp);
                    ll_index = _lv_ll_get_next(&pinyin_ime->k9_legal_py_ll, ll_index);
                }
                count++;
            }
            index--;
        } else {
            flag = mark[index];
            if(flag < strlen(py9_map[k9_input[index] - '2'])) {
                py_comp[index] = py9_map[k9_input[index] - '2'][flag];
                mark[index]    = mark[index] + 1;
                index++;
            } else {
                mark[index] = 0;
                index--;
            }
        }
    }

    if(count > 0) {
        pinyin_ime->ta_count++;
        pinyin_ime->k9_legal_py_count = count;
    }
}

/*true: visible; false: not visible*/
static bool pinyin_k9_is_valid_py(lv_obj_t * obj, char * py_str)
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    lv_pinyin_dict_t * cpHZ = NULL;
    uint8_t index = 0, len = 0, offset = 0;
    uint16_t ret           = 1;
    volatile uint8_t count = 0;

    if(*py_str == '\0') return false;
    if(*py_str == 'i') return false;
    if(*py_str == 'u') return false;
    if(*py_str == 'v') return false;

    offset = py_str[0] - 'a';
    len    = strlen(py_str);

    cpHZ  = &pinyin_ime->dict[pinyin_ime->py_pos[offset]];
    count = pinyin_ime->py_num[offset];

    while(count--) {
        for(index = 0; index < len; index++) {
            if(*(py_str + index) != *((cpHZ->py) + index)) {
                break;
            }
        }

        // perfect match
        if(len == 1 || index == len) {
            return true;
        }
        cpHZ++;
    }
    return false;
}

static void pinyin_k9_fill_cand(lv_obj_t * obj)
{
    static uint16_t len = 0;
    uint16_t index = 0, tmp_len = 0;
    ime_pinyin_k9_py_str_t * ll_index = NULL;

    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    tmp_len = pinyin_ime->k9_legal_py_count;

    if(tmp_len != len) {
        lv_memset_00(lv_pinyin_k9_cand_str, sizeof(lv_pinyin_k9_cand_str));
        strcpy(lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM], LV_SYMBOL_RIGHT "\0");
        strcpy(lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM + 1], "\0");
        len = tmp_len;
    }

    ll_index = _lv_ll_get_head(&pinyin_ime->k9_legal_py_ll);
    strcpy(pinyin_ime->input_char, ll_index->py_str);
    while(ll_index) {
        if((index >= LV_IME_PINYIN_K9_CAND_TEXT_NUM) || (index >= pinyin_ime->k9_legal_py_count)) break;

        strcpy(lv_pinyin_k9_cand_str[index], ll_index->py_str);
        ll_index = _lv_ll_get_next(&pinyin_ime->k9_legal_py_ll, ll_index); /*Find the next list*/
        index++;
    }
    pinyin_ime->k9_py_ll_pos = index;

    lv_obj_t * ta = lv_keyboard_get_textarea(pinyin_ime->kb);
    for(index = 0; index < pinyin_ime->k9_input_str_len; index++) {
        lv_textarea_del_char(ta);
    }
    pinyin_ime->k9_input_str_len = strlen(pinyin_ime->input_char);
    lv_textarea_add_text(ta, pinyin_ime->input_char);
}

static void pinyin_k9_cand_page_proc(lv_obj_t * obj, uint16_t dir)
{
    lv_ime_pinyin_t * pinyin_ime = (lv_ime_pinyin_t *)obj;

    lv_obj_t * ta   = lv_keyboard_get_textarea(pinyin_ime->kb);
    uint16_t ll_len = _lv_ll_get_len(&pinyin_ime->k9_legal_py_ll);

    if((ll_len > LV_IME_PINYIN_K9_CAND_TEXT_NUM) && (pinyin_ime->k9_legal_py_count > LV_IME_PINYIN_K9_CAND_TEXT_NUM)) {
        ime_pinyin_k9_py_str_t * ll_index = NULL;
        uint16_t tmp_btn_str_len          = 0;
        int count                         = 0;

        ll_index = _lv_ll_get_head(&pinyin_ime->k9_legal_py_ll);
        while(ll_index) {
            if(count >= pinyin_ime->k9_py_ll_pos) break;

            ll_index = _lv_ll_get_next(&pinyin_ime->k9_legal_py_ll, ll_index); /*Find the next list*/
            count++;
        }

        if((NULL == ll_index) && (dir == 1)) return;

        lv_memset_00(lv_pinyin_k9_cand_str, sizeof(lv_pinyin_k9_cand_str));
        strcpy(lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM], LV_SYMBOL_RIGHT "\0");
        strcpy(lv_pinyin_k9_cand_str[LV_IME_PINYIN_K9_CAND_TEXT_NUM + 1], "\0");

        // next page
        if(dir == 1) {
            count = 0;
            while(ll_index) {
                if(count >= (LV_IME_PINYIN_K9_CAND_TEXT_NUM - 1)) break;

                strcpy(lv_pinyin_k9_cand_str[count], ll_index->py_str);
                ll_index = _lv_ll_get_next(&pinyin_ime->k9_legal_py_ll, ll_index); /*Find the next list*/
                count++;
            }
            pinyin_ime->k9_py_ll_pos += count - 1;

        }
        // previous page
        else {
            count    = LV_IME_PINYIN_K9_CAND_TEXT_NUM - 1;
            ll_index = _lv_ll_get_prev(&pinyin_ime->k9_legal_py_ll, ll_index);
            while(ll_index) {
                if(count < 0) break;

                strcpy(lv_pinyin_k9_cand_str[count], ll_index->py_str);
                ll_index = _lv_ll_get_prev(&pinyin_ime->k9_legal_py_ll, ll_index); /*Find the previous list*/
                count--;
            }

            if(pinyin_ime->k9_py_ll_pos > LV_IME_PINYIN_K9_CAND_TEXT_NUM) pinyin_ime->k9_py_ll_pos -= 1;
        }

        lv_textarea_set_cursor_pos(ta, LV_TEXTAREA_CURSOR_LAST);
    }
}

#endif /*LV_IME_PINYIN_USE_K9_MODE*/

#endif /*LV_USE_IME_PINYIN*/
