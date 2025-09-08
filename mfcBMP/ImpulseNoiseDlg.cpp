// ImpulseNoiseDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "ImpulseNoiseDlg.h"
#include "afxdialogex.h"


// ImpulseNoiseDlg 对话框

IMPLEMENT_DYNAMIC(ImpulseNoiseDlg, CDialogEx)

ImpulseNoiseDlg::ImpulseNoiseDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_IMPULSE_NOISE, pParent)
	, impulseSNR(0)
{

}

ImpulseNoiseDlg::~ImpulseNoiseDlg()
{
}

void ImpulseNoiseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SNR_IMPULSE, impulseSNR);
}


BEGIN_MESSAGE_MAP(ImpulseNoiseDlg, CDialogEx)
END_MESSAGE_MAP()


// ImpulseNoiseDlg 消息处理程序
