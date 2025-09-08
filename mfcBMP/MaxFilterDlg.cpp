// MaxFilterDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "MaxFilterDlg.h"
#include "afxdialogex.h"


// MaxFilterDlg 对话框

IMPLEMENT_DYNAMIC(MaxFilterDlg, CDialogEx)

MaxFilterDlg::MaxFilterDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MAX_FILTER, pParent)
	, size_max(0)
{

}

MaxFilterDlg::~MaxFilterDlg()
{
}

void MaxFilterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, size_max);
}


BEGIN_MESSAGE_MAP(MaxFilterDlg, CDialogEx)
END_MESSAGE_MAP()


// MaxFilterDlg 消息处理程序
