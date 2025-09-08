// MeanFilterDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "MeanFilterDlg.h"
#include "afxdialogex.h"


// MeanFilterDlg 对话框

IMPLEMENT_DYNAMIC(MeanFilterDlg, CDialogEx)

MeanFilterDlg::MeanFilterDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MEAN_FILTER, pParent)
	, size_mean(0)
{

}

MeanFilterDlg::~MeanFilterDlg()
{
}

void MeanFilterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, size_mean);
}


BEGIN_MESSAGE_MAP(MeanFilterDlg, CDialogEx)
END_MESSAGE_MAP()


// MeanFilterDlg 消息处理程序
