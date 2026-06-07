#ifndef TEST_AI_H
#define TEST_AI_H

#include"AmazonGame.h"
#include<cstdlib>

void AICompute(int Board[10][10],int computerSide,Step&);
bool CanMoveOrShoot(int plate[10][10], SPosition posFrom, SPosition posTo);
void printBoard(int Board[10][10]);

#endif