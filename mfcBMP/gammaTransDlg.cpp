// gammaTransDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "gammaTransDlg.h"
#include "afxdialogex.h"


// gammaTransDlg 对话框

IMPLEMENT_DYNAMIC(gammaTransDlg, CDialogEx)

gammaTransDlg::gammaTransDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_GAMMA, pParent)
	, gamma(0)
	, gamma_const(0)
{

}

gammaTransDlg::~gammaTransDlg()
{
}

void gammaTransDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_GAMMA, gamma);
	DDX_Text(pDX, IDC_CONST, gamma_const);
}


BEGIN_MESSAGE_MAP(gammaTransDlg, CDialogEx)
END_MESSAGE_MAP()


// gammaTransDlg 消息处理程序
