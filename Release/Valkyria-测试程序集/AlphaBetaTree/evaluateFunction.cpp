#include"evaluateFunction.h"

//评估函数调用参数
int sign = 0;
//评估因子
double t=0,tk = 0, tq = 0, pq = 0, pk = 0, w = 0, s = 0,mb = 0,ac = 0;

//局面评估值
int unacheive = 0;
int countBlackBelong = 0;
int countBlackControl = 0;
int countWhiteBelong = 0;
int countWhiteControl = 0;
int countShare = 0;

//评估因子权重系数
double a, b, c, d, e;

//数组用于存放信息
int King_Move_Black[12][12] = {0};
int King_Move_White[12][12] = {0};
int Queen_Move_Black[12][12] = {0};
int Queen_Move_White[12][12] = {0};
int Mobility[12][12] = {0};
double mWhite[4] = {0};
double mBlack[4] = {0};
double area[12][12] = {0};


//////最终局面的评估函数/////
double Evaluate(int side)
{
	switch (sign)
	{
	case 0://仅供阶段评估函数使用
	{
		SearchKingMove();
		SearchQueenMove();
		MobilitySearch();
		SearchControlArea();
		waccount();
		acacount();
		mbaccount();
		tqaccount();
		tkaccount();
		pqaccount();
		pkaccount();
		saccount();
		a = (17 / (w + 17));
		b = (w / (w + 49.03));
		c = (1 - (a + b)) / 2;
		t = a * tq + b * tk / 2 + c * ((pq + pk) / 2);
		return 0;
	}
	case CHOOSE_POS_STAGE:
	{
		//调用评估函数计算评估因子
		SearchKingMove();
		SearchQueenMove();
		MobilitySearch();
		mbaccount();
		tqaccount();
		tkaccount();
		pqaccount();
		pkaccount();
		a = (17 / (w + 17));
		b = (w / (w + 49.03));
		c = (1 - (a + b)) / 2;
		t = a * tq + b * tk / 2 + c * ((pq + pk) / 2);
		if (t >= 0) {
			if (mb > 75)
				t *= 2;
			else if (mb <= 75 && mb > 50)
				t *= 1.8;
			else if (mb <= 50 && mb > 20)
				t *= 1.5;
			else if (mb <= 20 && mb > 10)
				t *= 1.2;
			else if (mb <= 10 && mb > 0)
				t *= 1.1;
			else if (mb <= 0 && mb > -10)
				t *= 0.9;
			else if (mb <= -10 && mb > -20)
				t *= 0.7;
			else if (mb <= -20 && mb > -50)
				t *= 0.5;
			else if (mb <= -50 && mb > -75)
				t *= 0.3;
			else if (mb <= -75)
				t *= 0.1;
		}
		else {
			if (mb > 75)
				t *= 0.4;
			else if (mb <= 75 && mb > 50)
				t *= 0.6;
			else if (mb <= 50 && mb > 20)
				t *= 0.8;
			else if (mb <= 20 && mb > 10)
				t *= 0.9;
			else if (mb <= 10 && mb > -10)
				t = t;
			else if (mb <= -10 && mb > -20)
				t *= 1.2;
			else if (mb <= -20 && mb > -50)
				t *= 1.5;
			else if (mb <= -50 && mb > -75)
				t *= 1.8;
			else if (mb <= -75)
				t *= 2;
		}
		return t * side;
	}
	case BUILD_AREA_STAGE_1:
	{
		//调用评估函数计算评估因子
		SearchKingMove();
		SearchQueenMove();
		MobilitySearch();
		mbaccount();
		tqaccount();
		tkaccount();
		pqaccount();
		pkaccount();
		a = (17 / (w + 17));
		b = (w / (w + 49.03));
		c = (1 - (a + b)) / 2;
		t = 0.8 * (a * tq + b * tk / 2 + c * ((pq + pk) / 2)) + 0.1*ac ;
		if (t >= 0) {
			if (mb > 75)
				t *= 2;
			else if (mb <= 75 && mb > 40)
				t *= 1.2;
			else if (mb <= 40 && mb > 20)
				t *= 1.1;
			else if (mb <= 20 && mb > 10)
				t *= 1.05;
			else if (mb <= 10 && mb > -10)
				t = t;
			else if (mb <= -10 && mb > -20)
				t *= 0.95;
			else if (mb <= -20 && mb > -40)
				t *= 0.8;
			else if (mb <= -40 && mb > -75)
				t *= 0.7;
			else if (mb <= -75)
				t *= 0.6;
		}
		else {
			if (mb > 75)
				t *= 0.6;
			else if (mb <= 75 && mb > 40)
				t *= 0.8;
			else if (mb <= 40 && mb > 20)
				t *= 0.9;
			else if (mb <= 20 && mb > 10)
				t *= 0.98;
			else if (mb <= 10 && mb > -10)
				t = t;
			else if (mb <= -10 && mb > -20)
				t *= 1.2;
			else if (mb <= -20 && mb > -40)
				t *= 1.3;
			else if (mb <= -40 && mb > -75)
				t *= 1.5;
			else if (mb <= -75)
				t *= 1.8;
		}
		return t * side;
	}
	case BUILD_AREA_STAGE_2:
		// ///////////////////////////////含w评估函数//////////////////////////////
		//采用 t = f1(w) * tq + f2(w) * tk + f3(w) * pq + f4(w) * pk
	{
		SearchKingMove();//生成kingmove棋盘
		SearchQueenMove();//生成queemove棋盘
		SearchControlArea();
		/////计算五个评估值//////
		tqaccount();
		tkaccount();
		pqaccount();
		pkaccount();
		waccount();
		mbaccount();
		saccount();
		acacount();
		//////计算权重////////
		a = (17 / (w + 17));
		b = (w / (w + 49.03));
		c = (1 - (a + b)) / 2;
		t = 0.6 * (a * tq + b * tk / 2 + c * ((pq + pk) / 2)) + 0.3 * ac;
		if (t >= 0) {
			if (mb > 20)
				t *= 1.2;
			if (mb < -20)
				t *= 0.8;
		}
		else
		{
			if (mb > 20)
				t *= 0.8;
			if (mb < -20)
				t *= 1.2;
		}
		return side * t;
	}
	case BUILD_AREA_STAGE_3:
	{
		// ///////////////////////////////含w评估函数//////////////////////////////
		//采用 t = f1(w) * tq + f2(w) * tk + f3(w) * pq + f4(w) * pk
		SearchKingMove();//生成kingmove棋盘
		SearchQueenMove();//生成queemove棋盘
		SearchControlArea();
		/////计算五个评估值//////
		tqaccount();
		tkaccount();
		pqaccount();
		pkaccount();
		waccount();
		saccount();
		acacount();
		//////计算权重////////
		a = (17 / (w + 17));
		b = (w / (w + 49.03));
		c = (1 - (a + b)) / 2;
		t = 0.5 * (a * tq + b * tk / 2 + c * ((pq + pk) / 2)) + 0.6 * ac;
		return side * t;
	}
	case FILL_AREA_STAGE:
	{
		// ///////////////////////////////含w评估函数//////////////////////////////
		//采用 t = f1(w) * tq + f2(w) * tk + f3(w) * pq + f4(w) * pk
		SearchKingMove();//生成kingmove棋盘
		SearchQueenMove();//生成queemove棋盘
		SearchControlArea();
		/////计算五个评估值//////
		tqaccount();
		tkaccount();
		acacount();
		//////计算权重////////
		t = ac ;
		return side* t;
	}
	default:
		return 0;
		break;
	}
}

