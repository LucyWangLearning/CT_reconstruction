
// mfcBMPView.cpp: CmfcBMPView 类的实现
//
#pragma warning(disable:26451)

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "mfcBMP.h"
#endif
#include "mfcBMPDoc.h"
#include "mfcBMPView.h"
#include "CImageProc.h"
#include "CImageZFT.h"
#include "math.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

int Red[256], Green[256], Blue[256];					//像素数
int nRed[256], nGreen[256], nBlue[256];

// CmfcBMPView

IMPLEMENT_DYNCREATE(CmfcBMPView, CView)

BEGIN_MESSAGE_MAP(CmfcBMPView, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(ID_ZFT_YT, &CmfcBMPView::OnZftYt)
	ON_COMMAND(ID_DYS_LINE, &CmfcBMPView::OnDysLine)
	ON_COMMAND(ID_DYS_GLOBAL, &CmfcBMPView::OnDysGlobal)
//	ON_COMMAND(ID_DYS_LOCAL, &CmfcBMPView::OnDysLocal)
//	ON_COMMAND(ID_DYS_SPECIFY, &CmfcBMPView::OnDysSpecify)
ON_COMMAND(ID_DYS_LOCAL, &CmfcBMPView::OnDysLocal)
ON_COMMAND(ID_DYS_SPECIFY, &CmfcBMPView::OnDysSpecify)
ON_COMMAND(ID_PEPPER, &CmfcBMPView::OnPepper)
ON_COMMAND(ID_IMPULSE, &CmfcBMPView::OnImpulse)
ON_COMMAND(ID_GAUSSIAN, &CmfcBMPView::OnGaussian)
ON_COMMAND(ID_MEAN, &CmfcBMPView::OnMean)
ON_COMMAND(ID_MAX, &CmfcBMPView::OnMax)
ON_COMMAND(ID_MEDIAN, &CmfcBMPView::OnMedian)
ON_COMMAND(ID_SOBEL, &CmfcBMPView::OnSobel)
ON_COMMAND(ID_LAPLACE, &CmfcBMPView::OnLaplace)
ON_COMMAND(ID_ADD, &CmfcBMPView::OnAdd)
ON_COMMAND(ID_MULTIPLY, &CmfcBMPView::OnMultiply)
ON_COMMAND(ID_GAMMA, &CmfcBMPView::OnGamma)
ON_COMMAND(ID_FFT, &CmfcBMPView::OnFft)
ON_COMMAND(ID_HOMO, &CmfcBMPView::OnHomo)
ON_COMMAND(ID_BUT_HIGH, &CmfcBMPView::OnButHigh)
ON_COMMAND(ID_BUT_LOW, &CmfcBMPView::OnButLow)
ON_COMMAND(ID_IDEAL_HIGH, &CmfcBMPView::OnIdealHigh)
ON_COMMAND(ID_IDEAL_LOW, &CmfcBMPView::OnIdealLow)
ON_COMMAND(ID_CODE, &CmfcBMPView::OnCode)
ON_COMMAND(ID_SLMODEL, &CmfcBMPView::OnSlmodel)
ON_COMMAND(ID_DBPROJECT, &CmfcBMPView::OnDbproject)
ON_COMMAND(ID_CBPROJECT, &CmfcBMPView::OnCbproject)
END_MESSAGE_MAP()

// CmfcBMPView 构造/析构

CmfcBMPView::CmfcBMPView() noexcept
{
	// TODO: 在此处添加构造代码
}

CmfcBMPView::~CmfcBMPView()
{
}

BOOL CmfcBMPView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}

// CmfcBMPView 绘图

void CmfcBMPView::OnDraw(CDC* pDC)
{
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	// TODO: 在此处为本机数据添加绘制代码
	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->ShowBMP(pDC, pDoc->pImage->pBits, 0, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
		
	}
	//Invalidate();
	//UpdateWindow();
}


// CmfcBMPView 打印

BOOL CmfcBMPView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CmfcBMPView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CmfcBMPView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// CmfcBMPView 诊断

#ifdef _DEBUG
void CmfcBMPView::AssertValid() const
{
	CView::AssertValid();
}

