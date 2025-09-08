#pragma once


// SobelDlg 对话框

class SobelDlg : public CDialogEx
{
	DECLARE_DYNAMIC(SobelDlg)

public:
	SobelDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~SobelDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SOBEL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	int size_sobel;
};
