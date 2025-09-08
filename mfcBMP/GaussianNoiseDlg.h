#pragma once


// GaussianNoiseDlg 对话框

class GaussianNoiseDlg : public CDialogEx
{
	DECLARE_DYNAMIC(GaussianNoiseDlg)

public:
	GaussianNoiseDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~GaussianNoiseDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GAUSSIAN_NOISE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	// 高斯函数均值，决定噪声亮度
	double mean;
	// 高斯函数方差，决定分散度
	double var;
	// 高斯噪声强度
	double k;
};
