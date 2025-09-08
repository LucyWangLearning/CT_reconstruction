// BHPFDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "BHPFDlg.h"
#include "afxdialogex.h"


// BHPFDlg 对话框

IMPLEMENT_DYNAMIC(BHPFDlg, CDialogEx)

BHPFDlg::BHPFDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_BHPF, pParent)
	, bhpf_D0(0)
	, bhpf_n(0)
{

}

BHPFDlg::~BHPFDlg()
{
}

void BHPFDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, bhpf_D0);
	DDX_Text(pDX, IDC_EDIT2, bhpf_n);
}


BEGIN_MESSAGE_MAP(BHPFDlg, CDialogEx)
END_MESSAGE_MAP()


// BHPFDlg 消息处理程序
