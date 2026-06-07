// Searchengine.cpp: implementation of the Searchengine class.
//
//////////////////////////////////////////////////////////////////////
/////////////////new
#include "stdafx.h"
#include "sstream"
#include <string>
#include <iostream>
#include "YaMaXun.h"
#include "Searchengine.h"
#include "math.h"
#include <cassert>
#include "algorithm"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#define new DEBUG_NEW
#endif
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
mov killmoveTable[9];
movegenerator *mg;//走法产生指针
int nDistance;
int Player;
int Limit_Count;
BYTE curposition[12][12];
mov nullmove;
extern double WS;

int times;
int testc;
int md = 1;
int node;
unsigned int Verteilung = 1000;//限定的时间 


struct RS {
	mov curhashmove;
	int curcount, nCount;
	mov Next(int depth);
};

Searchengine::Searchengine()
{

}

Searchengine::~Searchengine()
{
	delete m_HistoryTable;
	delete m_pTT;
}

BYTE Searchengine::makemove(mov *MOVE)//落子，返回类型，2-己方棋子，3-敌方棋子,调用Hash_MakeMove()
{
	Hash_MakeMove(MOVE, curposition);
	Player = 1 - Player;
	nDistance++;//移动次数＋1
	BYTE ID;
	ID = curposition[MOVE->lx][MOVE->ly];//把移动后位置的棋子类型记为ID
	curposition[MOVE->x][MOVE->y] = ID;//将终点位置处的棋子类型置为当前值
	curposition[MOVE->lx][MOVE->ly] = 0;//将移动前位置的棋子类型置为0
	curposition[MOVE->barx][MOVE->bary] = 1;//将设置的障碍位置处的棋子类型置为1
	return ID;//即：返回当前移动棋子的类型：障碍为1；己方为2；敌方为3
}
void Searchengine::unmakemove(mov *MOVE, BYTE ID)//撤回，调用Hash_UnMakeMove(),sR()
{
	Hash_UnMakeMove(MOVE, curposition);
	Player = 1 - Player;
	nDistance--;//移动次数-1
	curposition[MOVE->barx][MOVE->bary] = 0;
	curposition[MOVE->lx][MOVE->ly] = ID;
	curposition[MOVE->x][MOVE->y] = 0;
}
mov Searchengine::searchagoodmove(BYTE position[][12])//搜索，调用Bs.evaluation（），
{
	int i, j;
	nullmove.barx = nullmove.bary = nullmove.lx = nullmove.ly = nullmove.score = nullmove.x = nullmove.y = 0;
	int punkt = 0;//障碍物数
	for (i = 1; i < 11; i++)//计算障碍物数
		for (j = 1; j < 11; j++)
		{
			if (position[i][j] == 1)
				punkt++;
		}
	
	movegenerator As;
	evaluationfunction Bs;
	mg = &As;//走法生成器对象指针指向局部的走法生成器
	ef = &Bs;//评估类对象指针指向局部的评估类对象
	node = 0;
	m_HistoryTable = new int[1000000];//历史记录表
	memset(m_HistoryTable, 0, 1000000 * 4);//清空棋盘历史记录表
	memset(killmoveTable, 0, 9 * sizeof(mov));//可移动的八个棋子的存储
	Bs.evaluation(position, 1);//评估黑棋此时的状态
	WS = Bs.w;//evaluationfunction中的一个评估值

	if (punkt % 2 == 0)
	{
		Verteilung = 10000;
		Limit_Count = 100;
		md = 1;

	}
	else
	{
		Verteilung = 10000;
		Limit_Count = 100;
		md = 1;
	}
/*
	if (punkt % 2 == 0)
	{
		if (WS >= 62)
		{
			Verteilung = 28000;
			Limit_Count = 210;
			md = 3;
		}
		if (WS < 62 && WS >= 58)
		{
			Verteilung = 30000;
			Limit_Count = 300;
			md = 3;
		}
		if (WS < 58 && WS >= 48)
		{
			Verteilung = 35000;
			Limit_Count = 210;
			md = 5;
		}
		if (WS < 48 && WS >= 42)
		{
			Verteilung = 30000;
			Limit_Count = 250;
			md = 5;
		}
		if (WS < 42 && WS >= 32)
		{
			Verteilung = 40000;
			Limit_Count = 150;
			md = 5;
		}
		if (WS < 32 && WS >= 22)
		{
			Verteilung = 35000;
			Limit_Count = 200;
			md = 5;
		}
		if (WS < 22 && WS >= 15)
		{
			Verteilung = 30000;
			Limit_Count = 250;
			md = 5;
		}
		if (WS < 15)
		{
			Verteilung = 30000;
			Limit_Count = 100;
			md = 5;
		}
	}
	else//人先下
	{
		if (WS >= 60)
		{
			Verteilung = 22000;
			Limit_Count = 220;
			md = 3;
		}
		if (WS < 60 && WS >= 58)
		{
			Verteilung = 25000;
			Limit_Count = 300;
			md = 3;
		}
		if (WS < 58 && WS >= 48)
		{
			Verteilung = 40000;
			Limit_Count = 200;
			md = 5;
		}
		if (WS < 48 && WS >= 42)
		{
			Verteilung = 28000;
			Limit_Count = 250;
			md = 5;
		}
		if (WS < 42 && WS >= 32)
		{
			Verteilung = 45000;
			Limit_Count = 150;
			md = 5;
		}
		if (WS < 32 && WS >= 28)
		{
			Verteilung = 32000;
			Limit_Count = 200;
			md = 5;
		}
		if (WS < 28)
		{
			Verteilung = 20000;
			Limit_Count = 200;
			md = 5;
		}
	}
*/

	testc = 0;
	nDistance = 0;
	node = 0;
	Player = 0;
	InitializeHashKey();
	memcpy(curposition, position, 144);
	CalculateInitHashKey(position);
	times = GetTickCount();//某个方法计时时间
	bestmove = nullmove;
/*	for (Maxdepth = 1; Maxdepth <= md; Maxdepth++)//搜索层数逐渐增加
//	{
		if (GetTickCount() - times > Verteilung)
		{
			break;
		}
		ms(-20000, 20000, Maxdepth);
	}
	*/
		Maxdepth = md;
		ms(-20000, 20000, Maxdepth);
	return bestmove;
	
}

