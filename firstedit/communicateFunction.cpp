#define _CRT_SECURE_NO_WARNINGS 
#include"communicateFunction.h"

int Amazon()
{
	int Board[10][10];//棋盘结构
	Step step;//临时步结构
	char message[256];//通信消息缓冲
	int computerSide = 0;//己方执棋颜色
	int start = 0;//对局开始标记
	int count = 0;//计算回合数;

	//初始化代码

	//程序主循环
	while (1)
	{
		fflush(stdout);

		//获取平台消息
		scanf("%s", message);

		//分析命令
		if (strcmp(message, "move") == 0)//行棋
		{
			scanf("%s", message);//获取对手行棋着法
			fflush(stdin);

			step.start.x = message[0] - 'A';
			step.start.y = message[1] - 'A';
			step.end.x = message[2] - 'A';
			step.end.y = message[3] - 'A';
			step.bar.x = message[4] - 'A';
			step.bar.y = message[5] - 'A';

			//处理对手行棋
			Board[step.start.x][step.start.y] = EMPTY;
			Board[step.end.x][step.end.y] = computerSide ^ 1;
			Board[step.bar.x][step.bar.y] = BAR;

			//printBoard(Board);

			//将对手行棋保存到棋谱
			if (computerSide == BLACK){
				//将后手保存到棋谱
				//...

				//更新回合数
				count++;
			}
			else {
				//将先手保存到棋谱
				//...

			}

			//生成着法，并保存在step结构中
			//printf("AI 正在处理");
			AICompute(Board,computerSide,step);
			//printf("AI 处理完毕");

			//处理己方行棋
			Board[step.start.x][step.start.y] = EMPTY;
			Board[step.end.x][step.end.y] = computerSide;
			Board[step.bar.x][step.bar.y] = BAR;

			//输出着法
			printf("move %c%c%c%c%c%c\n", step.start.x + 'A', step.start.y + 'A', step.end.x + 'A', step.end.y + 'A', step.bar.x + 'A', step.bar.y + 'A');
			fflush(stdout);

			//printBoard(Board);

			//将己方行棋保存到棋谱
			if (computerSide == BLACK) {
				//将先手保存到棋谱
				//...
			}
			else {
				//将后手保存到棋谱
				//...

				//更新回合数
				count++;
			}
		}
		else if (strcmp(message, "new") == 0)//建立新棋局
		{

			scanf("%s", message);//获取己方执棋颜色
			fflush(stdin);

			if (strcmp(message, "black") == 0)//执黑
				computerSide = BLACK;
			else//执白
				computerSide = WHITE;

			//初始化棋局
			for (int i = 0; i < 10; ++i)
				for (int j = 0; j < 10; ++j)
					Board[i][j] = EMPTY;
			Board[0][3] = Board[3][0] = Board[6][0] = Board[9][3] = WHITE;
			Board[0][6] = Board[3][9] = Board[6][9] = Board[9][6] = BLACK;
			start = 1;
			count =1;

			//printBoard(Board);

			if (computerSide == BLACK)
			{
				//生成第一手着法，并保存在step结构中
				//printf("AI 正在处理");
				AICompute(Board, computerSide,step);
				//printf("AI 处理完毕");
				
				//处理己方行棋
				Board[step.start.x][step.start.y] = EMPTY;
				Board[step.end.x][step.end.y] = computerSide;
				Board[step.bar.x][step.bar.y] = BAR;

				//输出着法
				printf("move %c%c%c%c%c%c\n", step.start.x + 'A', step.start.y + 'A', step.end.x + 'A', step.end.y + 'A', step.bar.x + 'A', step.bar.y + 'A');
				fflush(stdout);

				printBoard(Board);

				//保存己方棋谱
				//...

			}
		}
		else if (strcmp(message, "error") == 0)//着法错误
		{
			fflush(stdin);

			//从棋谱中删除之前的走法
			//..
			
			//重新生成走法 
			AICompute(Board, computerSide,step);
			
			//处理己方行棋
			Board[step.start.x][step.start.y] = EMPTY;
			Board[step.end.x][step.end.y] = computerSide;
			Board[step.bar.x][step.bar.y] = BAR;

			//重新输出着法
			printf("move %c%c%c%c%c%c\n", step.start.x + 'A', step.start.y + 'A', step.end.x + 'A', step.end.y + 'A', step.bar.x + 'A', step.bar.y + 'A');
			fflush(stdout);

			//将己方行棋保存到棋谱
			if (computerSide == BLACK) {
				//将先手保存到棋谱
				//...
			}
			else {
				//将后手保存到棋谱
				//...

				//更新回合数
				count++;
			}
		}
		else if (strcmp(message, "name?") == 0)//询问引擎名
		{
			fflush(stdin);

			//输出引擎名
			printf("name valkyria\n");
			fflush(stdout);
		}
		else if (strcmp(message, "end") == 0)//对局结束
		{
			fflush(stdin);

			//打印第一行比赛信息
			//...
			start = 0;
			count = 0;
			//...
		}
		else if (strcmp(message, "quit") == 0)//退出引擎
		{
			fflush(stdin);

			//...
			printf("Quit!\n");
			break;
		}
	}
	return 0;
}

int main() {
	Amazon();
}