void CmfcBMPView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CmfcBMPDoc* CmfcBMPView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CmfcBMPDoc)));
	return (CmfcBMPDoc*)m_pDocument;
}
#endif //_DEBUG


// CmfcBMPView 消息处理程序


void CmfcBMPView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	Invalidate(true);
	UpdateWindow();
	if (nFlags & MK_SHIFT)
	{
		CClientDC dc(this);
		CmfcBMPDoc* pDoc = GetDocument();
		ASSERT_VALID(pDoc);
		pDoc->pImage->GetColor(&dc, point.x, point.y);
		CView::OnLButtonDown(nFlags, point);
	}
	CView::OnLButtonDown(nFlags, point);
}


void CmfcBMPView::OnZftYt()			//调取计算图片R\G\B值的函数
{
	// TODO: 在此添加命令处理程序代码
	extern int numPicture;

	if (numPicture == 0) {
		AfxMessageBox(_T("载入图片后才能显示原图直方图!"), MB_OK, 0);
		return;
	}

	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->ShowHistroRGB(Red, Green, Blue, RedRatio, GreenRatio, BlueRatio,
			pDoc->pImage->nNumColors, pDoc->pImage->nWidth, pDoc->pImage->nHeight,
			pDoc->pImage->pBIH, pDoc->pImage->pBits, pDoc->pImage->pQUAD);

		
		CImageZFT dlg;
		if (dlg.DoModal() == IDOK)
		{
		}
	}
}

void CmfcBMPView::OnDysLine()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->Min_MaxRGB(&RedMax, &RedMin, &GreenMax, &GreenMin, &BlueMax, &BlueMin,pDoc->pImage->pBits);
		pDoc->pImage->LinearTransformation(pDoc->pImage->pBits, &RedMax, &RedMin, &GreenMax, &GreenMin, &BlueMax, &BlueMin);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Line, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnDysGlobal()
{
	// TODO: 在此添加命令处理程序代码
	for (int i = 0; i < 256; i++)
	{
		RedRatio[i] = 0;		nRedRatio[i] = 0;
		GreenRatio[i] = 0;		nGreenRatio[i] = 0;
		BlueRatio[i] = 0;		nBlueRatio[i] = 0;
	}
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->ShowHistroRGB(Red, Green, Blue, RedRatio, GreenRatio, BlueRatio,
			pDoc->pImage->nNumColors, pDoc->pImage->nWidth, pDoc->pImage->nHeight,
			pDoc->pImage->pBIH, pDoc->pImage->pBits, pDoc->pImage->pQUAD);
		pDoc->pImage->GlobalHistogramProc(RedRatio, GreenRatio, BlueRatio, pDoc->pImage->pBits);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Global, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}

void CmfcBMPView::OnDysLocal()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->ShowHistroRGB(Red, Green, Blue, RedRatio, GreenRatio, BlueRatio,
			pDoc->pImage->nNumColors, pDoc->pImage->nWidth, pDoc->pImage->nHeight,
			pDoc->pImage->pBIH, pDoc->pImage->pBits, pDoc->pImage->pQUAD);
		pDoc->pImage->LocalHistogramProc(Red, Green, Blue, pDoc->pImage->pBits);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Local, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnDysSpecify()
{
	// TODO: 在此添加命令处理程序代码
	for (int i = 0; i < 256; i++)
	{
		RedRatio[i] = 0;		nRedRatio[i] = 0;
		GreenRatio[i] = 0;		nGreenRatio[i] = 0;
		BlueRatio[i] = 0;		nBlueRatio[i] = 0;
	}
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	CClientDC dc(this);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		//原图RGB数据
		pDoc->pImage->ShowHistroRGB(Red, Green, Blue, RedRatio, GreenRatio, BlueRatio,
			pDoc->pImage->nNumColors, pDoc->pImage->nWidth, pDoc->pImage->nHeight, 
			pDoc->pImage->pBIH, pDoc->pImage->pBits, pDoc->pImage->pQUAD);

		//打开新位图
		pDoc->pImage->OpenNewFile();
		CmfcBMPDoc* npDoc = GetDocument();
		ASSERT_VALID(npDoc);
		CClientDC ndc(this);
		npDoc->pImage->ShowBMP(&ndc, npDoc->pImage->npBits, npDoc->pImage->nWidth + 30, 0,
			npDoc->pImage->NWidth, npDoc->pImage->NHeight, npDoc->pImage->npBIH);

		if (!npDoc)
			return;
		if (npDoc->pImage->nm_hDib != NULL)
		{
			//规定化图像的RGB数据
			npDoc->pImage->ShowHistroRGB(nRed, nGreen, nBlue, nRedRatio, nGreenRatio, nBlueRatio,
				npDoc->pImage->NNumColors, npDoc->pImage->NWidth, npDoc->pImage->NHeight,
				npDoc->pImage->npBIH, npDoc->pImage->npBits, npDoc->pImage->npQUAD);
			
			//对原图进行规格化数据处理
			pDoc->pImage->HistogramSpecification(RedRatio, GreenRatio, BlueRatio, nRedRatio, nGreenRatio, nBlueRatio);
			
			//显示规格化后的图片信息
			pDoc->pImage->ShowBMP(&dc, pDoc->pImage->npBits, pDoc->pImage->nWidth + pDoc->pImage->NWidth + 60, 0,
				pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
		}
	}
}


