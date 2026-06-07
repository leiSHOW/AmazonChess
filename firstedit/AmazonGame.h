#ifndef AMAZON_GAME_H
#define AMAZON_GAME_H

#define BLACK 0
#define WHITE 1
#define EMPTY 2
#define BAR 3

#include<stdio.h>
#include<string.h>
#include<iostream>
using namespace std;

typedef struct _Point { //点结构
	int x, y;
}Point, SPosition;

typedef struct _Step { //步结构
	Point start, end, bar;
}Step;

#endif

