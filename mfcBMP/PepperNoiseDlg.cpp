// PepperNoiseDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "PepperNoiseDlg.h"
#include "afxdialogex.h"


// PepperNoiseDlg 对话框

IMPLEMENT_DYNAMIC(PepperNoiseDlg, CDialogEx)

PepperNoiseDlg::PepperNoiseDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_PEPPER_NOISE, pParent)
	, noiseSNR(0)
{

}

PepperNoiseDlg::~PepperNoiseDlg()
{
}

void PepperNoiseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SNR, noiseSNR);
}


BEGIN_MESSAGE_MAP(PepperNoiseDlg, CDialogEx)
END_MESSAGE_MAP()


// PepperNoiseDlg 消息处理程序