void CmfcBMPView::OnPepper()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->AddSaltPepperNoise();
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Noise, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}

}


void CmfcBMPView::OnImpulse()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->AddImpulseNoise();
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Noise, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnGaussian()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->AddGaussianNoise();
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Noise, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnMean()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->MeanFiltering(pDoc->pImage->pBits);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Mean, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnMax()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->MaxFiltering(pDoc->pImage->pBits);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Max, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnMedian()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->MedianFiltering(pDoc->pImage->pBits);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Median, pDoc->pImage->nWidth + 30, 0,
		pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnSobel()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->SobelFilter(pDoc->pImage->pBits);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Sobel, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnLaplace()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->LaplaceFilter(pDoc->pImage->pBits);
		pDoc->pImage->LaplaceTurn(pDoc->pImage->Laplace);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Laplace, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnAdd()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->LaplaceFilter(pDoc->pImage->pBits);
		pDoc->pImage->LaplaceTurn(pDoc->pImage->Laplace);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Laplace, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
		pDoc->pImage->pBits_Add1 = pDoc->pImage->AddBmp(pDoc->pImage->pBits, pDoc->pImage->pBits_Laplace);
		pDoc->pImage->ShowBMP(&dc, 
			pDoc->pImage->pBits_Add1,
			pDoc->pImage->nWidth*2 + 60, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnMultiply()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->SobelFilter(pDoc->pImage->pBits);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Sobel, 0, 0, 
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
		pDoc->pImage->MeanFiltering(pDoc->pImage->pBits_Sobel);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Mean, pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
		pDoc->pImage->pBits_Multiply = pDoc->pImage->MultiplyBmp(pDoc->pImage->pBits_Add1, pDoc->pImage->pBits_Mean);
		pDoc->pImage->ShowBMP(&dc,
			pDoc->pImage->pBits_Multiply,
			pDoc->pImage->nWidth * 2 + 60, 0, 
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnGamma()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->pBits_Add2 = pDoc->pImage->AddBmp(pDoc->pImage->pBits, pDoc->pImage->pBits_Multiply);
		pDoc->pImage->ShowBMP(&dc,
			pDoc->pImage->pBits_Add2,
			0, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
		pDoc->pImage->pBits_GammaTrans = pDoc->pImage->gammaTrans(pDoc->pImage->pBits_Add2);
		pDoc->pImage->ShowBMP(&dc,
			pDoc->pImage->pBits_GammaTrans,
			pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnFft()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		//获得补零后的图像大小
		int pH, pW;
		int width, height;
		int pitch;
		pDoc->pImage->GetPower(&pW, &pH);
		pDoc->pImage->GetPitch(&pitch);
		width = 1 << pW;
		height = 1 << pH;

		//重新定义文件头信息
		pDoc->pImage->CreatNewFFTFileHeader(height, width);

		//分配内存空间
		pDoc->pImage->pBits_Spectrum = new BYTE[width * height];
		pDoc->pImage->pBits_FFT = new complex<double>[width * height];
		pDoc->pImage->pBits_IFFT = new BYTE[width * height + 10];

		//pBits转换为double类型
		double* pbits = new double[pDoc->pImage->nHeight * pitch];
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pbits[i] = pDoc->pImage->pBits[i];

		//傅里叶变换并显示频谱
		pDoc->pImage->Fourier(pH, pW, pbits, pDoc->pImage->pBits_FFT);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Spectrum,
			pDoc->pImage->nWidth + 30, 0, width, height, pDoc->pImage->fft_pBIH);

		//显示IFFT图像
		pDoc->pImage->Inverse_Fourier(pbits, pDoc->pImage->pBits_FFT, pH, pW);
		//double类型转换为BYTE类型
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pDoc->pImage->pBits_IFFT[i] = pbits[i];
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_IFFT,
			pDoc->pImage->nWidth + width + 60, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);

		delete[]pbits;
	}

	delete[]pDoc->pImage->pBits_FFT;
	delete[]pDoc->pImage->pBits_Spectrum;
	delete[]pDoc->pImage->pBits_IFFT;

}

