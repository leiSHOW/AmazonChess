//evaluateFunction.h：根据当前棋盘计算评估值
//

#include"AlphaBeta.h"
#include"DataStruct.h"
#include"AmazonAI.h"
#include<math.h>

#define MAX(a,b) (a>b?a:b)
#define MIN(a,b) (a<b?a:b)

//局面评估值
extern int unacheive;
extern int countBlackBelong;
extern int countBlackControl;
extern int countWhiteBelong;
extern int countWhiteControl;
extern int countShare;

//评估块选择标志
extern int sign;

//分析评估变量---都是全局变量

extern double t;

extern double tq, tk;    //领土特征值,tq----queenmove  tk----kingmove
//分别代表双方基于Queen以及 King 走法的对空格的控制权的评估值


extern double pq, pk;   //位置特征值,pq---queenmove   pk---kingmove
//为位置position特征值，分别表示双方基于 Queen以及 King 走法相对空格的位置优劣的评估值；

extern double mb;         //计算灵活度

extern double ac;         // 计算领土控制权

extern double w, s;      //阶段评估值w以及修正参数


//KingMove和QueenMove的模拟棋盘----都是全局变量
extern int King_Move_Black[12][12];
extern int King_Move_White[12][12];
extern int Queen_Move_Black[12][12];
extern int Queen_Move_White[12][12];
extern int Mobility[12][12];//灵活度的棋盘
extern double mWhite[4];
extern double mBlack[4];
extern double area[12][12];

extern double a, b, c, d, e;


/////////函数声明//////////
void SearchKingMove();
void SearchQueenMove();
void SearchControlArea();
void tqaccount();
void tkaccount();
void pqaccount();
void pkaccount();
void MobilitySearch();
void mbaccount();
void saccount();
void waccount();
void acacount();
double Evaluate(int side);