double areaValue(double a) {
	if (a == BARRIER) {
		return 0;
	}
	else return pow(a, -1);
}

void SearchControlArea() {
	for (int  i = 0; i < 12; i++)
	{
		for (int j = 0; j < 12; j++)
		{
			area[i][j] = 0;
			if (CurPosition[i][j] == BARRIER)
			{
				area[i][j] = 3;
			}
			else if (CurPosition[i][j] == BLACKCHESS)
			{
				area[i][j] = 2;
			}
			else if (CurPosition[i][j] == WHITECHESS)
			{
				area[i][j] = -2;
			}
			else if (CurPosition[i][j] == EMPTY && Queen_Move_Black[i][j] == BARRIER && Queen_Move_White[i][j] == BARRIER && King_Move_Black[i][j] == BARRIER && King_Move_White[i][j]==BARRIER)
			{                                            
				area[i][j] = 3;
			}
			else if ((King_Move_Black[i][j] != BARRIER || Queen_Move_Black[i][j] != BARRIER) && King_Move_White[i][j] == BARRIER && Queen_Move_White[i][j] == BARRIER)
			{
				area[i][j] = 2;
			}
			else if ((King_Move_White[i][j] != BARRIER || Queen_Move_White[i][j] != BARRIER) && King_Move_Black[i][j] == BARRIER && Queen_Move_Black[i][j] == BARRIER)
			{
				area[i][j] = -2;
			}
			else
			{
				area[i][j] = 0.5 * (areaValue(Queen_Move_Black[i][j]) + areaValue(King_Move_Black[i][j]) - areaValue(Queen_Move_White[i][j]) - areaValue(King_Move_White[i][j]) );
			}
		}
	}
}

void acacount() {
	unacheive = 0;
	countBlackBelong = 0;
	countBlackControl = 0;
	countWhiteBelong = 0;
	countWhiteControl = 0;
	countShare = 0;
	ac = 0;
	double ab = 0, aw = 0;
	for (int i = 1; i < 11; i++)
	{
		for (int j = 1; j < 11; j++)
		{
			if (area[i][j] == 3)
			{
				unacheive++;
			}
			else if (area[i][j] == 2) 
			{
				countBlackBelong++; countBlackControl++; ab += 2;
			}
			else if (area[i][j] == -2)
			{
				countWhiteBelong++; countWhiteControl++; aw -=2;
			}
			else if (area[i][j] > 0)
			{
				countBlackControl++; ab += area[i][j];
				countShare++;
			}
			else if (area[i][j] == 0)
			{
				countShare++;
			}
			else if (area[i][j] < 0)
			{
				countWhiteControl++; aw += area[i][j];
				countShare++;
			}
		}
	}
	ac = ab + aw;
}

