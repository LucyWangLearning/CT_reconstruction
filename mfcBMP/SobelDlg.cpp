// SobelDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "SobelDlg.h"
#include "afxdialogex.h"


// SobelDlg 对话框

IMPLEMENT_DYNAMIC(SobelDlg, CDialogEx)

SobelDlg::SobelDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SOBEL, pParent)
	, size_sobel(0)
{

}

SobelDlg::~SobelDlg()
{
}

void SobelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, size_sobel);
}


BEGIN_MESSAGE_MAP(SobelDlg, CDialogEx)
END_MESSAGE_MAP()


// SobelDlg 消息处理程序
