// ILPFDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "ILPFDlg.h"
#include "afxdialogex.h"


// ILPFDlg 对话框

IMPLEMENT_DYNAMIC(ILPFDlg, CDialogEx)

ILPFDlg::ILPFDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_ILPF, pParent)
	, ilpf_D0(0)
{

}

ILPFDlg::~ILPFDlg()
{
}

void ILPFDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, ilpf_D0);
}


BEGIN_MESSAGE_MAP(ILPFDlg, CDialogEx)
END_MESSAGE_MAP()


// ILPFDlg 消息处理程序
