// evaluationfunction.cpp: implementation of the evaluationfunction class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "YaMaXun.h"
#include "evaluationfunction.h"
#include<math.h> 

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// evaluationfunction

extern int first;

evaluationfunction::evaluationfunction()
{
}//构造

evaluationfunction::~evaluationfunction()
{
}//析构


int dx[] = { -1,0,1,-1,1,-1,0,1 };//8个
int dy[] = { 1,1,1,0,0,-1,-1,-1 };//8个

//此结构体是用于记录位置信息的结构
struct coordinate
{
	int x, y;
	int num;
	coordinate() {}//缺省构造
	coordinate(int a, int b, int c) :x(a), y(b), num(c) {}//三参数构造
}coor, tmp, q[110];
/*
coor：永远用于记录当前棋子的位置信息，包括应该走多少个格点才能到某位置（即num）
tmp：用于获取棋子位置信息，然后进行移动操作
q[]：记录每一次获取到的相应棋子的位置信息，此处有110个次记录空间，意味着一次性只能搜索110次
*/



void evaluationfunction::kingmovesearch()//国王方到某点最少需经过几个格点
{
	int i, j, k, l, u, v;
	//将棋子和障碍均先初始化为0
	for (i = 1; i < 11; ++i)
	{
		for (j = 1; j < 11; ++j)
		{
			kingmovewhite[i][j] = 0;
			kingmoveblack[i][j] = 0;
		}
	}
//放置国王棋子步骤一：寻找国王棋子的位置坐标并记录到coordinate类元素数组q[]中
	k = l = 0;
	for (i = 1; i < 11; ++i)
	{
		for (j = 1; j < 11; ++j)
		{
			if (curposition[i][j] == 2)//curposition[][]是在Searchengine中被确定对应值的（代表 查找**自身棋子**的所有位置并依次入队）
			{
				coor.x = i;
				coor.y = j;
				coor.num = 0;
				q[k++] = coor;//q[k++] = （此次查找中curposition[][]==2的coor）
			}
		}
	}
//放置国王棋子步骤二：(有点像生成树，通过从最初的棋子位置延申模拟到最终把整个棋盘上所有的棋都赋了步数的权值)
	while (k != l)//直到找不到满足条件的走棋位置（k就不再增加了，此时就跳出循环） 迭代，只要满足条件的棋子信息coor都又入队到q[]中
	{
		tmp = q[l++];//使用步骤一中记录下来的位置信息（将步骤一记录下来的位置信息赋给tmp），k先+，l也跟着+，始终同步
		//模拟走棋情况【依次模拟8个方向：左上、上、右上、左、右、左下、下、右下】
		for (i = 0; i < 8; i++)
		{
			u = tmp.x + dx[i];//u记录x方向的移动后的位置
			v = tmp.y + dy[i];//v记录y方向的移动后的位置
			if (u > 0 && u < 11 && v>0 && v < 11 && kingmovewhite[u][v] == 0 && curposition[u][v] == 0)//且查看模拟走棋后的位置是否合乎规则【即不冲突】（等于0有什么含义？）
			{
				coor.x = u;//记录移动后的棋子的x位置
				coor.y = v;//记录移动后的棋子的y位置
				coor.num = tmp.num + 1;//设置移动后棋子的num为 “最开始模拟前棋子的位置到棋子目前位置的步数num  +1（num代表走到目前模拟的位置的格数）
				q[k++] = coor;//移动过后的棋子纳入到队列中，并重复上述过程
				kingmovewhite[u][v] = coor.num;//设置移动后的棋子在此位置的评估值（宏观上来讲指的是：从最初的棋子位置到符合规则的每个位置至少需要走多少格点）
			}
		}
	}
//放置国王障碍步骤一
	k = l = 0;
	for (i = 1; i < 11; ++i)
	{
		for (j = 1; j < 11; ++j)
		{
			if (curposition[i][j] == 3)//查找**敌方棋子**的所有位置并依次入队
			{
				coor.x = i;
				coor.y = j;
				coor.num = 0;
				q[k++] = coor;
			}
		}
	}
//放置国王障碍步骤二
	while (l != k)
	{
		tmp = q[l++];
		for (i = 0; i < 8; i++)
		{
			u = tmp.x + dx[i];
			v = tmp.y + dy[i];
			if (u > 0 && u < 11 && v>0 && v < 11 && kingmoveblack[u][v] == 0 && curposition[u][v] == 0)
			{
				coor.x = u;
				coor.y = v;
				coor.num = tmp.num + 1;
				q[k++] = coor;
				kingmoveblack[u][v] = coor.num;
			}
		}
	}
}