//同态滤波
void CmfcBMPView::OnHomo()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		//获得补零后的图像大小
		int pH, pW;
		int width, height;
		int pitch;
		pDoc->pImage->GetPower(&pW, &pH);
		pDoc->pImage->GetPitch(&pitch);
		width = 1 << pW;
		height = 1 << pH;

		//分配内存空间
		pDoc->pImage->pBits_Homo = new BYTE[pDoc->pImage->nHeight * pitch];
		pDoc->pImage->pBits_FFT = new complex<double>[width * height];
		pDoc->pImage->pBits_Spectrum=new BYTE[width * height];

		//同态滤波
		pDoc->pImage->HomoFilter(pDoc->pImage->pBits, pDoc->pImage->pBits_Homo, pW, pH);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Homo,
			pDoc->pImage->nWidth + 30, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}

	delete[]pDoc->pImage->pBits_FFT;
	delete[]pDoc->pImage->pBits_Homo;
	delete[]pDoc->pImage->pBits_Spectrum;
}

//巴特沃斯高通
void CmfcBMPView::OnButHigh()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		//获得补零后的图像大小
		int pH, pW;
		int w, h;
		int pitch;
		pDoc->pImage->GetPower(&pW, &pH);
		pDoc->pImage->GetPitch(&pitch);
		w = 1 << pW;
		h = 1 << pH;

		//分配内存空间
		pDoc->pImage->but_high = new double[w * h];
		pDoc->pImage->pBits_FFT = new complex<double>[w * h];
		pDoc->pImage->pBits_BHPF = new BYTE[pDoc->pImage->nHeight * pitch];
		pDoc->pImage->pBits_Spectrum = new BYTE[w * h];

		//重新定义文件头信息
		pDoc->pImage->CreatNewFFTFileHeader(h, w);

		//pBits转换为double类型
		double* pbits = new double[pDoc->pImage->nHeight * pitch];
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pbits[i] = pDoc->pImage->pBits[i];

		//巴特沃斯高通滤波
		pDoc->pImage->BHPF(pDoc->pImage->but_high, pW, pH);
		pDoc->pImage->Fourier(pH, pW, pbits, pDoc->pImage->pBits_FFT);
		
		pDoc->pImage->FreFilter(pDoc->pImage->pBits_FFT, pDoc->pImage->but_high, pW, pH);
		pDoc->pImage->Spectrum(pDoc->pImage->pBits_FFT, h, w);
		pDoc->pImage->Inverse_Fourier(pbits, pDoc->pImage->pBits_FFT, pH, pW);

		//滤波后频谱图
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Spectrum,
			pDoc->pImage->nWidth + 30, 0, w, h, pDoc->pImage->fft_pBIH);

		//pbits转换为BYTE类型
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pDoc->pImage->pBits_BHPF[i] = pbits[i];

		pDoc->pImage->ShowBMP(&dc,
			pDoc->pImage->pBits_BHPF,
			pDoc->pImage->nWidth + 60 + w, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight,
			pDoc->pImage->pBIH);

		delete[]pbits;
	}
	delete[]pDoc->pImage->but_high;
	delete[]pDoc->pImage->pBits_FFT;
	delete[]pDoc->pImage->pBits_BHPF;
	delete[]pDoc->pImage->pBits_Spectrum;
}

