#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include"AmazonGame.h"
#include"AITool.h"
#include"AlphaBeta.h"

extern int stepCount;//计步器

void 	AICompute(int Board[10][10],int computerSide,Step& step);//通信框架的AI接口函数
void InitBoard(int Board_12[12][12],int Board_10[10][10]); //初始化棋盘
int AnalysisBoard(int Board[10][10],int computerSide);