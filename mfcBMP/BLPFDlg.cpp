// BLPFDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "BLPFDlg.h"
#include "afxdialogex.h"


// BLPFDlg 对话框

IMPLEMENT_DYNAMIC(BLPFDlg, CDialogEx)

BLPFDlg::BLPFDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_BLPF, pParent)
	, blpf_D0(0)
	, blpf_n(0)
{

}

BLPFDlg::~BLPFDlg()
{
}

void BLPFDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, blpf_D0);
	DDX_Text(pDX, IDC_EDIT2, blpf_n);
}


BEGIN_MESSAGE_MAP(BLPFDlg, CDialogEx)
END_MESSAGE_MAP()


// BLPFDlg 消息处理程序
