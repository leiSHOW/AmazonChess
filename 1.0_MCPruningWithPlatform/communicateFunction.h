//communicateFunction.h：与对战平台的通讯框架
//

#ifndef COMM_F_H
#define COMM_F_H

#include"AmazonGame.h"
#include"AmazonAI.h"
#include<fstream>

static string get_date_time(bool onlynum = true, time_t timestamp = time(NULL));
int AmazonMain();

#endif 
