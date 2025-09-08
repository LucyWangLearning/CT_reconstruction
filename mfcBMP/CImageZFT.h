#pragma once


// CImageZFT 对话框

class CImageZFT : public CDialogEx
{
	DECLARE_DYNAMIC(CImageZFT)

public:
	CImageZFT(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CImageZFT();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ZFT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg void OnBnClickedOk();
};
