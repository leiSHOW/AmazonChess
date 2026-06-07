#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include"AmazonGame.h"
#include"EvaluateEngine.h"
#include"AlphaBeta.h"


int getWinside(int Board[10][10], Step Book[92]);
void 	AICompute(int Board[10][10],int computerSide,Step& step);
int JudgeWin(int Board[12][12]);
void InitBoard(int Board[12][12]);
