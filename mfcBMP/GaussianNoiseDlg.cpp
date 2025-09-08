// GaussianNoiseDlg.cpp: 实现文件
//

#include "pch.h"
#include "mfcBMP.h"
#include "GaussianNoiseDlg.h"
#include "afxdialogex.h"


// GaussianNoiseDlg 对话框

IMPLEMENT_DYNAMIC(GaussianNoiseDlg, CDialogEx)

GaussianNoiseDlg::GaussianNoiseDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_GAUSSIAN_NOISE, pParent)
	, mean(0)
	, var(0)
	, k(0)
{

}

GaussianNoiseDlg::~GaussianNoiseDlg()
{
}

void GaussianNoiseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_MEAN, mean);
	DDX_Text(pDX, IDC_VAR, var);
	DDX_Text(pDX, IDC_K, k);
}


BEGIN_MESSAGE_MAP(GaussianNoiseDlg, CDialogEx)
END_MESSAGE_MAP()


// GaussianNoiseDlg 消息处理程序
