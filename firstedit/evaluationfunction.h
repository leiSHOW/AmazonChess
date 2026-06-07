// evaluationfunction.h: interface for the evaluationfunction class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_EVALUATIONFUNCTION_H__87003B7B_4B9A_471B_8383_72883322FF37__INCLUDED_)
#define AFX_EVALUATIONFUNCTION_H__87003B7B_4B9A_471B_8383_72883322FF37__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class evaluationfunction  //评估类
{
public:
	evaluationfunction();//构造
	
	void copy(BYTE position[][12]);

    void kingmovesearch();
	void queenmovesearch();
    void mobilitysearch();

	void mobilityaccount();
	void t1account();
	void t2account();
	void c1account();
	void c2account();
	void waccount();
	void aaccount();
    double evaluation(BYTE position[][12],int side);  //评估value的主要函数

	virtual ~evaluationfunction();

	// Generated message map functions

    int nside;//0-white,1-black（即：白棋为0，黑棋为1） 

	BYTE kingmovewhite[12][12];//国王方的棋子布局
	BYTE queenmovewhite[12][12];//王后方的棋子布局

    BYTE kingmoveblack[12][12];//国王方的障碍布局
	BYTE queenmoveblack[12][12];//王后方的障碍布局

	BYTE curposition[12][12];//实时更新的棋盘
	BYTE mobility[12][12];

	double t1;//皇后方领地数量
	double t2;//国王方领地数量
	double c1;//皇后方的地理位置优劣
	double c2;//国王方的地理位置优劣
	double w;//皇后方的评估值
	int awhite[4];
	int ablack[4];

	
	
};



#endif // !defined(AFX_EVALUATIONFUNCTION_H__87003B7B_4B9A_471B_8383_72883322FF37__INCLUDED_)