//将当前棋盘赋值给curposition[][]
void evaluationfunction::copy(BYTE position[][12])
{
	for (int i = 0; i < 12; ++i)
	{
		for (int j = 0; j < 12; ++j)
		{
			curposition[i][j] = position[i][j];
		}
	}
}

void evaluationfunction::queenmovesearch()//王后方到某点最少需经过几个格点
{
	int i, j, k, l, u, v;
	//将王后方的棋子和障碍均设为0
	for (i = 1; i < 11; ++i)
	{
		for (j = 1; j < 11; ++j)
		{
			queenmovewhite[i][j] = 0;
			queenmoveblack[i][j] = 0;
		}
	}
//设置王后方棋子步骤一：寻找并记录王后方棋子位置
	k = l = 0;
	for (i = 1; i < 11; ++i)
	{
		for (j = 1; j < 11; ++j)
		{
			if (curposition[i][j] == 2)//代表 查找**自身棋子**的所有位置并依次入队
			{
				coor.x = i;
				coor.y = j;
				coor.num = 0;
				q[k++] = coor;//记录了很多个王后方棋子的位置信息到q[]数组里（入队）
			}
		}
	}
//设置王后方棋子布局步骤二：
	while (k != l)
	{
		tmp = q[l++];//出队，依次将之前记录到q[]中的棋子信息赋值给tmp，故tmp起到的是作为棋子信息的载体的作用
		for (i = 0; i < 8; ++i)//模拟走棋
		{
			u = tmp.x + dx[i];
			v = tmp.y + dy[i];
			while (u > 0 && u < 11 && v>0 && v < 11 && curposition[u][v] == 0)
			{
				if (queenmovewhite[u][v] == 0)
				{
					coor.x = u;
					coor.y = v;
					coor.num = tmp.num + 1;
					q[k++] = coor;
					queenmovewhite[u][v] = coor.num;
				}
				u += dx[i];
				v += dy[i];
			}
		}
	}
//设置王后方障碍步骤一
	k = l = 0;
	for (i = 1; i < 11; ++i)
	{
		for (j = 1; j < 11; ++j)
		{
			if (curposition[i][j] == 3)//查找**敌方棋子**的所有位置并依次入队
			{
				coor.x = i;
				coor.y = j;
				coor.num = 0;
				q[k++] = coor;
			}
		}
	}
//设置王后方障碍步骤二
	while (l != k)
	{
		tmp = q[l++];
		for (i = 0; i < 8; i++)
		{
			u = tmp.x + dx[i];
			v = tmp.y + dy[i];
			while (u > 0 && u< 11 && v>0 && v< 11 && curposition[u][v] == 0)
			{
				if (queenmoveblack[u][v] == 0)
				{
					coor.x = u;
					coor.y = v;
					coor.num = tmp.num + 1;
					q[k++] = coor;
					queenmoveblack[u][v] = coor.num;
				}
				u += dx[i];
				v += dy[i];
			}
		}
	}
}

void evaluationfunction::mobilitysearch()
{
	//初始化mobility[][]
	for (int i = 0; i<12; i++)
	{
		for (int j = 0; j<12; j++)
		{
			mobility[i][j] = 0;
		}
	}

//根据实时棋子的位置设置mobility[][]数组
	for (int i = 0; i<12; i++)
	{
		for (int j = 0; j<12; j++)
		{
			if (curposition[i][j] == 0)
			{
                //
				if (curposition[i - 1][j - 1] == 0)
				{
					mobility[i][j] = mobility[i][j] + 1;
				}
				if (curposition[i - 1][j] == 0)
				{
					mobility[i][j] = mobility[i][j] + 1;
				}
				if (curposition[i - 1][j + 1] == 0)
				{
					mobility[i][j] = mobility[i][j] + 1;
				}
				if (curposition[i][j - 1] == 0)
				{
					mobility[i][j] = mobility[i][j] + 1;
				}
				if (curposition[i][j + 1] == 0)
				{
					mobility[i][j] = mobility[i][j] + 1;
				}
				if (curposition[i + 1][j - 1] == 0)
				{
					mobility[i][j] = mobility[i][j] + 1;
				}
				if (curposition[i + 1][j] == 0)
				{
					mobility[i][j] = mobility[i][j] + 1;
				}
				if (curposition[i + 1][j + 1] == 0)
				{
					mobility[i][j] = mobility[i][j] + 1;
				}
			}
		}

	}
}