double Searchengine::ms(double alpha, double beta, int depth)//通过α、β的值模拟找出最佳移动的位移
{
	double score;
	double best = -20000;
	mov *mv;
	mov hashmv, bestmv;
	int  i;
	RS Rs;
	BYTE ID;
	ENTRY_TYPE hashflag;
	if ((GetTickCount() - times) > Verteilung)//结束
	{
		return 1234567;
	}
	score = LookUpHashTable(alpha, beta, depth, hashmv);
	if (score != 66666)
	{
		return score;
	}
	if (depth == 0)
	{
		testc++;//评价数
		best = ef->evaluation(curposition, Player);
		EnterHashTable(_exact, score, depth, hashmv);//将此时的值填进哈希表中
		return best;
	}
	Rs.nCount = mg->Greatepossiblemove(curposition, Player, depth);
	if (depth == Maxdepth)//评估排序
	{
		for (i = 0; i < Rs.nCount; i++)
		{
			if ((GetTickCount() - times) > Verteilung)//结束
			{
				return 1234567;
			}
			mv = &mg->moveline[depth][i];/////////////
			ID = makemove(mv);
			mv->score = ef->evaluation(curposition, 1 - Player)+ 0.8*GetHistoryScore(mv);
			unmakemove(mv, ID);
		}
		std::sort(mg->moveline[depth], mg->moveline[depth] + Rs.nCount, cmp);
		if (Rs.nCount > Limit_Count)
		{
			Rs.nCount = Limit_Count;
		}
	}
	else//历史启发排序，效率很高
	{
		for (i = 0; i < Rs.nCount; i++)
		{
			mg->moveline[depth][i].score = 0.8*GetHistoryScore(&mg->moveline[depth][i]);
		}
		std::sort(mg->moveline[depth], mg->moveline[depth] + Rs.nCount, cmp);
	}
	if (Rs.nCount == 0)
	{
		return -10000;
	}
	//普通AB剪枝+置换表
	hashflag = _upper_bound;
	bestmv.barx = bestmv.bary = bestmv.lx = bestmv.ly = bestmv.x = bestmv.y = 0;
	if (xor (killmoveTable[nDistance], nullmove))
	{
		for (i = 0; i < Rs.nCount; ++i)
		{
			if (!xor (killmoveTable[nDistance], mg->moveline[depth][i]))
			{
				swap(mg->moveline[depth][0], mg->moveline[depth][i]);
			}
		}
	}
	for (i = 0; i < Rs.nCount; ++i)
	{
		mv = &mg->moveline[depth][i];
		if (depth == md && (GetTickCount() - times) < Verteilung)
		{
			node++;//节点
		}
		ID = makemove(mv);
		if (best == -20000) 
		{
			score = -ms(-beta, -alpha, depth - 1);
		}
		else
		{
			score = -ms(-alpha - .0001, -alpha, depth - 1);
			if (score > best && score<beta)
			{
				score = -ms(-beta, -alpha, depth - 1);
			}
		}
		unmakemove(mv, ID);
		if (score > best)//寻找上界
		{
			best = score;
			
			if (depth == Maxdepth)//达到深度最深时确定上界
			{
				bestmove = *mv;
				bestmove.score = best;
			}
			if (score >= alpha)//确定上界alpha
			{
				hashflag = _exact;
				bestmv = *mv;
				alpha = score;
			}
			if (score >= beta)//确定下界beta
			{
				hashflag = _lower_bound;
				bestmv = *mv;
				break;
			}
		}
	}
	EnterHashTable(hashflag, best, depth, bestmv);
	if (xor (bestmv, nullmove)) //如果走法不一样，进入
	{
		EnterHistoryScore(&bestmv, depth);
		killmoveTable[nDistance] = bestmv;

	}
	if (best == -20000)
	{
		return 1234567;
	}
	return best;
}

