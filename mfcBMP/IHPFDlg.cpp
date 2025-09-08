// IHPFDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "IHPFDlg.h"
#include "afxdialogex.h"


// IHPFDlg 对话框

IMPLEMENT_DYNAMIC(IHPFDlg, CDialogEx)

IHPFDlg::IHPFDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_IHPF, pParent)
	, ihpf_D0(0)
{

}

IHPFDlg::~IHPFDlg()
{
}

void IHPFDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, ihpf_D0);
}


BEGIN_MESSAGE_MAP(IHPFDlg, CDialogEx)
END_MESSAGE_MAP()


// IHPFDlg 消息处理程序