//巴特沃斯低通
void CmfcBMPView::OnButLow()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		//获得补零后的图像大小
		int pH, pW;
		int w, h;
		int pitch;
		pDoc->pImage->GetPower(&pW, &pH);
		pDoc->pImage->GetPitch(&pitch);
		w = 1 << pW;
		h = 1 << pH;

		//分配内存空间
		pDoc->pImage->but_low = new double[w * h];
		pDoc->pImage->pBits_FFT = new complex<double>[w * h];
		pDoc->pImage->pBits_BLPF = new BYTE[pDoc->pImage->nHeight * pitch];
		pDoc->pImage->pBits_Spectrum = new BYTE[w * h];

		//重新定义文件头信息
		pDoc->pImage->CreatNewFFTFileHeader(h, w);

		//pBits转换为double类型
		double* pbits = new double[pDoc->pImage->nHeight * pitch];
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pbits[i] = pDoc->pImage->pBits[i];

		//巴特沃斯低通滤波
		pDoc->pImage->BLPF(pDoc->pImage->but_low, pW, pH);
		pDoc->pImage->Fourier(pH, pW, pbits, pDoc->pImage->pBits_FFT);
		pDoc->pImage->FreFilter(pDoc->pImage->pBits_FFT, pDoc->pImage->but_low, pW, pH);
		pDoc->pImage->Spectrum(pDoc->pImage->pBits_FFT, h, w);
		pDoc->pImage->Inverse_Fourier(pbits, pDoc->pImage->pBits_FFT, pH, pW);

		//滤波后频谱图
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Spectrum,
			pDoc->pImage->nWidth + 30, 0, w, h, pDoc->pImage->fft_pBIH);

		//pbits转换为BYTE类型
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pDoc->pImage->pBits_BLPF[i] = pbits[i];

		pDoc->pImage->ShowBMP(&dc,
			pDoc->pImage->pBits_BLPF,
			pDoc->pImage->nWidth + 60 + w, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight,
			pDoc->pImage->pBIH);

		delete[]pbits;
	}
	delete[]pDoc->pImage->but_low;
	delete[]pDoc->pImage->pBits_FFT;
	delete[]pDoc->pImage->pBits_BLPF;
	delete[]pDoc->pImage->pBits_Spectrum;
}

//理想高通
void CmfcBMPView::OnIdealHigh()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		//获得补零后的图像大小
		int pH, pW;
		int w, h;
		int pitch;
		pDoc->pImage->GetPower(&pW, &pH);
		pDoc->pImage->GetPitch(&pitch);
		w = 1 << pW;
		h = 1 << pH;

		//分配内存空间
		pDoc->pImage->ideal_high = new double[w * h];
		pDoc->pImage->pBits_FFT = new complex<double>[w * h];
		pDoc->pImage->pBits_IHPF = new BYTE[pDoc->pImage->nHeight * pitch];
		pDoc->pImage->pBits_Spectrum = new BYTE[w * h];

		//重新定义文件头信息
		pDoc->pImage->CreatNewFFTFileHeader(h, w);

		//pBits转换为double类型
		double* pbits = new double[pDoc->pImage->nHeight * pitch];
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pbits[i] = pDoc->pImage->pBits[i];

		//理想高通滤波
		pDoc->pImage->IHPF(pDoc->pImage->ideal_high, pW, pH);
		pDoc->pImage->Fourier(pH, pW, pbits, pDoc->pImage->pBits_FFT);
		pDoc->pImage->FreFilter(pDoc->pImage->pBits_FFT, pDoc->pImage->ideal_high, pW, pH);
		pDoc->pImage->Spectrum(pDoc->pImage->pBits_FFT, h, w);
		pDoc->pImage->Inverse_Fourier(pbits, pDoc->pImage->pBits_FFT, pH, pW);

		//滤波后频谱图
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Spectrum,
			pDoc->pImage->nWidth + 30, 0, w, h, pDoc->pImage->fft_pBIH);

		//pbits转换为BYTE类型
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pDoc->pImage->pBits_IHPF[i] = pbits[i];

		pDoc->pImage->ShowBMP(&dc,
			pDoc->pImage->pBits_IHPF,
			pDoc->pImage->nWidth + 60 + w, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight,
			pDoc->pImage->pBIH);

		delete[]pbits;
	}
	delete[]pDoc->pImage->ideal_high;
	delete[]pDoc->pImage->pBits_FFT;
	delete[]pDoc->pImage->pBits_IHPF;
	delete[]pDoc->pImage->pBits_Spectrum;
}

