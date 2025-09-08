#pragma once


// MedianFliterDlg 对话框

class MedianFliterDlg : public CDialogEx
{
	DECLARE_DYNAMIC(MedianFliterDlg)

public:
	MedianFliterDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~MedianFliterDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEDIAN_FILTER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	int size_median;
};
