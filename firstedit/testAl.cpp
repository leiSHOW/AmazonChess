#include"testAI.h"

bool CanMoveOrShoot(int plate[10][10],SPosition posFrom, SPosition posTo)
{
	int fromX = posFrom.x;
	int fromY = posFrom.y;
	int toX= posTo.x;
	int toY = posTo.y;
	int k;

	if (plate[toX][toY] != EMPTY) return false;
	else if (fromX == toX && toY == fromY) return false;//原地动棋
	else if (fromX == toX) k = 0;//在垂直方向上
	else if (fromY == toY) k = 1;//在水平方向上
	else if (toX - fromX == toY - fromY) k = 2;//在左上右下斜线上
	else if (fromX - toX == toY - fromY) k = 3;//在左下右上斜线上
	else return false;
	switch (k)
	{
	case 0:///////////////////////////////////////////////////////垂直方向
		if (toY> fromY)//下
			for (int i = fromY + 1; i < toY; i++)
				if (plate[fromX][i] != EMPTY)	return false;
		if (toY < fromY)//上
			for (int i = fromY - 1; i >  toY; i--)
				if (plate[fromX][i] != EMPTY)	return false;
		return true;
	case 1:////////////////////////////////////////////////////水平方向
		if (toX > fromX)//右
			for (int i = fromX + 1; i < toX; i++)
				if (plate[i][fromY] != EMPTY)	return false;
		if (toX < fromX)//左
			for (int i = fromX - 1;  i > toX; i--)
				if (plate[i][fromY] != EMPTY)	return false;
		return true;
	case 2://////////////////////////////////////////////////左上右下斜线
		if (toX < fromX)//左上
			for (int i = fromX - 1, j = fromY -1; i > toX && j > toY ; i--,j--)
				if (plate[i][j] != EMPTY)	return false;
		if (toX > fromX)//右下
			for (int i = fromX + 1, j = fromY + 1; i < toX && j < toY; i++,j++)
				if (plate[i][j] != EMPTY)	return false;
		return true;
	case 3://////////////////////////////////////////////////左下右上斜线
		if (toY > fromY)//左下
			for (int i = fromX - 1,j = fromY +1; i > toX && j < toY; i--,j++)
				if (plate[i][j] != EMPTY)	return false;
		if (toY < fromY)//右上
			for (int i = fromX + 1, j = fromY -1 ; i < toX && j > toY; i++,j--)
				if (plate[i][j] != EMPTY)	return false;
		return true;
	}
	return true;
}


void AICompute(
	int Board[10][10],			//棋盘数据
	int computerSide,       //是否是作为玩家1进行计算，否则作为玩家2进行计算
	Step& temp_step)			
	{
		
		SPosition  outPosSelected;	//选择输出着子
		SPosition  outPosMoveTo;//选择走子位置
		SPosition  outPosShootAt;	//选择放置障碍位置

		//随机选择一个棋子
		if (computerSide == BLACK)
		{
			while (true)
			{
				outPosSelected.x = rand() % 10;
				outPosSelected.y = rand() % 10;
				if (Board[outPosSelected.x][outPosSelected.y] == BLACK) {
					break;
				}
			}
		}
		else {
			while (true)
			{
				outPosSelected.x = rand() % 10;
				outPosSelected.y = rand() % 10;
				if (Board[outPosSelected.x][outPosSelected.y] == WHITE) {
					break;
				}
			}
		}
		
		//随机走子位置
		while (1)
		{
			//outPosMoveTo.x = rand() % 10;
			//outPosMoveTo.y = rand() % 10;
			for (int i = 0; i < 10; i++) {
				for (int j = 0; j < 10; j++) {
					outPosMoveTo.x = i;
					outPosMoveTo.y = j;
					if (CanMoveOrShoot(Board, outPosSelected, outPosMoveTo) && outPosMoveTo.x != outPosSelected.x && outPosMoveTo.y != outPosSelected.y) {
						goto SHOOT;
					}
				}
			}
		}

		//随机放箭
	SHOOT:
		while (1){
			//outPosShootAt.x = rand() % 10;
			//outPosShootAt.y = rand() % 10;
			for (int i = 0; i < 10; i++) {
				for (int j = 0; j < 10; j++) {
					outPosShootAt.x = i;
					outPosShootAt.y = j;
					if (CanMoveOrShoot(Board, outPosMoveTo, outPosShootAt) && outPosShootAt.x != outPosMoveTo.x && outPosMoveTo.y != outPosShootAt.y)
					{
						goto END;
					}
				}
			}
				
		}
END:
		temp_step.start = outPosSelected;
		temp_step.end = outPosMoveTo;
		temp_step.bar = outPosShootAt;
		//printf("move %c%c%c%c%c%c\n", temp_step.start.x + 'A', temp_step.start.y + 'A', temp_step.end.x + 'A', temp_step.end.y + 'A', temp_step.bar.x + 'A', temp_step.bar.y + 'A');

		return;
}

void printBoard(int Board[10][10]) {
		for (int i = 0; i < 10; i++) {
			for (int j = 0; j < 10; j++) {
				cout << Board[j][i];
			}
			cout << '\n';
		}		
	}
