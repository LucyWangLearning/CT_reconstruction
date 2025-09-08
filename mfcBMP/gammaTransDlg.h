#pragma once


// gammaTransDlg 对话框

class gammaTransDlg : public CDialogEx
{
	DECLARE_DYNAMIC(gammaTransDlg)

public:
	gammaTransDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~gammaTransDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GAMMA };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	double gamma;
	double gamma_const;
};
