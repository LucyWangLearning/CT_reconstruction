#pragma once


// LaplaceFilterDlg 对话框

class LaplaceFilterDlg : public CDialogEx
{
	DECLARE_DYNAMIC(LaplaceFilterDlg)

public:
	LaplaceFilterDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~LaplaceFilterDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LAPLACE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	int size_laplace;
};
