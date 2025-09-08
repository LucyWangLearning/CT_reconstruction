#pragma once


// HomoDlg 对话框

class HomoDlg : public CDialogEx
{
	DECLARE_DYNAMIC(HomoDlg)

public:
	HomoDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~HomoDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_HOMO_FILTER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	//低频分量
	double low;
	//高频分量
	double high;
	//过渡系数
	double c;
	// 截止频率
	int D;
};
