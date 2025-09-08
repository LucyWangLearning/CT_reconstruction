// LaplaceFilterDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "LaplaceFilterDlg.h"
#include "afxdialogex.h"


// LaplaceFilterDlg 对话框

IMPLEMENT_DYNAMIC(LaplaceFilterDlg, CDialogEx)

LaplaceFilterDlg::LaplaceFilterDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_LAPLACE, pParent)
	, size_laplace(0)
{

}

LaplaceFilterDlg::~LaplaceFilterDlg()
{
}

void LaplaceFilterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_LAPLACE, size_laplace);
}


BEGIN_MESSAGE_MAP(LaplaceFilterDlg, CDialogEx)
END_MESSAGE_MAP()


// LaplaceFilterDlg 消息处理程序
