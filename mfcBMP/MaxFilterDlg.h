#pragma once


// MaxFilterDlg 对话框

class MaxFilterDlg : public CDialogEx
{
	DECLARE_DYNAMIC(MaxFilterDlg)

public:
	MaxFilterDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~MaxFilterDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MAX_FILTER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	int size_max;
};
