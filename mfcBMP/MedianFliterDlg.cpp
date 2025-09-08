// MedianFliterDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "MedianFliterDlg.h"
#include "afxdialogex.h"


// MedianFliterDlg 对话框

IMPLEMENT_DYNAMIC(MedianFliterDlg, CDialogEx)

MedianFliterDlg::MedianFliterDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MEDIAN_FILTER, pParent)
	, size_median(0)
{

}

MedianFliterDlg::~MedianFliterDlg()
{
}

void MedianFliterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, size_median);
}


BEGIN_MESSAGE_MAP(MedianFliterDlg, CDialogEx)
END_MESSAGE_MAP()


// MedianFliterDlg 消息处理程序
