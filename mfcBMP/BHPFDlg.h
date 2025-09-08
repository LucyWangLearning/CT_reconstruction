#pragma once


// BHPFDlg 对话框

class BHPFDlg : public CDialogEx
{
	DECLARE_DYNAMIC(BHPFDlg)

public:
	BHPFDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~BHPFDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_BHPF };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	int bhpf_D0;
	// 阶数
	int bhpf_n;
};