void evaluationfunction::t1account()//皇后方走法的领地数量
{
	t1 = 0;
	for (int i = 0; i<12; i++)
	{
		for (int j = 0; j<12; j++)
		{
			if (curposition[i][j] == 0)//该位置为空位置时
			{
				if (queenmovewhite[i][j] == queenmoveblack[i][j] != 0)
				{
					t1 = t1 + 0.1;
				}//k=0.1，可修改参数

				if (queenmovewhite[i][j] < queenmoveblack[i][j])
				{
					if (queenmovewhite[i][j] == 0)
					{
						t1 = t1 - 1;
					}
					if (queenmovewhite[i][j] != 0)
					{
						t1 = t1 + 1;
					}

				}
				
				if (queenmovewhite[i][j] > queenmoveblack[i][j])
				{
					if (queenmoveblack[i][j] == 0)
					{
						t1 = t1 + 1;
					}
					if (queenmoveblack[i][j] != 0)
					{
						t1 = t1 - 1;
					}
				}

			}



		}
	}


}

void evaluationfunction::t2account()//国王方走法的领地数量
{
	t2 = 0;
	for (int i = 0; i<12; i++)
	{
		for (int j = 0; j<12; j++)
		{
			if (curposition[i][j] == 0)
			{
				if (kingmovewhite[i][j] == kingmoveblack[i][j] != 0)
				{
					t2 = t2 + 0.1;
				}

				if (kingmovewhite[i][j]<kingmoveblack[i][j])
				{
					if (kingmovewhite[i][j] == 0)
					{
						t2 = t2 - 1;
					}
					if (kingmovewhite[i][j] != 0)
					{
						t2 = t2 + 1;
					}

				}
				if (kingmovewhite[i][j]>kingmoveblack[i][j])
				{
					if (kingmoveblack[i][j] == 0)
					{
						t2 = t2 + 1;
					}
					if (kingmoveblack[i][j] != 0)
					{
						t2 = t2 - 1;
					}
				}

			}



		}
	}
}

void evaluationfunction::c1account()//皇后方走法的地理位置优劣
{
	c1 = 0;
	for (int i = 0; i<12; i++)
	{
		for (int j = 0; j<12; j++)
		{
			if (curposition[i][j] == 0)
			{
				if (queenmovewhite[i][j] != 0 && queenmoveblack[i][j] != 0)
				{
					c1 = c1 + pow(2, -(queenmovewhite[i][j])) - pow(2, -(queenmoveblack[i][j]));
				}
				if (queenmovewhite[i][j] == 0 && queenmoveblack[i][j] != 0)
				{
					c1 = c1 - pow(2, -(queenmoveblack[i][j]));
				}
				if (queenmovewhite[i][j] != 0 && queenmoveblack[i][j] == 0)
				{
					c1 = c1 + pow(2, -(queenmovewhite[i][j]));
				}

			}
		}
	}
	c1 = c1 * 2;

}

void evaluationfunction::c2account()//国王方走法的地理位置优劣
{
	c2 = 0;
	double a;
	for (int i = 0; i<12; i++)
	{
		for (int j = 0; j<12; j++)
		{
			if (curposition[i][j] == 0)
			{
				if (kingmovewhite[i][j] != 0 && kingmoveblack[i][j] != 0)
				{
					a = (kingmoveblack[i][j] - kingmovewhite[i][j]);
					c2 = c2 + min(1, (double)max(-1, a / 6));
				}
				if (kingmovewhite[i][j] == 0 && kingmoveblack[i][j] != 0)
				{
					c2 = c2 - 1;
				}
				if (kingmovewhite[i][j] != 0 && kingmoveblack[i][j] == 0)
				{
					c2 = c2 + 1;
				}
			}
		}
	}


}

void evaluationfunction::waccount()
{
	w = 0;
	for (int i = 0; i<12; i++)
	{
		for (int j = 0; j<12; j++)
		{
			if (curposition[i][j] == 0)
			{
				if (queenmovewhite[i][j] != 0 && queenmoveblack[i][j] != 0)
				{
					w = w + pow(2, -(fabs(queenmovewhite[i][j] - queenmoveblack[i][j])));
				}
			}
		}
	}

}

