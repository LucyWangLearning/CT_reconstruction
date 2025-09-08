#pragma once


// ImpulseNoiseDlg 对话框

class ImpulseNoiseDlg : public CDialogEx
{
	DECLARE_DYNAMIC(ImpulseNoiseDlg)

public:
	ImpulseNoiseDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~ImpulseNoiseDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_IMPULSE_NOISE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	// 脉冲噪音信噪比
	double impulseSNR;
};
