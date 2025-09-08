// HomoDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "HomoDlg.h"
#include "afxdialogex.h"


// HomoDlg 对话框

IMPLEMENT_DYNAMIC(HomoDlg, CDialogEx)

HomoDlg::HomoDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_HOMO_FILTER, pParent)
	, low(0)
	, high(0)
	, c(0)
	, D(0)
{

}

HomoDlg::~HomoDlg()
{
}

void HomoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, low);
	DDX_Text(pDX, IDC_EDIT2, high);
	DDX_Text(pDX, IDC_EDIT3, c);
	DDX_Text(pDX, IDC_EDIT4, D);
}


BEGIN_MESSAGE_MAP(HomoDlg, CDialogEx)
END_MESSAGE_MAP()


// HomoDlg 消息处理程序