////////////////KingMove///////////////////////
//搜索双方的国王走法
//即使用国王走法走到该格子所需的最短路程
//障碍或者不可达空格value = barrier ，此为value表明所需步数
void SearchKingMove()
{
	register int i, j; 

	for (i = 0; i < 12; i++)
	{
		for (j = 0; j < 12; j++)
		{
			King_Move_Black[i][j] = BARRIER;  //黑方的的KingMove棋盘初始化
			King_Move_White[i][j] = BARRIER;//白方的kingMove棋盘初始化
		}
	}
	for (i = 0; i < 12; i++)
	{
		for (j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == BLACKCHESS)//遍历棋盘找到黑棋，用KingmoveBlack棋盘存储KingMove走法，用1表示可以移动的位置
			{
				King_Move_Black[i][j] = 0;
				if (i > 0 && CurPosition[i-1][j] == EMPTY)//正左方
				{
					King_Move_Black[i-1][j] = 1;
				}
				if (i > 0 && j > 0 && CurPosition[i - 1][j - 1] == EMPTY)//左上方
				{
					King_Move_Black[i - 1][j - 1] = 1;
				}
				if (j > 0 && CurPosition[i][j-1] == EMPTY)//正上方
				{
					King_Move_Black[i][j-1] = 1;
				}
				if (j > 0 && i < 11 && CurPosition[i+1][j-1] == EMPTY)//右上方
				{
					King_Move_Black[i + 1][j -1] = 1;
				}
				if (i < 11 && CurPosition[i+1][j] == EMPTY)//正右方
				{
					King_Move_Black[i+1][j] = 1;
				}
				if (i < 11 && j < 11 && CurPosition[i + 1][j + 1] == EMPTY)//右下方
				{
					King_Move_Black[i +1 ][j + 1] = 1;
				}
				if (j < 11 && CurPosition[i][j+1] == EMPTY)//正下方
				{
					King_Move_Black[i][j +1] = 1;
				}
				if (i > 0 && j < 11 && CurPosition[i -1][j+1] == EMPTY)//左下方
				{
					King_Move_Black[i - 1][j + 1] = 1;
				}
			}
			if (CurPosition[i][j] == WHITECHESS)//遍历棋盘找到白棋，用KingmoveWhite棋盘存储KingMove走法
			{
				King_Move_White[i][j] = 0;
				if (i>0 && CurPosition[i-1][j] == EMPTY)//正左方
				{
					King_Move_White[i-1][j] = 1;
				}
				if (i>0 && j>0 && CurPosition[i - 1][j - 1] == EMPTY )//左上方
				{
					King_Move_White[i - 1][j - 1] = 1;
				}
				if (j>0 && CurPosition[i][j -1] == EMPTY)//正上方
				{
					King_Move_White[i][j-1] = 1;
				}
				if (i<11&& j>0 && CurPosition[i +1][j - 1] == EMPTY)//右上方
				{
					King_Move_White[i+1][j -1] = 1;
				}
				if (i<11 && CurPosition[i+1][j] == EMPTY)//正右方
				{
					King_Move_White[i][j + 1] = 1;
				}
				if (i<11 && j<11 &&CurPosition[i + 1][j + 1] == EMPTY)//右下方
				{
					King_Move_White[i + 1][j + 1] = 1;
				}
				if (j<11&&CurPosition[i][j+1] == EMPTY)//正下方
				{
					King_Move_White[i][j+1] = 1;
				}
				if (i>0 && j<11 && CurPosition[i - 1][j + 1] == EMPTY)//左下方
				{
					King_Move_White[i - 1][j + 1] = 1;
				}
			}
		}
	}
	for ( register int n = 1; n < 10; n++)//棋子在棋盘上通过KingMove走法最多是10步,十步以外视作不可达
	{
		for (i = 0; i < 12; i++)
		{
			for (j = 0; j < 12; j++)
			{
				if (King_Move_Black[i][j] == n)//标记黑棋使用king走法走到该空格所需的最短路径
				{
					if ( j>0 && CurPosition[i][j - 1] == EMPTY && King_Move_Black[i][j - 1] == BARRIER)//上
					{
						King_Move_Black[i][j - 1] = n + 1;
					}
					if (j>0 && i>0 && CurPosition[i - 1][j - 1] == EMPTY && King_Move_Black[i - 1][j - 1] == BARRIER)//左上
					{
						King_Move_Black[i - 1][j - 1] = n + 1;
					}
					if (i>0 && CurPosition[i - 1][j] == EMPTY && King_Move_Black[i - 1][j] == BARRIER)//左
					{
						King_Move_Black[i - 1][j] = n + 1;
					}
					if (i>0 && j<11 && CurPosition[i - 1][j + 1] == EMPTY && King_Move_Black[i - 1][j + 1] == BARRIER)//左下
					{
						King_Move_Black[i - 1][j + 1] = n + 1;
					}
					if (j<11 && CurPosition[i][j + 1] == EMPTY && King_Move_Black[i][j + 1] == BARRIER)//下
					{
						King_Move_Black[i][j + 1] = n + 1;
					}
					if (i<11 && j<11 && CurPosition[i + 1][j + 1] == EMPTY && King_Move_Black[i + 1][j + 1] == BARRIER)//右下
					{
						King_Move_Black[i + 1][j + 1] = n + 1;
					}
					if (i<11 && CurPosition[i + 1][j] == EMPTY && King_Move_Black[i + 1][j] == BARRIER)//右
					{
						King_Move_Black[i + 1][j] = n + 1;
					}
					if (i<11 && j>0 &&CurPosition[i + 1][j - 1] == EMPTY && King_Move_Black[i + 1][j - 1] == BARRIER)//右上
					{
						King_Move_Black[i + 1][j - 1] = n + 1;
					}
				}
				if (King_Move_White[i][j] == n)//标记白棋使用king走法走到该空格所需的最短路径
				{
					if (j>0 && CurPosition[i][j - 1] == EMPTY && King_Move_White[i][j - 1] == BARRIER)
					{
						King_Move_White[i][j - 1] = n + 1;
					}
					if (i>0 && j>0 && CurPosition[i - 1][j - 1] == EMPTY && King_Move_White[i - 1][j - 1] == BARRIER)
					{
						King_Move_White[i - 1][j - 1] = n + 1;
					}
					if (i>0 && CurPosition[i - 1][j] == EMPTY && King_Move_White[i - 1][j] == BARRIER)
					{
						King_Move_White[i - 1][j] = n + 1;
					}
					if (i>0 && j<11 && CurPosition[i - 1][j + 1] == EMPTY && King_Move_White[i - 1][j + 1] == BARRIER)
					{
						King_Move_White[i - 1][j + 1] = n + 1;
					}
					if (j<11 && CurPosition[i][j + 1] == EMPTY && King_Move_White[i][j + 1] == BARRIER)
					{
						King_Move_White[i][j + 1] = n + 1;
					}
					if (j<11 && i <11 && CurPosition[i + 1][j + 1] == EMPTY && King_Move_White[i + 1][j + 1] == BARRIER)
					{
						King_Move_White[i + 1][j + 1] = n + 1;
					}
					if (i<11 && CurPosition[i + 1][j] == EMPTY && King_Move_White[i + 1][j] == BARRIER)
					{
						King_Move_White[i + 1][j] = n + 1;
					}
					if (i<11 && j >0 && CurPosition[i + 1][j - 1] == EMPTY && King_Move_White[i + 1][j - 1] == BARRIER)
					{
						King_Move_White[i + 1][j - 1] = n + 1;
					}
				}
			}
		}
	}
}

