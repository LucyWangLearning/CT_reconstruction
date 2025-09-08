#pragma once


// ILPFDlg 对话框

class ILPFDlg : public CDialogEx
{
	DECLARE_DYNAMIC(ILPFDlg)

public:
	ILPFDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~ILPFDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ILPF };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	int ilpf_D0;
};