bool cmp(mov mov1, mov mov2)
{
	return mov1.score > mov2.score;
}

bool xor(mov move1, mov move2)//判断两个走法是否不同
{
	if (move1.barx == move2.barx && move1.bary == move2.bary && move1.lx == move2.lx
		&& move1.ly == move2.ly && move1.x == move2.x && move1.y == move2.y)
		return false;
	else
		return true;
}

LONGLONG rand64(void)//生成随机数种子
{
	return rand() ^ ((LONGLONG)rand() << 15) ^ ((LONGLONG)rand() << 30) ^
		((LONGLONG)rand() << 45) ^ ((LONGLONG)rand() << 60);
}
LONG rand32(void)
{
	return rand() ^ ((LONG)rand() << 15) ^ ((LONG)rand() << 30);

}
void Searchengine::InitializeHashKey()//随机生成32/64哈希数表
{
	int i, j, k;
	srand((unsigned)time(NULL));
	for (i = 0; i < 4; i++)
		for (j = 0; j < 10; j++)
			for (k = 0; k < 10; k++)
			{
				m_nHashKey32[i][j][k] = rand32();
				m_ulHashKey64[i][j][k] = rand64();
			}
	m_pTT = new HashItem[2048 * 2048];//my_pTT指向一个哈希表数组
}
void Searchengine::CalculateInitHashKey(BYTE position[][12])//初始化32位和64位哈希值
{
	int i, j;
	BYTE nStoneType;
	m_HashKey32 = 0;
	m_HashKey64 = 0;
	for (i = 1; i < 11; i++) //确定32位和64位哈希值
		for (j = 1; j < 11; j++)
		{
			nStoneType = position[i][j];

			if (nStoneType != 0)    //0=NO_CHESS  
			{
				m_HashKey32 = m_HashKey32 ^ m_nHashKey32[nStoneType][i - 1][j - 1];// ^为按位或
				m_HashKey64 = m_HashKey64 ^ m_ulHashKey64[nStoneType][i - 1][j - 1];
			}
		}
}
void Searchengine::Hash_MakeMove(mov *MOVE, BYTE position[][12])
{
	BYTE FromID;
	FromID = position[MOVE->lx][MOVE->ly];//获取 是棋子还是障碍/敌方棋子
	////////////////////起子
	m_HashKey32 = m_HashKey32^m_nHashKey32[FromID][MOVE->lx - 1][MOVE->ly - 1];   //^为按位或
	m_HashKey64 = m_HashKey64 ^m_ulHashKey64[FromID][MOVE->lx - 1][MOVE->ly - 1];
	////////////////////////落子/////////////////////////////////////////
	m_HashKey32 = m_HashKey32^m_nHashKey32[FromID][MOVE->x - 1][MOVE->y - 1];
	m_HashKey64 = m_HashKey64 ^ m_ulHashKey64[FromID][MOVE->x - 1][MOVE->y - 1];
	/////////////////////////////放置障碍/////////////////// 障碍=1
	m_HashKey32 = m_HashKey32^m_nHashKey32[1][MOVE->barx - 1][MOVE->bary - 1];
	m_HashKey64 = m_HashKey64 ^ m_ulHashKey64[1][MOVE->barx - 1][MOVE->bary - 1];
}
void Searchengine::Hash_UnMakeMove(mov *MOVE, BYTE position[][12])
{
	BYTE ToID;
	ToID = position[MOVE->x][MOVE->y];
	/////////////////////复原障碍//////////////////////
	m_HashKey32 = m_HashKey32^m_nHashKey32[1][MOVE->barx - 1][MOVE->bary - 1];
	m_HashKey64 = m_HashKey64 ^ m_ulHashKey64[1][MOVE->barx - 1][MOVE->bary - 1];
	////////////////复原落子点///////////////////////
	m_HashKey32 = m_HashKey32^m_nHashKey32[ToID][MOVE->x - 1][MOVE->y - 1];
	m_HashKey64 = m_HashKey64 ^ m_ulHashKey64[ToID][MOVE->x - 1][MOVE->y - 1];
	//////////////////////////////复员起子点///////////////////////
	m_HashKey32 = m_HashKey32^m_nHashKey32[ToID][MOVE->lx - 1][MOVE->ly - 1];
	m_HashKey64 = m_HashKey64 ^m_ulHashKey64[ToID][MOVE->lx - 1][MOVE->ly - 1];
}

