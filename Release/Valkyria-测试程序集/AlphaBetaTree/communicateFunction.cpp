#define _CRT_SECURE_NO_WARNINGS 
#include"communicateFunction.h"


//设置比赛双方程序名称，便于打印棋谱
//己方
string AI_name = "Valkyria2.8.2";
//对方
string CP_name = "对手名称";

int AmazonMain()
{
	int Board[10][10]={0};//棋盘结构
	Step step;//临时步结构
	char message[256];//通信消息缓冲
	int computerSide = 0;//己方执棋颜色
	int start = 0;//对局开始标记
	int count = 0;//计算步数；
	int winSide = BLACK;//胜利方
	int errorTime = 0;
	Step Book[92];//保存棋谱；

	//初始化代码

	//程序主循环
	while (true)
	{
		fflush(stdout);

		//获取平台消息
		scanf("%s", message);

		//分析命令
		if (strcmp(message, "move") == 0)//行棋
		{
			scanf("%s", message);//获取消息
			fflush(stdin);

			if (start == 1) {
				//判断已经通过，处理己方上一步行棋
				Board[step.start.x][step.start.y] = EMP;
				Board[step.end.x][step.end.y] = computerSide;
				Board[step.bar.x][step.bar.y] = BAR;

				//保存己方棋谱
				Book[count] = step;
				count++;
				stepCount++;
			}

			//获取对手行棋着法
			step.start.x = message[0] - 'A';
			step.start.y = message[1] - 'A';
			step.end.x = message[2] - 'A';
			step.end.y = message[3] - 'A';
			step.bar.x = message[4] - 'A';
			step.bar.y = message[5] - 'A';

			//处理对手行棋
			Board[step.start.x][step.start.y] = EMP;
			Board[step.end.x][step.end.y] = computerSide ^ 1;
			Board[step.bar.x][step.bar.y] = BAR;

			//printBoard(Board);

			//将对手行棋保存到棋谱
			Book[count] = step;
			count++;
			stepCount++;

			//重置errorTime
			errorTime = 0;

			//生成着法，并保存在step结构中
			//printf("AI 正在处理");
			//若比赛中需要修改AI，该处为第一处（共三处）
			AICompute(Board, computerSide, step);
			//printf("AI 处理完毕");
			
			//设置开始标记；
			start = 1;
			//输出着法
			printf("move %c%c%c%c%c%c\n", step.start.x + 'A', step.start.y + 'A', step.end.x + 'A', step.end.y + 'A', step.bar.x + 'A', step.bar.y + 'A');
			fflush(stdout);

			//printBoard(Board);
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
					Board[i][j] = EMP;
			Board[0][3] = Board[3][0] = Board[6][0] = Board[9][3] = WHITE;
			Board[0][6] = Board[3][9] = Board[6][9] = Board[9][6] = BLACK;

			//printBoard(Board);

			if (computerSide == BLACK)
			{
				//生成第一手着法，并保存在step结构中
				//printf("AI 正在处理");
				//若比赛中需要修改AI，该处为第二处（共三处）
				AICompute(Board, computerSide, step);
				//printf("AI 处理完毕");

				//将开始对局标记设置为一；
				start = 1;

				//输出着法
				printf("move %c%c%c%c%c%c\n", step.start.x + 'A', step.start.y + 'A', step.end.x + 'A', step.end.y + 'A', step.bar.x + 'A', step.bar.y + 'A');
				fflush(stdout);

				//printBoard(Board);
				
			}
		}
		else if (strcmp(message, "error") == 0)//着法错误
		{
			fflush(stdin);

			//防止进入死循环，重算之前检测出错次数
			if (errorTime > ERROR_TIME_MAX) {
				break;
			}

			//收到error消息时，己方上一步走法还未写入棋谱，棋盘也还未更新
			//重新生成走法 
			//若比赛中需要修改AI，该处为第三处（共三处）
			AICompute(Board, computerSide, step);


			//重新输出着法
			printf("move %c%c%c%c%c%c\n", step.start.x + 'A', step.start.y + 'A', step.end.x + 'A', step.end.y + 'A', step.bar.x + 'A', step.bar.y + 'A');
			fflush(stdout);

			//更新出错次数
			errorTime++;

		}
		else if (strcmp(message, "name?") == 0)//询问引擎名
		{
			fflush(stdin);

			cout << "name " << AI_name << endl;
			fflush(stdout);
			//输出引擎名
			//printf("name αβ剪枝\n");
			//fflush(stdout);
		}
		else if (strcmp(message, "end") == 0)//对局结束
		{
			fflush(stdin);

			//打印第一行比赛信息并判断先手胜还是后手胜
			winSide = getWinside(Board, Book);

			time_t nowtime;
			struct tm* p;;
			time(&nowtime);
			p = localtime(&nowtime);
			string filename;

			//生成文件名
			//文件名格式“AM-先手参赛队 B vs 后手参赛队 W-先（后)手胜 - 比赛时间地点 - 赛事名称
			switch (computerSide)
			{
			case BLACK:
				if (winSide == BLACK) {
					filename = "./比赛棋谱/AM-" + AI_name + "vs" + CP_name + "-先手胜-" + get_date_time(true, time(NULL)) + "-四川-2022 全国大学生计算机博弈大赛.txt";
				}
				if (winSide == WHITE) {
					filename = "./比赛棋谱/AM-" + AI_name + "vs" + CP_name + "-后手胜-" + get_date_time(true, time(NULL)) + "-四川-2022 全国大学生计算机博弈大赛.txt";
				}
				break;
			case WHITE:
				if (winSide == BLACK) {
					filename = "./比赛棋谱/AM-" + CP_name + "vs" + AI_name + "-先手胜-" + get_date_time(true, time(NULL)) + "-四川-2022 全国大学生计算机博弈大赛.txt";
				}
				if (winSide == WHITE) {
					filename = "./比赛棋谱/AM-" + CP_name + "vs" + AI_name + "-后手胜-" + get_date_time(true, time(NULL)) + "-四川-2022 全国大学生计算机博弈大赛.txt";
				}
				break;
			default:
				break;
			}
	
			fstream  toBook(filename);//创建一个fstream文件流对象
			toBook.open(filename, ios::out);

			//打印棋谱第一行
			switch (computerSide)
			{
			case BLACK:
				if (winSide == BLACK) {
					toBook << "#[AM][" + AI_name + "][" + CP_name + "][先手胜][" << 1900 + p->tm_year << " / " << 1 + p->tm_mon << " / " << p->tm_mday << " " <<
						p->tm_hour << ":" << p->tm_min << ":" << p->tm_sec << " 四川][国赛]；" << endl;
				}
				if (winSide == WHITE) {
					toBook << "#[AM][" + AI_name + "][" + CP_name + "][后手胜][" << 1900 + p->tm_year << "/" << 1 + p->tm_mon << "/" << p->tm_mday << " " <<
						p->tm_hour << ":" << p->tm_min << ":" << p->tm_sec << " 四川][国赛]；" << endl;
				}
				break;
			case WHITE:
				if (winSide == BLACK) {
					toBook << "#[AM][" + CP_name + "][" + AI_name + "][先手胜][" << 1900 + p->tm_year << "/" << 1 + p->tm_mon << "/" << p->tm_mday << " " <<
						p->tm_hour << ":" << p->tm_min << ":" << p->tm_sec << " 四川][国赛]；" << endl;
				}
				if (winSide == WHITE) {
					toBook << "#[AM][" + CP_name + "][" + AI_name + "][后手胜][" << 1900 + p->tm_year << "/" << 1 + p->tm_mon << "/" << p->tm_mday << " " <<
						p->tm_hour << ":" << p->tm_min << ":" << p->tm_sec << " 四川][国赛]；" << endl;
				}
				break;
			default:
				break;
			}

			//逐行打印棋谱信息
			// ///////////////////////////////////////////////////////////////////////////////
			//////////////////////按照对战平台格式打印//////////////////////////////////////
			/*for (int i = 0, round = 1; i < count; i++) {
				if (i % 2 == 0) {
					toBook << round << " " << char(Book[i].start.x + 'A') << char(Book[i].start.y + 'A')
						<< char(Book[i].end.x + 'A') << char(Book[i].end.y + 'A')
						<< char(Book[i].bar.x + 'A') << char(Book[i].bar.y + 'A') << " ";
				}
				else {
					toBook << char(Book[i].start.x + 'A') << char(Book[i].start.y + 'A')
						<< char(Book[i].end.x + 'A') << char(Book[i].end.y + 'A')
						<< char(Book[i].bar.x + 'A') << char(Book[i].bar.y + 'A') << endl;
					round++;
				}
			}*/
			// //////////////////////////按照说明书格式要求//////////////////////////////////
			for (int i = 0, round = 1; i < count; i++) {
				if (i % 2 == 0) {
					toBook << round << " " << char(Book[i].start.x + 'a') << abs(Book[i].start.y - 10)
						<< char(Book[i].end.x + 'a') << abs(Book[i].end.y - 10)
						<<'(' << char(Book[i].bar.x + 'a') << abs(Book[i].bar.y - 10) <<')' << " ";
				}
				else {
					toBook << char(Book[i].start.x + 'a') << abs(Book[i].start.y - 10)
						<< char(Book[i].end.x + 'a') << abs(Book[i].end.y - 10)
						<<'('<< char(Book[i].bar.x + 'a') << abs(Book[i].bar.y - 10) <<')' << endl;
					round++;
				}
			}
			// //////////////////////////////////////////////////////////////////////////////
			toBook.close();
			start = 0;
			count = 0;
			stepCount = 0;
		}
		else if (strcmp(message, "quit") == 0)//退出引擎
		{
			fflush(stdin);
			break;
		}
	}
	return 0;
}

static string get_date_time(bool onlynum, time_t timestamp)
{
	char buffer[20] = { 0 };
	struct tm* info = localtime(&timestamp);
	if (onlynum) {
		strftime(buffer, sizeof buffer, "%Y%m%d%H%M", info);
	}
	else {
		strftime(buffer, sizeof buffer, "%Y/%m/%d %H:%M", info);
	}
	return string(buffer);
}

int main() {
	srand(time(NULL));
	AmazonMain();
}