///////////////////QueenMove////////////////////
//搜索双方的皇后走法
//即使用王后走法走到该格子的步数
void SearchQueenMove()
{
	 register int i, j, k, l;
	for (i = 0; i < 12; i++)
	{
		for (j = 0; j < 12; j++)
		{
			Queen_Move_Black[i][j] = BARRIER;//对queenmove棋盘初始化
			Queen_Move_White[i][j] = BARRIER;
		}
	}
	for (k = 0; k < 12; k++)
	{
		for (l = 0; l < 12; l++)
		{
			if (CurPosition[k][l] == BLACKCHESS)//黑棋的Queenmove
			{
				i = k;
				j = l;
				Queen_Move_Black[i][j] = 0;
				while (j>0 && CurPosition[i][j - 1] == EMPTY)//上
				{
					Queen_Move_Black[i][j - 1] = 1;
					j--;
				}
				i = k;
				j = l;
				while (i>0 && j>0 && CurPosition[i - 1][j - 1] == EMPTY)//左上
				{
					Queen_Move_Black[i - 1][j - 1] = 1;
					i--;
					j--;
				}
				i = k;
				j = l;
				while (i>0 && CurPosition[i - 1][j] == EMPTY)//左
				{
					Queen_Move_Black[i - 1][j] = 1;
					i--;
				}
				i = k;
				j = l;
				while (i >0 && j < 11 && CurPosition[i - 1][j + 1] == EMPTY)//左下
				{
					Queen_Move_Black[i - 1][j + 1] = 1;
					i--;
					j++;
				}
				i = k;
				j = l;
				while (j<11 && CurPosition[i][j + 1] == EMPTY)//下
				{
					Queen_Move_Black[i][j + 1] = 1;
					j++;
				}
				i = k;
				j = l;
				while (j<11 && i<11 && CurPosition[i + 1][j + 1] == EMPTY)//右下
				{
					Queen_Move_Black[i + 1][j + 1] = 1;
					i++;
					j++;
				}
				i = k;
				j = l;
				while (i<11 && CurPosition[i + 1][j] == EMPTY)//右
				{
					Queen_Move_Black[i + 1][j] = 1;
					i++;
				}
				i = k;
				j = l;
				while (i<11 && j >0 && CurPosition[i + 1][j - 1] == EMPTY)//右上
				{
					Queen_Move_Black[i + 1][j - 1] = 1;
					i++;
					j--;
				}
			}
			if (CurPosition[k][l] == WHITECHESS)//白棋的QueenMove
			{
				i = k;
				j = l;
				Queen_Move_White[i][j] = 0;
				while (j>0 && CurPosition[i][j-1] == EMPTY)//上
				{
					Queen_Move_White[i][j - 1] = 1;
					j--;
				}
				i = k;
				j = l;
				while (i>0 && j>0 && CurPosition[i -1][j-1] == EMPTY)//左上
				{
					Queen_Move_White[i - 1][j - 1] = 1;
					i--;
					j--;
				}
				i = k;
				j = l;
				while (i>0 && CurPosition[i - 1][j] == EMPTY)
				{
					Queen_Move_White[i - 1][j] = 1;
					i--;
				}
				i = k;
				j = l;
				while (i>0 && j<11 && CurPosition[i - 1][j + 1] == EMPTY)
				{
					Queen_Move_White[i - 1][j + 1] = 1;
					i--;
					j++;
				}
				i = k;
				j = l;
				while (j<11 && CurPosition[i][j + 1] == EMPTY)
				{
					Queen_Move_White[i][j + 1] = 1;
					j++;
				}
				i = k;
				j = l;
				while (i<11 && j <11 && CurPosition[i + 1][j + 1] == EMPTY)
				{
					Queen_Move_White[i + 1][j + 1] = 1;
					i++;
					j++;
				}
				i = k;
				j = l;
				while (i<11 && CurPosition[i + 1][j] == EMPTY)
				{
					Queen_Move_White[i + 1][j] = 1;
					i++;
				}
				i = k;
				j = l;
				while (i<11 && j>0 && CurPosition[i + 1][j - 1] == EMPTY)
				{
					Queen_Move_White[i + 1][j - 1] = 1;
					i++;
					j--;
				}
			}
		}
	}
	for (register int n = 1; n < 6; n++)
	{
		for (k = 0; k < 12; k++)
		{
			for (l = 0; l < 12; l++)
			{
				if (Queen_Move_Black[k][l] == n)
				{
					i = k;
					j = l;
					while (j>0 && CurPosition[i][j - 1] == EMPTY && Queen_Move_Black[i][j - 1] == BARRIER)//上
					{
						Queen_Move_Black[i][j - 1] = n + 1;
						j--;
					}
					i = k;
					j = l;
					while (i>0 && j>0 && CurPosition[i - 1][j - 1] == EMPTY && Queen_Move_Black[i - 1][j - 1] == BARRIER)//左上
					{
						Queen_Move_Black[i - 1][j - 1] = n + 1;
						i--;
						j--;
					}
					while (i>0 && CurPosition[i - 1][j] == EMPTY && Queen_Move_Black[i - 1][j] == BARRIER)//左
					{
						Queen_Move_Black[i - 1][j] = n + 1;
						i--;
					}
					i = k;
					j = l;
					while (i>0 && j <11 && CurPosition[i - 1][j + 1] == EMPTY && Queen_Move_Black[i - 1][j + 1] == BARRIER)//左下
					{
						Queen_Move_Black[i - 1][j + 1] = n + 1;
						i--;
						j++;
					}
					i = k;
					j = l;
					while (j< 11 && CurPosition[i][j + 1] == EMPTY && Queen_Move_Black[i][j + 1] == BARRIER)//下
					{
						Queen_Move_Black[i][j + 1] = n + 1;
						j++;
					}
					i = k;
					j = l;
					while (i<11 && j<11 && CurPosition[i + 1][j + 1] == EMPTY && Queen_Move_Black[i + 1][j + 1] == BARRIER)//右下
					{
						Queen_Move_Black[i + 1][j + 1] = n + 1;
						i++;
						j++;
					}
					i = k;
					j = l;
					while (i<11 && CurPosition[i + 1][j] == EMPTY && Queen_Move_Black[i + 1][j] == BARRIER)//右
					{
						Queen_Move_Black[i + 1][j] = n + 1;
						i++;
					}
					i = k;
					j = l;
					while (i<11 && j>0 && CurPosition[i + 1][j - 1] == EMPTY && Queen_Move_Black[i + 1][j - 1] == BARRIER)//右上
					{
						Queen_Move_Black[i = 1][j - 1] = n + 1;
						i++;
						j--;
					}
				}
				if (Queen_Move_White[k][l] == n)
				{
					i = k;
					j = l;
					while (j>0 && CurPosition[i][j - 1] == EMPTY && Queen_Move_White[i][j - 1] == BARRIER)//上
					{
						Queen_Move_White[i][j - 1] = n + 1;
						j--;
					}
					i = k;
					j = l;
					while (i>0 && j>0 && CurPosition[i - 1][j - 1] == EMPTY && Queen_Move_White[i - 1][j - 1] == BARRIER)//左上
					{
						Queen_Move_White[i - 1][j - 1] = n + 1;
						i--;
						j--;
					}
					while (i>0 && CurPosition[i - 1][j] == EMPTY && Queen_Move_White[i - 1][j] == BARRIER)//左
					{
						Queen_Move_White[i - 1][j] = n + 1;
						i--;
					}
					i = k;
					j = l;
					while (i>0 && j<11 && CurPosition[i - 1][j + 1] == EMPTY && Queen_Move_White[i - 1][j + 1] == BARRIER)//左下
					{
						Queen_Move_White[i - 1][j + 1] = n + 1;
						i--;
						j++;
					}
					i = k;
					j = l;
					while (j<11 && CurPosition[i][j + 1] == EMPTY && Queen_Move_White[i][j + 1] == BARRIER)//下
					{
						Queen_Move_White[i][j + 1] = n + 1;
						j++;
					}
					i = k;
					j = l;
					while (i<11 && j < 11 && CurPosition[i + 1][j + 1] == EMPTY && Queen_Move_White[i + 1][j + 1] == BARRIER)//右下
					{
						Queen_Move_White[i + 1][j + 1] = n + 1;
						i++;
						j++;
					}
					i = k;
					j = l;
					while (i<11 && CurPosition[i + 1][j] == EMPTY && Queen_Move_White[i + 1][j] == BARRIER)//右
					{
						Queen_Move_White[i + 1][j] = n + 1;
						i++;
					}
					i = k;
					j = l;
					while (i<11 && j>0 && CurPosition[i + 1][j - 1] == EMPTY && Queen_Move_White[i + 1][j - 1] == BARRIER)//右上
					{
						Queen_Move_White[i = 1][j - 1] = n + 1;
						i++;
						j--;
					}
				}
			}
		}
	}
}
/////计算评估t1////////
void tqaccount()
{
	tq = 0;
	register int i, j;

	for (i = 0; i < 12; i++)
	{
		for (j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == EMPTY)//扫描棋盘，通过queenmove对棋盘上的空格的控制权进行比较
			{
				if (Queen_Move_Black[i][j] == Queen_Move_White[i][j] && Queen_Move_Black[i][j] != BARRIER)//对该空格的控制权相等且双方都能到达
				{
					tq += 0.1;   //这时对该空格的控制权在于行棋方，该值在-1到1之间，代表行棋方的优势，可以进行调整。黑方先行
				}
				if (Queen_Move_White[i][j] < Queen_Move_Black[i][j])//白方到达该空格的步数更少
				{
					if (Queen_Move_White[i][j] == BARRIER) 
					{
						tq+= 1;     //给黑方加一分
					}
					if (Queen_Move_White[i][j] != BARRIER)
					{
						tq -= 1;
					}
				}
				if (Queen_Move_White[i][j] > Queen_Move_Black[i][j])    //黑方到达该空格的步数更少
				{
					if (Queen_Move_Black[i][j] == BARRIER)//黑方进不去
					{
						tq -= 1;  //给黑方减一分
					}
					if (Queen_Move_Black[i][j] != BARRIER)
					{
						tq += 1;
					}
				}
			}
		}
	}
}
/////计算评估t2////////
void tkaccount()//计算kingmove,与t1计算原理相似
{
	tk = 0;
	for (register int i = 0; i < 12; i++)
	{
		for (register int j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == EMPTY)
			{
				if (King_Move_Black[i][j] == King_Move_White[i][j] && King_Move_Black[i][j] != BARRIER)
				{
					tk = tk + 0.1;
				}
				if (King_Move_White[i][j] < King_Move_Black[i][j])//白方到达该空格步数更少
				{
					if (King_Move_White[i][j] == BARRIER)//排除白方kingmove十步无法到达情况
					{
						tk += 1;  //给黑方加一分
					}
					if (King_Move_White[i][j] != BARRIER)
					{
						tk -= 1;
					}
				}
				if (King_Move_Black[i][j] < King_Move_White[i][j])//黑方到达该空格的步数更少
				{
					if (King_Move_Black[i][j] == BARRIER)//黑方进不去
					{
						tk -= 1;  //黑方减一分
					}
					if (King_Move_Black[i][j] != BARRIER)
					{
						tk += 1;
					}
				}
			}
		}
	}
}
/////计算评估pq////////
void pqaccount()
{
	pq = 0;
	for (register int i = 0; i < 12; i++)
	{
		for (register int j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == EMPTY)
			{
				if (Queen_Move_Black[i][j] != BARRIER && Queen_Move_White[i][j] != BARRIER)
				{
					//根据公式进行计算
					pq = pq + pow((double)2, -(Queen_Move_Black[i][j])) - pow((double)2, -(Queen_Move_White[i][j]));
				}
				if (Queen_Move_Black[i][j] != BARRIER && Queen_Move_White[i][j] == BARRIER)
				{
					pq = pq + pow((double)2, -(Queen_Move_Black[i][j]));
				}
				if (Queen_Move_Black[i][j] == BARRIER && Queen_Move_White[i][j] != BARRIER)
				{
					pq = pq - pow((double)2, -(Queen_Move_White[i][j]));
				}
			}
		}
	}
	pq = pq * 2;
}
/////计算评估pk////////
void pkaccount()
{
	pk = 0;
	double d = 0;
	for (register int i = 0; i < 12; i++)
	{
		for (register int j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == EMPTY)
			{
				if (King_Move_Black[i][j] != BARRIER && King_Move_White[i][j] != BARRIER)
				{
					d = King_Move_White[i][j] - King_Move_Black[i][j];
					//根据公式进行计算
					pk = pk + MIN(1.0, (double)MAX(-1.0, d / 6.0));
				}
				if (King_Move_Black[i][j] != BARRIER && King_Move_White[i][j] == BARRIER)
				{
					pk = pk + 1;
				}
				if (King_Move_Black[i][j] == BARRIER && King_Move_White[i][j] != BARRIER)
				{
					pk = pk - 1;
				}
			}
		}
	}
}

