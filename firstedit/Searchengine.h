// Searchengine.h: interface for the Searchengine class.
//
//////////////////////////////////////////////////////////////////////
#include"movegenerator.h"
#include"evaluationfunction.h"
#include"YaMaXunDlg.h"

#if !defined(AFX_SEARCHENGINE_H__2079319B_9CE5_4036_8219_7B2F9AAB5712__INCLUDED_)
#define AFX_SEARCHENGINE_H__2079319B_9CE5_4036_8219_7B2F9AAB5712__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

# define CUT_NODE 1  //需要剪枝该节点
# define ALL_NODE -1 // 
# define PV_NODE 0 //
const int PHASE_HASH=0; 
const int PHASE_KILLER1=1;
const int PHASE_KILLER2=2;
const int PHASE_CreatePM=3;
enum ENTRY_TYPE{ _exact , _lower_bound, _upper_bound}; //分别枚举了“精确、上边界、下边界”
//哈希表中元素的结构定义
typedef struct HASHITEM{
    LONGLONG checksum;	//校验码
  	ENTRY_TYPE  entry_type;//数据类型
    short depth;//取得此值时的层数
    double eval;//节点的评估值
 	mov hashmove;
}HashItem;

class Searchengine  
{
public:
	Searchengine();
	virtual ~Searchengine();  
	mov searchagoodmove(BYTE position[][12]);
	BYTE makemove(mov *MOVE);//移动落子
	void unmakemove(mov *MOVE,BYTE ID);//返回上一状态棋盘
 //////////////////searchengine//////////////////////////
	double sR( int depth ,int node_type);
	double ms(double alpha ,double beta, int depth );
	friend bool xor(mov move1 ,mov move2);
	void Setbestmove(mov MV, int depth);
	//////////////////   ////////////////////////////
	//////////////history heustic/////////////////////////////////
    int * m_HistoryTable;//历史得分表
	BYTE GetHistoryScore(mov *MOVE);
	void EnterHistoryScore(mov *MOVE,int depth);
    friend bool cmp(mov mov1, mov mov2); 
/////////////////Hash Table////////////////////////////////////
	void InitializeHashKey();
	void CalculateInitHashKey(BYTE position[][12]);
    void Hash_MakeMove(mov *MOVE ,BYTE position[][12]);
    void Hash_UnMakeMove(mov *MOVE ,BYTE position[][12]);
    double LookUpHashTable(double alpha, double beta, int depth ,mov &mv );
	void EnterHashTable(ENTRY_TYPE entry_type, double eval, short depth ,mov mv );
/////////////////////////////////////////////////////////////////
public:
    HashItem *m_pTT;//哈希表指针
    UINT m_nHashKey32[4][10][10];
	ULONGLONG m_ulHashKey64[4][10][10];
  	UINT m_HashKey32;//无符号整数
 	LONGLONG m_HashKey64;//整数
	evaluationfunction *ef;//引入评估类指针
	mov bestmove;
	int Maxdepth;
};

#endif // !defined(AFX_SEARCHENGINE_H__2079319B_9CE5_4036_8219_7B2F9AAB5712__INCLUDED_)