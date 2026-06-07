//communicateFunction.h：与对战平台交互的通讯框架以及主程序的入口

#include"AmazonGame.h"
#include"AITool.h"
#include"AmazonAI.h"
#include<fstream>

static string get_date_time(bool onlynum = true, time_t timestamp = time(NULL));
int AmazonMain();