///////计算每个空格与其相邻的空格/////
void MobilitySearch()
{
	int i, j;
	for (i = 0; i < 12; i++)//初始化棋盘
	{
		for (j = 0; j < 12; j++)
		{
			Mobility[i][j] = BARRIER;
		}
	}
	for (i = 0; i < 12; i++)
	{
		for (j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == EMPTY)
			{
				Mobility[i][j] = 0;
				if (j>0 && CurPosition[i][j - 1] == EMPTY)
					Mobility[i][j] += 1;
				if (j>0 && i>0 && CurPosition[i - 1][j - 1] == EMPTY)
					Mobility[i][j] += 1;
				if (i>0 && CurPosition[i - 1][j] == EMPTY)
					Mobility[i][j] += 1;
				if (i>0 && j <11 && CurPosition[i - 1][j + 1] == EMPTY)
					Mobility[i][j] += 1;
				if (j<11 && CurPosition[i][j + 1] == EMPTY)
					Mobility[i][j] += 1;
				if (i<11 && j<11 && CurPosition[i + 1][j + 1] == EMPTY)
					Mobility[i][j] += 1;
				if (i<11 && CurPosition[i + 1][j] == EMPTY)
					Mobility[i][j] += 1;
				if (i<11 && j>0 && CurPosition[i + 1][j - 1] == EMPTY)
					Mobility[i][j] += 1;
			}
		}
	}
}
//////计算每个棋子的灵活度//////
void mbaccount()
{
	mb = 0;
	int k, l, m, i, j;
	int n = 0;
	int h = 0;
	for (int i = 0; i < 4; i++)
	{
		mBlack[i] = 0; mWhite[i] = 0;
	}
	for (i = 0; i < 12; i++)
	{
		for (j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == BLACKCHESS)
			{
				//将横纵坐标付给k,l;
				k = i;
				l = j;
				m = 1;
				while (l>0 && CurPosition[k][l - 1] == EMPTY && Queen_Move_Black[k][l - 1] != BARRIER)
				{
					mBlack[n] = mBlack[n] +double( Mobility[k][l - 1]) / m;
					l--;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (l>0 && k>0 && CurPosition[k - 1][l - 1] == EMPTY && Queen_Move_Black[k - 1][l - 1] != BARRIER)
				{
					mBlack[n] = mBlack[n] + double(Mobility[k - 1][l - 1]) / m;
					k--;
					l--;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k>0 && CurPosition[k - 1][l] == EMPTY && Queen_Move_Black[k - 1][l] != BARRIER)
				{
					mBlack[n] = mBlack[n] +double( Mobility[k - 1][l]) / m;
					k--;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k>0 && l<11 && CurPosition[k - 1][l + 1] == EMPTY && Queen_Move_Black[k - 1][l + 1] != BARRIER)
				{
					mBlack[n] = mBlack[n] +double( Mobility[k - 1][l + 1] ) / m;
					k--;
					l++;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (l<11 && CurPosition[k][l + 1] == EMPTY && Queen_Move_Black[k][l + 1] != BARRIER)
				{
					mBlack[n] = mBlack[n] +double(Mobility[k][l + 1]) / m;
					l++;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k<11 && l<11 && CurPosition[k + 1][l + 1] == EMPTY && Queen_Move_Black[k + 1][l + 1] != BARRIER)
				{
					mBlack[n] = mBlack[n] + double(Mobility[k + 1][l + 1]) / m;
					k++;
					l++;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k<11 && CurPosition[k + 1][l] == EMPTY && Queen_Move_Black[k + 1][l] != BARRIER)
				{
					mBlack[n] = mBlack[n] +double(Mobility[k + 1][l]) / m;
					k++;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k<11 && l>0 && CurPosition[k + 1][l - 1] == EMPTY && Queen_Move_Black[k + 1][l - 1] != BARRIER)
				{
					mBlack[n] = mBlack[n] + double(Mobility[k + 1][l - 1]) / m;
					k++;
					l--;
					m = m + 1;
				}
				n++;
			}
			if (CurPosition[i][j] == WHITECHESS)//找到白棋
			{
				k = i;
				l = j;
				m = 1;
				while (l>0 && CurPosition[k][l - 1] == EMPTY && Queen_Move_White[k][l - 1] != BARRIER)
				{
					mWhite[h] = mWhite[h] + double(Mobility[k][l - 1]) / m;
					l--;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (l>0 && k>0 && CurPosition[k - 1][l - 1] == EMPTY && Queen_Move_White[k - 1][l - 1] != BARRIER)
				{
					mWhite[h] = mWhite[h] + double(Mobility[k - 1][l - 1]) / m;
					k--;
					l--;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k>0 && CurPosition[k - 1][l] == EMPTY && Queen_Move_White[k - 1][l] != BARRIER)
				{
					mWhite[h] = mWhite[h] + double(Mobility[k - 1][l]) / m;
					k--;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k>0 && l<11 && CurPosition[k - 1][l + 1] == EMPTY && Queen_Move_White[k - 1][l + 1] != BARRIER)
				{
					mWhite[h] = mWhite[h] + double(Mobility[k - 1][l + 1]) / m;
					k--;
					l++;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (l<11 && CurPosition[k][l + 1] == EMPTY && Queen_Move_White[k][l + 1] != BARRIER)
				{
					mWhite[h] = mWhite[h] + double(Mobility[k][l + 1]) / m;
					l++;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (l<11 && k<11 && CurPosition[k + 1][l + 1] == EMPTY && Queen_Move_White[k + 1][l + 1] != BARRIER)
				{
					mWhite[h] = mWhite[h] + double(Mobility[k + 1][l + 1]) / m;
					k++;
					l++;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k<11 && CurPosition[k + 1][l] == EMPTY && Queen_Move_White[k + 1][l] != BARRIER)
				{
					mWhite[h] = mWhite[h] + double(Mobility[k + 1][l]) / m;
					k++;
					m = m + 1;
				}
				k = i;
				l = j;
				m = 1;
				while (k<11 && l>0 && CurPosition[k + 1][l - 1] == EMPTY && Queen_Move_White[k + 1][l - 1] != BARRIER)
				{
					mWhite[h] = mWhite[h] + double(Mobility[k + 1][l - 1]) / m;
					k++;
					l--;
					m = m + 1;
				}
				h++;
			}
		}
	}
	double mobilityOfBlack = 0, mobilityOfWhite = 0;
	for (int i = 0; i < 4; i++)
	{
		mobilityOfBlack += mBlack[i];
		mobilityOfWhite += mWhite[i];
	}
	mb = mobilityOfBlack - mobilityOfWhite;
}
//////计算W参数//////
//
void waccount()
{
	w = 0;
	register int i, j;
	for ( i = 0; i < 12; i++)
	{
		for ( j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == EMPTY)
			{
				if (Queen_Move_Black[i][j] != BARRIER && Queen_Move_White[i][j] != BARRIER)
				{
					//根据公式进行计算
					w = w + pow(2, -(fabs((double)(Queen_Move_Black[i][j] - Queen_Move_White[i][j]))));
				}
			}
		}
	}
}
/////计算S参数///////
void saccount()
{
	s = 0;
	int M1, M2, N1, N2, i, j;
	M1 = M2 = N1 = N2 = 0;
	for (i = 0; i < 12; i++)
	{
		for (j = 0; j < 12; j++)
		{
			if (CurPosition[i][j] == EMPTY)
			{
				if (Queen_Move_Black[i][j] < Queen_Move_White[i][j])
				{
					if (Queen_Move_Black[i][j] == BARRIER)
					{
						M2++;
						N2 += Mobility[i][j];
					}
					else
					{
						M1++;
						N1 += Mobility[i][j];
					}
				}
				if (Queen_Move_Black[i][j] > Queen_Move_White[i][j])
				{
					if (Queen_Move_White[i][j] == BARRIER)
					{
						M1++;
						N1 += Mobility[i][j];
					}
					else
					{
						M2++;
						N2 += Mobility[i][j];
					}
				}
			}
		}
	}
	double s1 = M2 - M1;
	double s2 = N1 - N2;
	s = s1 / 1000 + s2 / 10000;
}
