#pragma once


// PepperNoiseDlg 对话框

class PepperNoiseDlg : public CDialogEx
{
	DECLARE_DYNAMIC(PepperNoiseDlg)

public:
	PepperNoiseDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~PepperNoiseDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PEPPER_NOISE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	// 椒盐噪声信噪比
	double noiseSNR;
};
