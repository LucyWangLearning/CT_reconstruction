#pragma once
#include <afxwin.h>
class CDlgHuffman :
    public CDialog
{
	DECLARE_DYNAMIC(CDlgHuffman)

public:
	CDlgHuffman(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CDlgHuffman();

	// 对话框数据
	enum { IDD = AFX_IDP_E_DISKFULL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_lstTable;
	virtual BOOL OnInitDialog();
	// 灰度级（256）
	int nColorNum;

	// 灰度值出现概率
	double* dProba;

	// 哈夫曼码表
	CString* m_strCode;
	double m_dEntropy;
	double m_dCodLength;
	double m_dRatio;
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	// 香农－弗诺编码表
	int Num[300];//各灰度值出现的次数 
	int NodeNum;	//Huffman树总节点个数

	int NodeStart;	//Huffman树起始节点

	struct Node {		//Huffman树节点

		int color;		//记录叶子节点的灰度值（非叶子节点为 -1）

		int lson, rson;	//节点的左右儿子（若没有则为 -1）

		int num;		//节点的数值（编码依据）

		int mark;		//记录节点是否被用过(用过为1，没用过为0)

	}node[600];
	char CodeStr[300][300];	//记录编码值

	int CodeLen[300];		//编码长度

	afx_msg void OnBnClickedButton3();
	void HuffmanCodeInit();

	int MinNode();
	void dfs(int pos, int len);
	double yasuolv;
};