//理想低通
void CmfcBMPView::OnIdealLow()
{
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		//获得补零后的图像大小
		int pH, pW;
		int w, h;
		int pitch;
		pDoc->pImage->GetPower(&pW, &pH);
		pDoc->pImage->GetPitch(&pitch);
		w = 1 << pW;
		h = 1 << pH;

		//分配内存空间
		pDoc->pImage->ideal_low = new double[w * h];
		pDoc->pImage->pBits_FFT = new complex<double>[w * h];
		pDoc->pImage->pBits_ILPF = new BYTE[pDoc->pImage->nHeight * pitch];
		pDoc->pImage->pBits_Spectrum = new BYTE[w * h];

		//重新定义文件头信息
		pDoc->pImage->CreatNewFFTFileHeader(h, w);

		//pBits转换为double类型
		double* pbits = new double[pDoc->pImage->nHeight * pitch];
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pbits[i] = pDoc->pImage->pBits[i];

		//理想低通滤波
		pDoc->pImage->ILPF(pDoc->pImage->ideal_low, pW, pH);
		pDoc->pImage->Fourier(pH, pW, pbits, pDoc->pImage->pBits_FFT);
		pDoc->pImage->FreFilter(pDoc->pImage->pBits_FFT, pDoc->pImage->ideal_low, pW, pH);
		pDoc->pImage->Spectrum(pDoc->pImage->pBits_FFT, h, w);
		pDoc->pImage->Inverse_Fourier(pbits, pDoc->pImage->pBits_FFT, pH, pW);

		//滤波后频谱图
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits_Spectrum,
			pDoc->pImage->nWidth + 30, 0, w, h, pDoc->pImage->fft_pBIH);

		//pbits转换为BYTE类型
		for (int i = 0; i < pDoc->pImage->nHeight * pitch; i++)
			pDoc->pImage->pBits_ILPF[i] = pbits[i];

		pDoc->pImage->ShowBMP(&dc,
			pDoc->pImage->pBits_ILPF,
			pDoc->pImage->nWidth + 60 + w, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight,
			pDoc->pImage->pBIH);
		
		delete[]pbits;
	}
	delete[]pDoc->pImage->ideal_low;
	delete[]pDoc->pImage->pBits_FFT;
	delete[]pDoc->pImage->pBits_ILPF;
	delete[]pDoc->pImage->pBits_Spectrum;
	
}


void CmfcBMPView::OnCode()
{
	// TODO: 在此添加命令处理程序代码
	//CmfcBMPDoc* pDoc = GetDocument();
	//ASSERT_VALID(pDoc);
	//if (pDoc->pImage.m_hDib == NULL) {
	//	AfxMessageBox("载入图片后才能进行编码!", MB_OK, 0);
	//	return;
	//}
	//pDoc->pImage.nCodingHuffman();
}


void CmfcBMPView::OnSlmodel()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->SheepLogan(pDoc->pImage->pBits);
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits,0, 0,
			pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}



void CmfcBMPView::OnDbproject()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->DirectBackprojection();
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits,
			pDoc->pImage->nWidth + 30, 0, pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}


void CmfcBMPView::OnCbproject()
{
	// TODO: 在此添加命令处理程序代码
	CClientDC dc(this);
	CmfcBMPDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->pImage->m_hDib != NULL)
	{
		pDoc->pImage->CTFourierReconstruction();
		pDoc->pImage->ShowBMP(&dc, pDoc->pImage->pBits,
			pDoc->pImage->nWidth + 30, 0, pDoc->pImage->nWidth, pDoc->pImage->nHeight, pDoc->pImage->pBIH);
	}
}
