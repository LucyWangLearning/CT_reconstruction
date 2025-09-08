#pragma once


// BLPFDlg 对话框

class BLPFDlg : public CDialogEx
{
	DECLARE_DYNAMIC(BLPFDlg)

public:
	BLPFDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~BLPFDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_BLPF };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	int blpf_D0;
	int blpf_n;
};