double Searchengine::LookUpHashTable(double alpha, double beta, int depth, mov  &mv)//根据αβ找出对应棋子mv的评估值
{
	int x;
	HashItem * pht;
	x = m_HashKey32 & 0x3FFFFF;//与上1111111111111111111111
	pht = &m_pTT[x];
	if (pht->checksum != m_HashKey64)
	{
		mv.barx = mv.bary = mv.lx = mv.ly = mv.x = mv.y = 0;
		return 66666;
	}
	mv = pht->hashmove;
	if (pht->depth >= depth)
	{
		switch (pht->entry_type)
		{
		case _exact:
			return pht->eval;
		case _lower_bound:
			if (pht->eval >= beta)
				return (pht->eval);
			else
				break;
		case _upper_bound:
			if (pht->eval <= alpha)
				return (pht->eval);
			else
				break;
		}
	}
	return 66666;
}

void Searchengine::EnterHashTable(ENTRY_TYPE entry_type, double eval, short depth, mov mv)//将数据填入哈希表中
{
	int x;
	HashItem * pht;
	x = m_HashKey32 & 0x3FFFFF;//二十位哈希地址
	pht = &m_pTT[x];//哈希表指针指向一个哈希数组
	if (pht->depth > depth)
	{
		return;
	}
	pht->checksum = m_HashKey64;
	pht->entry_type = entry_type;
	pht->hashmove = mv;
	pht->eval = eval;
	pht->depth = depth;
}

BYTE Searchengine::GetHistoryScore(mov *MOVE)//返回单个棋子移动的步数
{
	int number;
	number = (MOVE->lx - 1) + (MOVE->ly - 1) * 10 + (MOVE->x - 1) * 100 + (MOVE->y - 1) * 1000 + (MOVE->barx - 1) * 10000 + (MOVE->bary - 1) * 100000;
	return m_HistoryTable[number];
}

void Searchengine::EnterHistoryScore(mov *MOVE, int depth)//记录单个棋子移动的步数
{
	int number;
	number = (MOVE->lx - 1) + (MOVE->ly - 1) * 10 + (MOVE->x - 1) * 100 + (MOVE->y - 1) * 1000 + (MOVE->barx - 1) * 10000 + (MOVE->bary - 1) * 100000;
	m_HistoryTable[number] += 1 << depth;
}