void evaluationfunction::aaccount()
{
	int k, l, m;
	int n = 0;
	int h = 0;
	awhite[0] = awhite[1] = awhite[2] = awhite[3] = ablack[0] = ablack[1] = ablack[2] = ablack[3] = 0;


	for (int i = 0; i<12; i++)
	{
		for (int j = 0; j<12; j++)
		{
			if (curposition[i][j] == 2)//该位置为棋子时【在保证8个方向的位置均为空且均可达的情况下，依次确定四个白方棋子的权值】
			{
				k = i; l = j; m = 1;
				while (curposition[k - 1][l - 1] == 0 && queenmoveblack[k - 1][l - 1] != 0)//保证了走棋的规范性：【k-1】【l-1】是可达的
				{
					awhite[n] = awhite[n] + mobility[k - 1][l - 1] / m; k--; l--; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k - 1][l] == 0 && queenmoveblack[k - 1][l] != 0)
				{
					awhite[n] = awhite[n] + mobility[k - 1][l] / m; k--; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k - 1][l + 1] == 0 && queenmoveblack[k - 1][l + 1] != 0)
				{
					awhite[n] = awhite[n] + mobility[k - 1][l + 1] / m; k--; l++; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k][l - 1] == 0 && queenmoveblack[k][l - 1] != 0)
				{
					awhite[n] = awhite[n] + mobility[k][l - 1] / m; l--; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k][l + 1] == 0 && queenmoveblack[k][l + 1] != 0)
				{
					awhite[n] = awhite[n] + mobility[k][l + 1] / m; l++; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k + 1][l - 1] == 0 && queenmoveblack[k + 1][l - 1] != 0)
				{
					awhite[n] = awhite[n] + mobility[k + 1][l - 1] / m; k++; l--; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k + 1][l] == 0 && queenmoveblack[k + 1][l] != 0)
				{
					awhite[n] = awhite[n] + mobility[k + 1][l] / m; k++; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k + 1][l + 1] == 0 && queenmoveblack[k + 1][l + 1] != 0)
				{
					awhite[n] = awhite[n] + mobility[k + 1][l + 1] / m; k++; l++; m = m * 2;
				}
				n++;
			}

			if (curposition[i][j] == 3)//该位置为黑棋时【在保证8个方向的位置均为空且均可达的情况下，依次确定四个黑方棋子的权值】
			{
				k = i; l = j; m = 1;
				while (curposition[k - 1][l - 1] == 0 && queenmovewhite[k - 1][l - 1] != 0)
				{
					ablack[h] = ablack[h] + mobility[k - 1][l - 1] / m; k--; l--; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k - 1][l] == 0 && queenmovewhite[k - 1][l] != 0)
				{
					ablack[h] = ablack[h] + mobility[k - 1][l] / m; k--; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k - 1][l + 1] == 0 && queenmovewhite[k - 1][l + 1] != 0)
				{
					ablack[h] = ablack[h] + mobility[k - 1][l + 1] / m; k--; l++; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k][l - 1] == 0 && queenmovewhite[k][l - 1] != 0)
				{
					ablack[h] = ablack[h] + mobility[k][l - 1] / m; l--; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k][l + 1] == 0 && queenmovewhite[k][l + 1] != 0)
				{
					ablack[h] = ablack[h] + mobility[k][l + 1] / m; l++; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k + 1][l - 1] == 0 && queenmovewhite[k + 1][l - 1] != 0)
				{
					ablack[h] = ablack[h] + mobility[k + 1][l - 1] / m; k++; l--; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k + 1][l] == 0 && queenmovewhite[k + 1][l] != 0)
				{
					ablack[h] = ablack[h] + mobility[k + 1][l] / m; k++; m = m * 2;
				}

				k = i; l = j; m = 1;
				while (curposition[k + 1][l + 1] == 0 && queenmovewhite[k + 1][l + 1] != 0)
				{
					ablack[h] = ablack[h] + mobility[k + 1][l + 1] / m; k++; l++; m = m * 2;
				}
				h++;
			}
		}
	}
}

int ec = 0;

/*评估value的主要函数（通过调用上述函数）
传入参数：position[][]代表棋盘信息， side代表放置棋子还是放置障碍/敌方棋子（white为棋子，black为障碍/敌方棋子）
*/
double evaluationfunction::evaluation(BYTE position[][12], int side)
{
	ec++;
	double value;//评估值

	copy(position);
	nside = side;

	kingmovesearch();//找king到棋盘上每一个位置的步数（棋子、障碍）
	queenmovesearch();//找queen到棋盘上每一个位置的步数（棋子、障碍）
	mobilitysearch();//找在当前位置可走的方向数
	t1account();//queen走法的领地数量
	t2account();//king走法的领地数量
	c1account();//queen走法的地理位置优劣
	c2account();//king走法的地理位置优劣
	aaccount();//对每个棋子进行评估
	double a, b, c, d, e;//参数
	double ma1,ma2;

	for(int i=0;i<4;i++)
	{
		ma1+=awhite[i];
	}
	for(int i=0;i<4;i++)
	{
		ma2+=ablack[i];
	}
	ma = ma1 - ma2;

	if(ec < 17)
	{
		a = 2 * (32 + 2.0 * ec /2);
		b = 1 * (32 - 1.8 * ec /2);
		c = 1 * (32 - 1.8 * ec /2);
		d = 2 * (32 - 2.0 * ec /2);
		e = 0.5 * (32 - 1.8 * ec /2);
	}
	else
	{
		a = 5;
		b = c = d = e = 0;
	}


	value = a*t1 + b*t2 + c*c1 + d*c2 + e*ma;    

	if (side == 0)
		return value;
	else
		return -value;
}

