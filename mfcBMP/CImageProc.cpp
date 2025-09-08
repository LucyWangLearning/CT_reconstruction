// CImageProc.cpp: 实现文件
//
//#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:26451)


#include "pch.h"
#include "mfcBMP.h"
#include "CImageProc.h"
#include "mfcBMPDoc.h"
#include "mfcBMPView.h"
#include "CImageZFT.h"
#include <math.h>
#include <cmath>
#include "PepperNoiseDlg.h"
#include "ImpulseNoiseDlg.h"
#include "GaussianNoiseDlg.h"
#include "MeanFilterDlg.h"
#include "MaxFilterDlg.h"
#include "MedianFliterDlg.h"
#include "SobelDlg.h"
#include "LaplaceFilterDlg.h"
#include "gammaTransDlg.h"
#include "complex"
#include "HomoDlg.h"
#include "IHPFDlg.h"
#include "ILPFDlg.h"
#include "BHPFDlg.h"
#include "BLPFDlg.h"
#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>


//宏定义
constexpr auto PI = 3.14;
constexpr auto pi = 3.14;
using namespace std;
using namespace cv;

int numPicture = 0;

typedef struct
{
	double im;
	double re;
}Complex;

// CImageProc

IMPLEMENT_DYNAMIC(CImageProc, CWnd)

CImageProc::CImageProc()
{
	pBFH = NULL;
	pBIH = NULL;
	pBits = NULL;
	pDib = NULL;
	pQUAD = NULL;

	npBFH = NULL;
	npBIH = NULL;
	npBits = NULL;
	npDib = NULL;
	npQUAD = NULL;

}

CImageProc::~CImageProc()
{
	delete pDib;
	delete pBFH;
	delete pBIH;
	delete pQUAD;
	delete pBits;

	delete npDib;
	delete npBFH;
	delete npBIH;
	delete npQUAD;
	delete npBits;

	if (m_hDib != NULL)
		GlobalUnlock(m_hDib);
}


BEGIN_MESSAGE_MAP(CImageProc, CWnd)


END_MESSAGE_MAP()



// CImageProc 消息处理程序




void CImageProc::OpenFile()
{
	// TODO: 在此处添加实现代码.

	CFileDialog fileDlg(TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,_T("Bmp File(*.bmp)|*.bmp|JPG File(*.jpg)|*.jpg|All Files(*.*)|*.*||"), NULL);
	if (fileDlg.DoModal() == IDOK)
	{
		CString stpathname = fileDlg.GetPathName();
		LoadBmp(stpathname, &m_hDib, &pDib, &pBFH, &pBIH, &pQUAD, &pBits, &nWidth, &nHeight, &nNumColors);
		numPicture = 1;
	}
	else
		return;
}

void CImageProc::OpenNewFile()
{
	CFileDialog fileDlg(TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Bmp File(*.bmp)|*.bmp|JPG File(*.jpg)|*.jpg|All Files(*.*)|*.*||"), NULL);
	if (fileDlg.DoModal() == IDOK)
	{
		CString stpathname = fileDlg.GetPathName();
		LoadBmp(stpathname, &nm_hDib, &npDib, &npBFH, &npBIH, &npQUAD, &npBits, &NWidth, &NHeight, &NNumColors);
		numPicture = 1;
	}
	else
		return;
}


void CImageProc::LoadBmp(CString stFileName, HGLOBAL* m_hDib, BYTE** pDib,
	BITMAPFILEHEADER** pBFH, BITMAPINFOHEADER** pBIH, RGBQUAD** pQUAD, BYTE** pBits,
	int* nWidth, int* nHeight, int* nNumColors)
{
	// TODO: 在此处添加实现代码.
	CFile file;
	CFileException e;
	if (!file.Open(stFileName, CFile::modeRead | CFile::shareExclusive, &e))
	{
		#ifdef _DEBUG
		afxDump << "File could not be opened " << e.m_cause << "\n";
		#endif
	}
	else
	{
		long nFileSize;	
		nFileSize = file.GetLength();					//获取文件的当前逻辑长度（以字节为单位）
		
		*m_hDib = ::GlobalAlloc(GMEM_ZEROINIT | GMEM_MOVEABLE, nFileSize);		//给图片分配全局内存
		*pDib = (BYTE*)::GlobalLock(*m_hDib);				//锁定内存，并返回一个指向对象的内存块的第一个字节的指针。 
		file.Read(*pDib, nFileSize);						//读取图片到全局内存当中
		
		*pBFH = (BITMAPFILEHEADER*)(*pDib);					//读入位图文件头，结构类型
		*pBIH = (BITMAPINFOHEADER*)&(*pDib)[sizeof(BITMAPFILEHEADER)];		//读入位图信息头
		*pQUAD = (RGBQUAD*)&(*pDib)[sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER)];		//读入调色板
		*pBits = (BYTE*)&(*pDib)[(*pBFH)->bfOffBits];			//位图数据区，bfoffBits的概念
		
		*nWidth = (*pBIH)->biWidth;
		*nHeight = (*pBIH)->biHeight;
		*nNumColors = (*pBIH)->biBitCount;
	}
}


void CImageProc::ShowBMP(CDC* pDC, BYTE* pbits, int x, int y,int nWidth,int nHeight, BITMAPINFOHEADER* pBIH)
{
	// TODO: 在此处添加实现代码.
	if (m_hDib != NULL)
	{
		::SetStretchBltMode(pDC->m_hDC, COLORONCOLOR);		//防止像素失真，COLORONCOLOR：直接將不要的点删掉
		::StretchDIBits(
			pDC->m_hDC,
			x, y,
			nWidth,
			nHeight,
			0, 0,
			nWidth,
			nHeight,
			pbits,
			(BITMAPINFO*)pBIH,
			DIB_RGB_COLORS,
			SRCCOPY);				//该函数将DIB矩形中区域内像素使用的颜色数据拷贝到指定的目标矩形中
	}
	
}
//数据偏移量
void CImageProc::GetPitch(int* pitch) 
{
	int Width;
	int nNumColor = pBIH->biBitCount;
	//1位；
	if (nNumColor == 1) {
		if (nWidth % 8 == 0) {
			Width = nWidth / 8;
		}
		else {
			Width = 1 + nWidth / 8;
 		}
		if (Width % 4 == 0) {
			*pitch = Width;
		}
		else {
			*pitch = Width + 4 - Width % 4;
		}
	}
	//2位；
	else if (nNumColor == 2)
	{
		if (nWidth % 4 == 0) {
			Width = nWidth / 4;
		}
		else {
			Width = 1 + nWidth / 4;
		}

		if (Width % 4 == 0) {
			*pitch = Width;
		}
		else {
			*pitch = Width + 4 - Width % 4;
		}
	}
	//4位；
	else if (nNumColor == 4) 
	{
		if (nWidth % 2 == 0) {            
			Width = nWidth / 2;
		}
		else {
			Width = 1 + nWidth / 2;
		}

		if (Width % 4 == 0) {
			*pitch = Width;
		}
		else {
			*pitch = Width + 4 - Width % 4;
		}
	}
	//8位；
	else if (nNumColor == 8) {
		if (nWidth % 4 == 0) {
			*pitch = nWidth;
		}
		else {
			*pitch = nWidth + 4 - nWidth % 4;
		}
	}
	//16位；
	else if (nNumColor == 16) {
		*pitch = (nWidth + nWidth % 2) * 2;
	}
	//24位；
	else if (nNumColor == 24) {
		if (nWidth % 4 == 0) {
			*pitch = 3 * nWidth;
		}
		else {
			*pitch = nWidth * 3 + (4 - (3 * nWidth) % 4);
		}
	}
	//32位；
	else if (nNumColor == 32) //无需补齐
	{
		*pitch = 4 * nWidth;
	}
}

void CImageProc::GetNewPitch(int* pitch)
{
	int Width = 0;
	int NNumColor = npBIH->biBitCount;
	if (NNumColor == 24) 
	{
		if (nWidth % 4 == 0) {
			*pitch = 3 * nWidth;
		}
		else {
			*pitch = nWidth * 3 + (4 - (3 * nWidth) % 4);
		}
	}
}

void CImageProc::GetColor(CClientDC* dc, long x, long y) //long形式
{
	int pitch;
	GetPitch(&pitch);
	UCHAR r, g, b;
	//1位
	if (nNumColors == 1) {
		int a;
		a = x % 8;//注意坐标转换，何处为原点？
		r = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 8]) >> (7 - a)) & (0x01)].rgbRed;
		g = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 8]) >> (7 - a)) & (0x01)].rgbGreen;
		b = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 8]) >> (7 - a)) & (0x01)].rgbBlue;
		//每次取一个字节，第7位到第0位顺序读取，每个只有一位
	}
	//2位
	else if (nNumColors == 2) {
		int a;
		a = x % 4;
		r = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 4]) >> (2 * (3 - a))) & (0x03)].rgbRed;
		g = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 4]) >> (2 * (3 - a))) & (0x03)].rgbGreen;
		b = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 4]) >> (2 * (3 - a))) & (0x03)].rgbBlue;
	}
	//4位
	else if (nNumColors == 4) {
		int a;
		a = x % 2;
		r = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 2]) >> (4 * (1 - a))) & (0x0f)].rgbRed;
		g = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 2]) >> (4 * (1 - a))) & (0x0f)].rgbGreen;
		b = pQUAD[((pBits[(nHeight - 1 - y) * pitch + x / 2]) >> (4 * (1 - a))) & (0x0f)].rgbBlue;
		//每次取1个字节，读取四位，0x0f
	}
	//8位
	else if (nNumColors == 8) {
		r = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbRed;
		g = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbGreen;
		b = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbBlue;
	}
	//16位
	else if (nNumColors == 16) {
		if (pBIH->biCompression == BI_RGB) 
		{//555格式
			r = ((pBits[(nHeight - 1 - y) * pitch + x * 2 + 1] << 1) >> 3) * (0xff) / (0x1f);
			g = ((((pBits[(nHeight - 1 - y) * pitch + x * 2 + 1] << 6) & 0xFF) >> 3) + (pBits[(nHeight - 1 - y) * pitch + x * 2] >> 5)) * (0xff) / (0x1f);
			b = (pBits[(nHeight - 1 - y) * pitch + x * 2] & 0x1F) * (0xff) / (0x1f);
			//注意处理的时候要在前一次操作的上面加一对括号，右移操作自动增长为两字节，只截取低位一字节数据
		}
		else if (pBIH->biCompression == BI_BITFIELDS) 
		{//555或565
			int rMask;
			memcpy(&rMask, pBits - sizeof(DWORD) * 4, sizeof(DWORD));//位图数据区域前存在一个RGB掩码的描述，是3个DWORD值,读取掩码值；

			if (rMask == 0x7C00)//555
			{
				// 555下每个颜色最多到0x1F
				r = ((pBits[(nHeight - 1 - y) * pitch + x * 2 + 1] << 1) >> 3) * (0xff) / (0x1f);
				g = ((((pBits[(nHeight - 1 - y) * pitch + x * 2 + 1] << 6) & 0xFF) >> 3) + (pBits[(nHeight - 1 - y) * pitch + x * 2] >> 5)) * (0xff) / (0x1f);
				b = (pBits[(nHeight - 1 - y) * pitch + x * 2] & 0x1F) * (0xff) / (0x1f);
			}
			else if (rMask == 0xF800)//565
			{
				
				r = ((pBits[(nHeight - 1 - y) * pitch + 2 * x + 1] >> 3) & (0x1f)) * (0xff) / (0x1f);
				g = (((pBits[(nHeight - 1 - y) * pitch + 2 * x + 1] << 3) & (0x3f)) + ((pBits[(nHeight - 1 - y) * pitch + 2 * x] >> 5) & (0x0f))) * (0xff) / (0x3f);
				//最大的绿色分量0x3F
				b = (pBits[(nHeight - 1 - y) * pitch + 2 * x] & (0x1f)) * (0xff) / (0x1f);
			}
		}
	}
	//24位
	else if (nNumColors == 24) 
	{
		r = pBits[(nHeight - 1 - y) * pitch + 3 * x + 2];
		g = pBits[(nHeight - 1 - y) * pitch + 3 * x + 1];
		b = pBits[(nHeight - 1 - y) * pitch + 3 * x];
		//注意rgb分量的存储是颠倒的
	}
	//32位
	else if (nNumColors == 32) 
	{
		r = pBits[(nHeight - 1 - y) * pitch + 4 * x + 2];
		g = pBits[(nHeight - 1 - y) * pitch + 4 * x + 1];
		b = pBits[(nHeight - 1 - y) * pitch + 4 * x];
	}

	CString pos, col, pix;
	col.Format(_T("GetColor函数：R=%d,G=%d,B=%d"), r, g, b);
	COLORREF rgb = dc->GetPixel(x, y);
	int R = GetRValue(rgb);
	int G = GetGValue(rgb);
	int B = GetBValue(rgb);
	pos.Format(_T("point.x=%d,point.y=%d"), x, y);
	pix.Format(_T("Getpixel函数：R=%d,G=%d,B=%d"), R, G, B);

	dc->TextOut(x, y, pos);
	dc->TextOut(x, y + 20, col);
	dc->TextOut(x, y + 40, pix);
}

void CImageProc::ShowHistroRGB(int Red[], int Green[], int Blue[],
	double RedRatio[], double GreenRatio[], double BlueRatio[],
	int nNumColors,int nWidth,int nHeight, BITMAPINFOHEADER* pBIH,BYTE* pBits,RGBQUAD* pQUAD)
{
	// TODO: 在此处添加实现代码.
	int pitch;
	GetPitch(&pitch);
	int x = 0, y = 0;								//循环坐标
	int r = 0, g = 0, b = 0;						//像素值
	int i = 0, j = 0;								//循环计数
	int numRed = 0, numGreen = 0, numBlue = 0;		//像素总数

	double bluerate[256], redrate[256], greenrate[256];

	for (i = 0; i < 256; i++)				//初始数组清零
	{
		Red[i] = Green[i] = Blue[i] = 0;
	}

	switch (nNumColors)						//判断位图位数，执行不同的RGB处理
	{
	case 8:
		for (y = 0; y < nHeight; y++)					//统计RGB像素数
		{
			for (x = 0; x < nWidth; x++)
			{
				r = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbRed;
				Red[r]++;

				g = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbGreen;
				Green[g]++;

				b = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbBlue;
				Blue[b]++;
			}
		}
		break;
	case 16:
		if (pBIH->biCompression == BI_RGB)
		{//555格式
			for (y = 0; y < nHeight; y++)
			{
				for (x = 0; x < nWidth; x++)
				{
					r = ((pBits[(nHeight - 1 - y) * pitch + x * 2 + 1] << 1) >> 3) * (0xff) / (0x1f);
					Red[r]++;

					g = ((((pBits[(nHeight - 1 - y) * pitch + x * 2 + 1] << 6) & 0xFF) >> 3) + (pBits[(nHeight - 1 - y) * pitch + x * 2] >> 5)) * (0xff) / (0x1f);
					Green[g]++;

					b = (pBits[(nHeight - 1 - y) * pitch + x * 2] & 0x1F) * (0xff) / (0x1f);
					Blue[b]++;
				}
			}
			//注意处理的时候要在前一次操作的上面加一对括号，右移操作自动增长为两字节，只截取低位一字节数据
		}
		else if (pBIH->biCompression == BI_BITFIELDS)
		{//555或565
			int rMask;
			memcpy(&rMask, pBits - sizeof(DWORD) * 4, sizeof(DWORD));//位图数据区域前存在一个RGB掩码的描述，是3个DWORD值,读取掩码值；

			if (rMask == 0x7C00)//555
			{
				// 555下每个颜色最多到0x1F
				for (y = 0; y < nHeight; y++)
				{
					for (x = 0; x < nWidth; x++)
					{
						r = ((pBits[(nHeight - 1 - y) * pitch + x * 2 + 1] << 1) >> 3) * (0xff) / (0x1f);
						Red[r]++;

						g = ((((pBits[(nHeight - 1 - y) * pitch + x * 2 + 1] << 6) & 0xFF) >> 3) + (pBits[(nHeight - 1 - y) * pitch + x * 2] >> 5)) * (0xff) / (0x1f);
						Green[g]++;

						b = (pBits[(nHeight - 1 - y) * pitch + x * 2] & 0x1F) * (0xff) / (0x1f);
						Blue[b]++;
					}
				}
			}
			else if (rMask == 0xF800)//565
			{
				for (y = 0; y < nHeight; y++)
				{
					for (x = 0; x < nWidth; x++)
					{
						r = ((pBits[(nHeight - 1 - y) * pitch + 2 * x + 1] >> 3) & (0x1f)) * (0xff) / (0x1f);
						Red[r]++;

						g = (((pBits[(nHeight - 1 - y) * pitch + 2 * x + 1] << 3) & (0x3f)) + ((pBits[(nHeight - 1 - y) * pitch + 2 * x] >> 5) & (0x0f))) * (0xff) / (0x3f);
						Green[g]++;
						//最大的绿色分量0x3F

						b = (pBits[(nHeight - 1 - y) * pitch + 2 * x] & (0x1f)) * (0xff) / (0x1f);
						Blue[b]++;
					}
				}
				
			}
		}

		break;
	case 24:
		for (y = 0; y < nHeight; y++)
		{
			for (x = 0; x < nWidth; x++)
			{
				r = pBits[(nHeight - 1 - y) * pitch + 3 * x + 2];
				Red[r]++;

				g = pBits[(nHeight - 1 - y) * pitch + 3 * x + 1];
				Green[g]++;

				b = pBits[(nHeight - 1 - y) * pitch + 3 * x];
				Blue[b]++;
			}
		}
		break;
	}

	for (i = 0; i < 256; i++)						//计算RGB像素占比
	{
		redrate[i] = Red[i] / (float)(nWidth * nHeight);
		greenrate[i] = Green[i] / (float)(nWidth * nHeight);	
		bluerate[i] = Blue[i] / (float)(nWidth * nHeight);
	}

	for (i = 0; i < 256; i++)						//计算均衡化后的灰度级数(整数)
	{
		for (j = 0; j <= i; j++)
		{
			RedRatio[i] += redrate[j];
			GreenRatio[i] += greenrate[j];
			BlueRatio[i] += bluerate[j];
		}
		RedRatio[i] = round(RedRatio[i] * 255);
		GreenRatio[i] = round(GreenRatio[i] * 255);
		BlueRatio[i] = round(BlueRatio[i] * 255);
	}
	
}


void CImageProc::Min_MaxRGB(int* RedMax, int* RedMin, int* GreenMax, int* GreenMin, int* BlueMax, int* BlueMin, BYTE* pBits)
{
	// TODO: 在此处添加实现代码.
	int pitch;
	GetPitch(&pitch);
	*RedMax = *GreenMax = *BlueMax = 0;
	*RedMin = *GreenMin = *BlueMin = 255;
	int r, g, b;

	int x = 0, y = 0;
	for (y = 0; y < nHeight; y++)		//八位
	{
		for (x = 0; x < nWidth; x++)
		{
			r = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbRed;
			if (r > *RedMax)
				*RedMax = r;
			else if (r < *RedMin)
				*RedMin = r;

			g = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbGreen;
			if (g > *GreenMax)
				*GreenMax = g;
			else if (g < *GreenMin)
				*GreenMin = g;

			b = pQUAD[pBits[(nHeight - 1 - y) * pitch + x]].rgbBlue;
			if (b > *BlueMax)
				*BlueMax = b;
			else if (b < *BlueMin)
				*BlueMin = b;
		}
	}
}

void CImageProc::LinearTransformation(BYTE* pBits, int* RedMax, int* RedMin, int* GreenMax, int* GreenMin, int* BlueMax, int* BlueMin)
{
	// TODO: 在此处添加实现代码.
	double k0;
	k0 = 255.0 / ((double)*RedMax - *RedMin);
	int x, y;
	int pitch;
	GetPitch(&pitch);
	pBits_Line = new BYTE[pitch * (double)nHeight + 10];

	for (y = 0; y < nHeight; y++)
	{
		for (x = 0; x < nWidth; x++)
		{
			pBits_Line[(nHeight - 1 - y) * pitch + x] = k0 * (pBits[(nHeight - 1 - y) * pitch + x] - (double)*RedMin);
		}
	}
}

void CImageProc::GlobalHistogramProc(double RedRatio[], double GreenRatio[], double BlueRatio[], BYTE* pBits)
{
	// TODO: 在此处添加实现代码.
	int x = 0, y = 0;
	int numRed = 0, numGreen = 0, numBlue = 0;

	int pitch;
	GetPitch(&pitch);

	pBits_Global = new BYTE[pitch * nHeight + 10];		//调用新的索引值更改数据区内灰度值
	for (y = 0; y < nHeight; y++)
	{
		for (x = 0; x < nWidth; x++)
		{
			pBits_Global[(nHeight - 1 - y) * pitch + x] = (BYTE)RedRatio[pBits[(nHeight - 1 - y) * pitch + x]];//原本位置的灰度值改为均衡后的灰度值
		}
	}

}

void CImageProc::LocalHistogramProc(int Red[], int Green[], int Blue[], BYTE* pBits)
{
	// TODO: 在此处添加实现代码.
	int i;
	double redrate[256], greenrate[256], bluerate[256];

	for (i = 0; i < 256; i++)							//计算RGB像素占比
	{
		redrate[i] = Red[i] / (float)(nWidth * nHeight);
		greenrate[i] = Green[i] / (float)(nWidth * nHeight);
		bluerate[i] = Blue[i] / (float)(nWidth * nHeight);
	}

	//全局平均灰度
	double mean_global = 0.0;
	for (i = 0; i < 256; i++)
	{
		mean_global += (redrate[i] * i);
	}

	//全局方差
	double var_global = 0.0;
	for (i = 0; i < 256; i++)
	{
		var_global += (pow((i - mean_global), 2) * redrate[i]);
	}

	//全局标准差
	double std_global = sqrt(var_global);

	//局部信息
	double mean_local = 0.0;	//局部均值，
	double std_local = 0.0;		//局部标准差
	double var_local = 0.0;		//局部方差
	double NumRGB_Local[256];	//局部RGB
	int r = 0, g = 0, b = 0;	//临时灰度值

	//初始化系数
	double k0 = 0.0;			//均值比较系数k0，k1
	double k1 = 0.25;
	double k2 = 0.0;			//标准差比较系数k2，k3
	double k3 = 0.1;
	double C = 22.8;			//像素值扩大倍数
	int size = 25;				//核的宽度

	int pitch;
	GetPitch(&pitch);
	pBits_Local = new BYTE[pitch * (double)nHeight];
	
	//size×size核的移动及计算
	for (int y = size / 2; y < nHeight - size / 2; y++)
	{
		for (int x = size / 2; x < nWidth - size / 2; x++)
		{
			for (int i = 0; i < 256; i++)							//局部灰度值数组初始化为零
				NumRGB_Local[i] = 0.0;

			mean_local = 0.0;										//统计信息初始化
			std_local = 0.0;
			var_local = 0.0;

			for (int j = y - size / 2; j <= y + size / 2; j++)			//获得核区域内的RGB灰度值
			{
				for (int i = x - size / 2; i <= x + size / 2; i++)
				{
					//八位灰度图的R=G=B，仅用r表示即可
					r = pQUAD[pBits[(nHeight - 1 - j) * pitch + i]].rgbRed;
					NumRGB_Local[r]++;
				}
			}

			//*************计算统计信息****************
			for (i = 0; i < 256; i++)								//转换为RGB占比
				NumRGB_Local[i] /= (float)((double)size * (double)size);

			//计算局部平均灰度
			for (i = 0; i < 256; i++)
				mean_local += (NumRGB_Local[i] * i);

			//计算局部方差、标准差
			for (i = 0; i < 256; i++)
				var_local += (i - mean_local)* (i - mean_local) * NumRGB_Local[i];
			std_local = sqrt(var_local);

			//************均值、标准差比较并替换************
			if (mean_local > k0 * mean_global && mean_local<k1 * mean_global && std_local>k2 * std_global && std_local < k3 * std_global)
			{
				pBits_Local[(nHeight - 1 - y) * pitch + x] = (BYTE)pBits[(nHeight - 1 - y) * pitch + x] * C;
			}
			else
				pBits_Local[(nHeight - 1 - y) * pitch + x] = (BYTE)pBits[(nHeight - 1 - y) * pitch + x];

		}

	}

}


void CImageProc::HistogramSpecification(double RedRatio[], double GreenRatio[], double BlueRatio[],
	double nRedRatio[], double nGreenRatio[], double nBlueRatio[])
{
	// TODO: 在此处添加实现代码.
	int pitch;
	GetNewPitch(&pitch);

	npBits = new BYTE[pitch * (double)nHeight + 10];
	if (nNumColors == 24) {
		int redMapArray[256] = { 0 };
		int greenMapArray[256] = { 0 };
		int blueMapArray[256] = { 0 };

		//通过映射关系建立MapArray
		//红色映射表
		double temp_R;
		for (int i = 0; i < 256; i++) {
			int map_R = 0;
			double min_R = 5.0;
			for (int j = 0; j < 256; j++) {
				temp_R = fabs(RedRatio[i] - nRedRatio[j]);
				if (temp_R < min_R) {
					min_R = temp_R;
					map_R = j;
				}
			}
			redMapArray[i] = map_R;
		}

		//绿色映射表
		double temp_G;
		for (int i = 0; i < 256; i++) {
			int map_G = 0;
			double min_G = 5.0;
			for (int j = 0; j < 256; j++) {
				temp_G = fabs(GreenRatio[i] - nGreenRatio[j]);
				if (temp_G < min_G) {
					min_G = temp_G;
					map_G = j;
				}
			}
			greenMapArray[i] = map_G;
		}

		//蓝色映射表
		double temp_B;
		for (int i = 0; i < 256; i++) {
			int map_B = 0;
			double min_B = 5.0;
			for (int j = 0; j < 256; j++) {
				temp_B = fabs(BlueRatio[i] - nBlueRatio[j]);
				if (temp_B < min_B) {
					min_B = temp_B;
					map_B = j;
				}
			}
			blueMapArray[i] = map_B;
		}
		//更新原图的RGB值
		for (int x = 0; x < nWidth; x++) {
			for (int y = 0; y < nHeight; y++) {
				npBits[(nHeight - 1 - y) * pitch + 3 * x + 2] =
					redMapArray[pBits[(nHeight - 1 - y) * pitch + 3 * x + 2]];
				npBits[(nHeight - 1 - y) * pitch + 3 * x + 1] =
					greenMapArray[pBits[(nHeight - 1 - y) * pitch + 3 * x + 1]];
				npBits[(nHeight - 1 - y) * pitch + 3 * x] =
					blueMapArray[pBits[(nHeight - 1 - y) * pitch + 3 * x]];
			}
		}

	}

}


void CImageProc::AddSaltPepperNoise()
{
	//获取编辑控件内输入的数值
	PepperNoiseDlg pepper;
	if(pepper.DoModal()==IDOK){}
	double SNR = pepper.noiseSNR;

	int pitch;
	GetPitch(&pitch);
	pBits_Noise = new BYTE[pitch * (double)nHeight];
	//复制原图片内容
	memcpy(pBits_Noise, pBits, (double)pitch * nHeight);
	//噪声相关数据
	int PictureSize = nWidth * nHeight;
	int AddNum = (1 - SNR) * PictureSize;

	if (nNumColors == 8)
	{
		for (int i = 0; i < AddNum; i++)
		{
			int x = ((double)(rand()) / RAND_MAX) * nWidth;			//随机获取x坐标
			int y = ((double)(rand()) / RAND_MAX) * nHeight;		//随机获取y坐标
			int r = (int)rand();									//随机获取一个数
			//判断奇偶
			if (r % 2 == 0) {
				pBits_Noise[(nHeight - 1 - y) * pitch + x] = 255;
			}
			else {
				pBits_Noise[(nHeight - 1 - y) * pitch + x] = 0;
			}
		}
	}
	else if (nNumColors == 24)
	{
		for (int i = 0; i < AddNum; i++) 
		{
			int x = ((double)(rand()) / RAND_MAX) * nWidth;
			int y = ((double)(rand()) / RAND_MAX) * nHeight;
			int r = (int)rand();

			//红色分量
			if (r % 2 == 0)
			{
				pBits_Noise[(nHeight - 1 - y) * pitch + x * 3 + 2] = 255;
			}
			else 
			{
				pBits_Noise[(nHeight - 1 - y) * pitch + x * 3 + 2] = 0;
			}
			//绿色分量
			x = ((double)(rand()) / RAND_MAX) * nWidth;
			y = ((double)(rand()) / RAND_MAX) * nHeight;
			r = (int)rand();
			if (r % 2 == 0) 
			{
				pBits_Noise[(nHeight - 1 - y) * pitch + x * 3 + 1] = 255;
			}
			else 
			{
				pBits_Noise[(nHeight - 1 - y) * pitch + x * 3 + 1] = 0;
			}
			//蓝色分量
			x = ((double)(rand()) / RAND_MAX) * nWidth;
			y = ((double)(rand()) / RAND_MAX) * nHeight;
			r = (int)rand();
			if (r % 2 == 0) 
			{
				pBits_Noise[(nHeight - 1 - y) * pitch + x * 3] = 255;
			}
			else 
			{
				pBits_Noise[(nHeight - 1 - y) * pitch + x * 3] = 0;
			}
		}
	}
}


void CImageProc::AddImpulseNoise()
{
	// TODO: 在此处添加实现代码.
	ImpulseNoiseDlg impulse;
	if (impulse.DoModal() == IDOK){}
	double SNR = impulse.impulseSNR;

	//噪声相关数据
	int PictureSize = nWidth * nHeight;
	int AddNum = (1 - SNR) * PictureSize;

	int pitch;
	GetPitch(&pitch);
	pBits_Noise = new BYTE[pitch * (double)nHeight];
	//复制原图片内容
	memcpy(pBits_Noise, pBits, pitch * (double)nHeight);
	if (nNumColors == 8)
	{
		for (int i = 0; i < AddNum; i++)
		{
			int x = ((double)(rand()) / RAND_MAX) * nWidth;			//随机获取x坐标
			int y = ((double)(rand()) / RAND_MAX) * nHeight;		//随机获取y坐标
			pBits_Noise[(nHeight - 1 - y) * pitch + x] = (int)(rand() % 256);
		}
	}
	else if (nNumColors == 24)
	{
		for (int i = 0; i < AddNum; i++)
		{
			int x = ((double)(rand()) / RAND_MAX) * nWidth;
			int y = ((double)(rand()) / RAND_MAX) * nHeight;
			//红色分量
			pBits_Noise[(nHeight - 1 - y) * pitch + x * 3 + 2] = int(rand() % 256);
			//绿色分量
			pBits_Noise[(nHeight - 1 - y) * pitch + x * 3 + 1] = int(rand() % 256);
			//蓝色分量
			pBits_Noise[(nHeight - 1 - y) * pitch + x * 3] = int(rand() % 256);
		}
	}
}


void CImageProc::AddGaussianNoise()
{
	// TODO: 在此处添加实现代码.
	GaussianNoiseDlg gaussian;
	if (gaussian.DoModal() == IDOK) {}

	double mu = gaussian.mean;			//均值
	double sigma = gaussian.var;		//方差
	double k = gaussian.k;				//K值，强度
	
	int pitch; GetPitch(&pitch);
	pBits_Noise = new BYTE[pitch * (double)nHeight + 2];
	//复制原图片内容
	memcpy(pBits_Noise, pBits, pitch * (double)nHeight);
	int temp;
	if (nNumColors == 8)
	{
		for (int y = 0; y < nHeight; y++)
		{
			for (int x = 0; x < nWidth; x++)
			{
				temp = pBits[(nHeight - 1 - y) * pitch + x] + int(k * generateGaussianNoise(mu, sigma));
				if (temp > 255)
				{
					pBits_Noise[(nHeight - 1 - y) * pitch + x] = 255;
				}
				else if (temp < 0)
				{
					pBits_Noise[(nHeight - 1 - y) * pitch + x] = 0;
				}
				else
				{
					pBits_Noise[(nHeight - 1 - y) * pitch + x] = temp;
				}
			}
		}
	}
	else if (nNumColors == 24)
	{

		for (int y = 0; y < nHeight; y++)
		{
			for (int x = 0; x < nWidth; x++)
			{
				temp = pBits[(nHeight - 1 - y) * pitch + x] + int(k * generateGaussianNoise(mu, sigma));
				if (temp > 255)
				{
					pBits_Noise[(nHeight - 1 - y) * pitch + x] = 255;
					pBits_Noise[(nHeight - 1 - y) * pitch + x + 1] = 255;
					pBits_Noise[(nHeight - 1 - y) * pitch + x + 2] = 255;
				}
				else if (temp < 0)
				{
					pBits_Noise[(nHeight - 1 - y) * pitch + x] = 0;
					pBits_Noise[(nHeight - 1 - y) * pitch + x + 1] = 0;
					pBits_Noise[(nHeight - 1 - y) * pitch + x + 2] = 0;
				}
				else
				{
					pBits_Noise[(nHeight - 1 - y) * pitch + x] = temp;
					pBits_Noise[(nHeight - 1 - y) * pitch + x + 1] = temp;
					pBits_Noise[(nHeight - 1 - y) * pitch + x + 2] = temp;
				}
			}
		}
	}
}

double CImageProc::generateGaussianNoise(double mu, double sigma)
{
	// TODO: 在此处添加实现代码.
	static double V1, V2, S;
	static int phase = 0;
	double X;
	double U1, U2;
	if (phase == 0) {
		do {
			U1 = (double)rand() / RAND_MAX;
			U2 = (double)rand() / RAND_MAX;

			V1 = 2 * U1 - 1;
			V2 = 2 * U2 - 1;
			S = V1 * V1 + V2 * V2;
		} while (S >= 1 || S == 0);

		X = V1 * sqrt(-2 * log(S) / S);
	}
	else {
		X = V2 * sqrt(-2 * log(S) / S);
	}
	phase = 1 - phase;
	return mu + sigma * X;
}


void CImageProc::MeanFiltering(BYTE* pBits)
{
	// TODO: 在此处添加实现代码.
	MeanFilterDlg mean;
	if (mean.DoModal() == IDOK) {

	}
	int size = mean.size_mean;
	int pitch; 
	GetPitch(&pitch);
	pBits_Mean = new BYTE[pitch * (double)nHeight];

	if (nNumColors == 8)
	{
		for (int i = size / 2; i < nHeight - size / 2 - 1; i++)
		{
			for (int j = size / 2; j < nWidth - size / 2 - 1; j++)
			{
				//进入循环前进行初始化
				int sum = 0; int newpixel = 0;
				for (int p = j - size / 2; p < j + size / 2 + 1; p++)
				{

					for (int q = i - size / 2; q < i + size / 2 + 1; q++)
					{
						sum = sum + pBits[(nHeight - 1 - q) * pitch + p];
					}
				}
				newpixel = sum / (size * size);
				pBits_Mean[(nHeight - 1 - i) * pitch + j] = newpixel;
			}
		}
	}
	else if (nNumColors == 24)
	{
		for (int i = size / 2; i < nHeight - size / 2 - 1; i++)
		{
			for (int j = size / 2; j < nWidth - size / 2 - 1; j++)
			{
				//进入循环前进行初始化
				int redsum = 0; int newredpixel = 0;
				int greensum = 0; int newgreenpixel = 0;
				int bluesum = 0; int newbluepixel = 0;
				for (int p = j - size / 2; p < j + size / 2 + 1; p++)
				{

					for (int q = i - size / 2; q < i + size / 2 + 1; q++)
					{
						redsum = redsum + pBits[(nHeight - 1 - q) * pitch + p * 3 + 2];
						greensum = greensum + pBits[(nHeight - 1 - q) * pitch + p * 3 + 1];
						bluesum = bluesum + pBits[(nHeight - 1 - q) * pitch + p * 3];
					}
				}
				newredpixel = redsum / (size * size);
				pBits_Mean[(nHeight - 1 - i) * pitch + 3 * j + 2] = newredpixel;
				newgreenpixel = bluesum / (size * size);
				pBits_Mean[(nHeight - 1 - i) * pitch + 3 * j + 1] = newgreenpixel;
				newbluepixel = bluesum / (size * size);
				pBits_Mean[(nHeight - 1 - i) * pitch + 3 * j] = newbluepixel;
			}
		}
	}

}

void CImageProc::QuickSort(int a[], int low, int high)
{
	//判断是否满足排序条件，递归的终止条件
	if (low < high)  
	{
		//把待排序数组元素的第一个和最后一个下标分别赋值给i,j，使用i,j进行排序；
		int i = low, j = high;  
		//将待排序数组的第一个元素作为哨兵，将数组划分为大于哨兵以及小于哨兵的两部分
		int x = a[low];                                       
		while (i < j)
		{
			//从最右侧元素开始，如果比哨兵大，那么它的位置就正确，然后判断前一个元素，直到不满足条件
			while (i < j && a[j] >= x) j--;  
			//把不满足位次条件的那个元素值赋值给第一个元素，（也即是哨兵元素，此时哨兵已经保存在x中，不会丢失）并把i的加1
			if (i < j) a[i++] = a[j];   
			//换成左侧下标为i的元素开始与哨兵比较大小，比其小，那么它所处的位置就正确，然后判断后一个，直到不满足条件
			while (i < j && a[i] <= x) i++; 
			//把不满足位次条件的那个元素值赋值给下标为j的元素，（下标为j的元素已经保存到前面，不会丢失）并把j的加1
			if (i < j) a[j--] = a[i];  
		}
		//完成一次排序，把哨兵赋值到下标为i的位置，即前面的都比它小，后面的都比它大
		a[i] = x;   
		//递归进行哨兵前后两部分元素排序 ， low,high的值不发生变化，i处于中间
		QuickSort(a, low, i - 1);  
		QuickSort(a, i + 1, high);
	}
}


void CImageProc::MedianFiltering(BYTE* pBits)
{
	MedianFliterDlg median;
	if (median.DoModal() == IDOK) {

	}
	int size = median.size_median;

	int pitch;	GetPitch(&pitch);
	pBits_Median = new BYTE[pitch * (double)nHeight];

	if (nNumColors == 8)
	{
		for (int i = size / 2; i < nHeight - size / 2 - 1; i++)
		{
			for (int j = size / 2; j < nWidth - size / 2 - 1; j++)
			{
				//进入循环前进行初始化
				int* a;
				a = new int[(double)size * size + 10];
				int index = 0;
				for (int p = j - size / 2; p < j + size / 2 + 1; p++)
				{

					for (int q = i - size / 2; q < i + size / 2 + 1; q++)
					{
						a[index] = pBits[(nHeight - 1 - q) * pitch + p];
						index++;
					}
				}
				QuickSort(a, 0, size * size);
				pBits_Median[(nHeight - 1 - i) * pitch + j] = a[(index - 1) / 2];
			}
		}
	}
	else if (nNumColors == 24)
	{
		int* reda, * greena, * bluea;
		reda = new int[(double)size * size];
		greena = new int[(double)size * size];
		bluea = new int[(double)size * size];
		for (int i = size / 2; i < nHeight - size / 2 - 1; i++)
		{
			for (int j = size / 2; j < nWidth - size / 2 - 1; j++)
			{
				//进入循环前进行初始化
				
				int index = 0;

				for (int p = j - size / 2; p < j + size / 2 + 1; p++)
				{

					for (int q = i - size / 2; q < i + size / 2 + 1; q++)
					{
						reda[index] = pBits[(nHeight - 1 - q) * pitch + p * 3 + 2];
						greena[index] = pBits[(nHeight - 1 - q) * pitch + p * 3 + 1];
						bluea[index] = pBits[(nHeight - 1 - q) * pitch + p * 3];
						index++;
					}
				}
				QuickSort(reda, 0, size * size);
				QuickSort(greena, 0, size * size);
				QuickSort(bluea, 0, size * size);
				pBits_Median[(nHeight - 1 - i) * pitch + 3 * j + 2] = reda[(index - 1) / 2];
				pBits_Median[(nHeight - 1 - i) * pitch + 3 * j + 1] = greena[(index - 1) / 2];
				pBits_Median[(nHeight - 1 - i) * pitch + 3 * j] = bluea[(index - 1) / 2];
				
			}
		}
	}

}


void CImageProc::MaxFiltering(BYTE* pBits)
{
	MaxFilterDlg max;
	if (max.DoModal() == IDOK) {

	}
	int size = max.size_max;

	int pitch; GetPitch(&pitch);
	pBits_Max = new BYTE[pitch * nHeight];

	if (nNumColors == 8)
	{
		for (int i = size / 2; i < nHeight - size / 2 - 1; i++)
		{
			for (int j = size / 2; j < nWidth - size / 2 - 1; j++)
			{
				//进入循环前进行初始化
				int* a;
				a = new int[(double)size * size];
				int index = 0;
				for (int p = j - size / 2; p < j + size / 2 + 1; p++)
				{

					for (int q = i - size / 2; q < i + size / 2 + 1; q++)
					{
						a[index] = pBits[(nHeight - 1 - q) * pitch + p];
						index++;
					}
				}
				QuickSort(a, 0, size * size);
				pBits_Max[(nHeight - 1 - i) * pitch + j] = a[index - 1];
			}
		}
	}
	else if (nNumColors == 24)
	{
		
		for (int i = size / 2; i < nHeight - size / 2 - 1; i++)
		{
			for (int j = size / 2; j < nWidth - size / 2 - 1; j++)
			{
				//进入循环前进行初始化
				int* reda, * greena, * bluea;
				reda = new int[(double)size * size + 10];
				greena = new int[(double)size * size + 10];
				bluea = new int[(double)size * size + 10];
				
				int index = 0;

				for (int p = j - size / 2; p < j + size / 2 + 1; p++)
				{

					for (int q = i - size / 2; q < i + size / 2 + 1; q++)
					{
						reda[index] = pBits[(nHeight - 1 - q) * pitch + p * 3 + 2];
						greena[index] = pBits[(nHeight - 1 - q) * pitch + p * 3 + 1];
						bluea[index] = pBits[(nHeight - 1 - q) * pitch + p * 3];
						index++;
					}
				}
				QuickSort(reda, 0, size * size);
				QuickSort(greena, 0, size * size);
				QuickSort(bluea, 0, size * size);
				pBits_Max[(nHeight - 1 - i) * pitch + 3 * j + 2] = reda[index - 1];
				pBits_Max[(nHeight - 1 - i) * pitch + 3 * j + 1] = greena[index - 1];
				pBits_Max[(nHeight - 1 - i) * pitch + 3 * j] = bluea[index - 1];
			}
		}
	}
}

//直接获得sobel算子的值
void CImageProc::GetSobelArrary(int size, int ax[], int ay[])
{
	// TODO: 在此处添加实现代码.
	if (size == 3)
	{
		for (int i = 0; i < 9; i++)
		{
			ax[i] = 0;
			ay[i] = 0;
		}
		ax[0] = -1; ax[3] = -2; ax[6] = -1;
		ax[2] = 1; ax[5] = 2; ax[8] = 1;
		ay[0] = -1; ay[1] = -2; ay[3] = -1;
		ay[6] = 1; ay[7] = 2; ay[8] = 1;
	}
	else if (size == 5)
	{
		for (int i = 0; i < 25; i++)
		{
			ax[i] = 0;
			ay[i] = 0;
		}
		ax[0] = 1; ax[1] = 2; ax[2] = 0; ax[3] = -2; ax[4] = -1;
		ax[5] = 4; ax[6] = 8; ax[7] = 0; ax[8] = -8; ax[9] = -4;
		ax[10] = 6; ax[11] = 12; ax[12] = 0; ax[13] = -12; ax[14] = -6;
		ax[15] = 4; ax[16] = 8; ax[17] = 0; ax[18] = -8; ax[19] = -4;
		ax[20] = 1; ax[21] = 2; ax[22] = 0; ax[23] = -2; ax[24] = -1;

		ay[0] = 1; ay[1] = 4; ay[2] = 6; ay[3] = 4; ay[4] = 1;
		ay[5] = 2; ay[6] = 8; ay[7] = 12; ay[8] = 8; ay[9] = 2;
		ay[10] = 0; ay[11] = 0; ay[12] = 0; ay[13] = 0; ay[14] = 0;
		ay[15] = -2; ay[16] = -8; ay[17] = -12; ay[18] = -8; ay[19] = -2;
		ay[20] = -2; ay[21] = -8; ay[22] = -12; ay[23] = -8; ay[24] = -2;
	}
}

//sobel边缘检测
void CImageProc::SobelFilter(BYTE* pBits)
{
	SobelDlg sobel;
	if (sobel.DoModal() == IDOK)
	{}
	int size = sobel.size_sobel;

	//计算梯度
	int* gradx, * grady;
	gradx = new int[(double)size * size];
	grady = new int[(double)size * size];
	GetSobelArrary(size, gradx, grady);

	int pitch;	GetPitch(&pitch);
	pBits_Sobel = new BYTE[pitch * (double)nHeight];

	if (nNumColors == 8)
	{
		for (int i = size / 2; i < nHeight - size / 2 - 1; i++)
		{
			for (int j = size / 2; j < nWidth - size / 2 - 1; j++)
			{
				//进入循环前进行初始化
				int tempx = 0;
				int tempy = 0;
				int index = 0;
				for (int q = i - size / 2; q < i + size / 2 + 1; q++)
				{
					for (int p = j - size / 2; p < j + size / 2 + 1; p++)
					{
						tempx = tempx + pBits[(nHeight - 1 - q) * pitch + p] * gradx[index];
						tempy = tempy + pBits[(nHeight - 1 - q) * pitch + p] * grady[index];
						index++;
					}
				}
				//如果灰度值大于255，小于0时应该怎么选择？？？
				if (size == 3)
				{
					if ((abs(tempx) + abs(tempy)) > 256)
					{
						pBits_Sobel[(nHeight - 1 - i) * pitch + j] = 255;
					}
					else if ((abs(tempx) + abs(tempy)) < 0)
					{
						pBits_Sobel[(nHeight - 1 - i) * pitch + j] = 0;
					}
					else
					{
						pBits_Sobel[(nHeight - 1 - i) * pitch + j] = abs(tempx) + abs(tempy);
					}
				}
				else if (size == 5)
				{
					pBits_Sobel[(nHeight - 1 - i) * pitch + j] = abs(tempx) / 12 + abs(tempy) / 12;
				}
			}
		}
	}
}

void CImageProc::GetLaplaceArrary(int size, int a[])
{
	if (size == 3)
	{
		a[0] = -1; a[1] = -1; a[2] = -1; a[3] = -1;
		a[4] = 8;//具有正的中心系数
		a[5] = -1; a[6] = -1; a[7] = -1; a[8] = -1;
	}
}

void CImageProc::LaplaceFilter(BYTE* pBits)
{
	LaplaceFilterDlg laplace;
	if (laplace.DoModal() == IDOK) {
	}
	int size = laplace.size_laplace;

	int* a;
	a = new int[(double)size * size];
	GetLaplaceArrary(size, a);

	int pitch; GetPitch(&pitch);
	Laplace = new int[pitch * (double)nHeight];
	pBits_Laplace = new BYTE[pitch * (double)nHeight];

	for (int i = 0; i < pitch * nHeight; i++)
		Laplace[i] = 0;

	if (nNumColors == 8)
	{
		for (int i = size / 2; i < nHeight - size / 2 - 1; i++)
		{
			for (int j = size / 2; j < nWidth - size / 2 - 1; j++)
			{
				//进入循环前进行初始化
				int temp = 0;
				int index = 0;
				for (int q = i - size / 2; q < i + size / 2 + 1; q++)
				{
					for (int p = j - size / 2; p < j + size / 2 + 1; p++)
					{
						temp = temp + pBits[(nHeight - 1 - q) * pitch + p] * a[index];
						index++;
					}
				}
				//====================================================================================
				Laplace[(nHeight - 1 - i) * pitch + j] = temp;
			}
		}
	}
}

void CImageProc::LaplaceTurn(int* pBits)
{
	int max, min;
	int pitch;	GetPitch(&pitch);
	//计算原图像中的最大、最小灰度
	Max_Min_Laplace(pBits, &max, &min);

	//生成最小值为0的一幅图像
	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			pBits[(nHeight - 1 - y) * pitch + x] = pBits[(nHeight - 1 - y) * pitch + x] - min;
		}
	}
	//生成灰度值范围为0-255的图像
	//再次计算最小值归0后的图像中的最大灰度
	Max_Min_Laplace(pBits, &max, &min);
	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			pBits_Laplace[(nHeight - 1 - y) * pitch + x] = 255 * pBits[(nHeight - 1 - y) * pitch + x] / max;
		}
	}


}

void CImageProc::Max_Min_Laplace(int* pBits, int* max, int* min)
{	
	int max_temp = -2040;
	int min_temp = 2040;

	int pitch;	GetPitch(&pitch);

	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			if (pBits[(nHeight - 1 - y) * pitch + x] >= max_temp)
				max_temp = pBits[(nHeight - 1 - y) * pitch + x];
			else if (pBits[(nHeight - 1 - y) * pitch + x] <= min_temp)
				min_temp = pBits[(nHeight - 1 - y) * pitch + x];
		}
	}
	*max = max_temp;
	*min = min_temp;
}

BYTE* CImageProc::AddBmp(BYTE* pbits1, BYTE* pbits2)
{
	// TODO: 在此处添加实现代码.
	int pitch;		GetPitch(&pitch);
	BYTE* pBits_Add = new BYTE[pitch * (double)nHeight + 10];
	int* temp = new int[pitch * (double)nHeight + 10];

	int max = 0, min = 255;			//相加后图片灰度中的最大值最小值

	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			temp[(nHeight - 1 - y) * pitch + x] = pbits1[(nHeight - 1 - y) * pitch + x] +
				pbits2[(nHeight - 1 - y) * pitch + x];
			if (temp[(nHeight - 1 - y) * pitch + x] > max)
				max = temp[(nHeight - 1 - y) * pitch + x];
			if (temp[(nHeight - 1 - y) * pitch + x] < min)
				min = temp[(nHeight - 1 - y) * pitch + x];
		}
	}

	//灰度值放缩
	//Max_Min_Laplace(temp, &max, &min);
	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			//书上对于拉普拉斯锐化图像的基本方法即直接相加，故无需放缩，有需求时可以在此调整
			pBits_Add[(nHeight - 1 - y) * pitch + x] = temp[(nHeight - 1 - y) * pitch + x] * 255 / (max - min);
		}
	}

	return pBits_Add;
}

BYTE* CImageProc::MultiplyBmp(BYTE* pbits1, BYTE* pbits2)
{
	// TODO: 在此处添加实现代码.
	int pitch;		GetPitch(&pitch);
	BYTE* pBits_Multi = new BYTE[pitch * (double)nHeight + 10];
	int* temp = new int[pitch * (double)nHeight + 10];

	int max = 0, min = 255;			//相加后图片灰度中的最大值最小值

	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			temp[(nHeight - 1 - y) * pitch + x] = pbits1[(nHeight - 1 - y) * pitch + x] * pbits2[(nHeight - 1 - y) * pitch + x];
			if (temp[(nHeight - 1 - y) * pitch + x] > max)
				max = temp[(nHeight - 1 - y) * pitch + x];
			if (temp[(nHeight - 1 - y) * pitch + x] < min)
				min = temp[(nHeight - 1 - y) * pitch + x];
		}
	}

	//灰度值放缩
	//Max_Min_Laplace(temp, &max, &min);
	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			pBits_Multi[(nHeight - 1 - y) * pitch + x] = temp[(nHeight - 1 - y) * pitch + x] * 255 / (max - min);
		}
	}
	return pBits_Multi;
}

BYTE* CImageProc::gammaTrans(BYTE* pbits)
{
	// TODO: 在此处添加实现代码.
	gammaTransDlg gammaTrans;
	if (gammaTrans.DoModal() == IDOK) {
	}
	double r = gammaTrans.gamma;
	double c = gammaTrans.gamma_const;

	int pitch;		GetPitch(&pitch);
	BYTE* pBits_Gamma = new BYTE[pitch * (double)nHeight + 10];
	double* temp = new double[pitch * (double)nHeight + 20];

	int max = 0, min = 255;

	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			temp[(nHeight - 1 - y) * pitch + x] = pow(pbits[(nHeight - 1 - y) * pitch + x],r) * c;
			if (temp[(nHeight - 1 - y) * pitch + x] > max)
				max = temp[(nHeight - 1 - y) * pitch + x];
			if (temp[(nHeight - 1 - y) * pitch + x] < min)
				min = temp[(nHeight - 1 - y) * pitch + x];
		}
	}

	//灰度值放缩
	for (int y = 0; y < nHeight; y++)
	{
		for (int x = 0; x < nWidth; x++)
		{
			pBits_Gamma[(nHeight - 1 - y) * pitch + x] = (int)temp[(nHeight - 1 - y) * pitch + x] * 255 / (max - min);
		}
	}
	return pBits_Gamma;
}

//r为迭代次数，TD为时域数据，FD为频域数据，按照自然顺序输入时域数据
void CImageProc::FFT(complex<double>* TD, complex<double>* FD, int r)
{
	long count;		//傅里叶变换点数
	int i, j, k;
	int bfsize, p;
	double angle;	//角度
	complex<double>* W, * X1, * X2, * X;		//X1存时域，X2存频域，X临时变量，W为加权系数

	count = 1 << r;		//傅立叶变换点数

	//分配空间
	W = new complex<double>[count / 2];
	X1 = new complex<double>[count];
	X2 = new complex<double>[count];

	//计算加权系数W
	for (i = 0; i < count / 2; i++)
	{
		angle = -i * PI * 2 / count;
		W[i] = complex<double>(cos(angle), sin(angle));		//W[i]=A+jB
	}

	//将时域信息写入X1
	memcpy(X1, TD, sizeof(complex<double>) * count);

	//蝶形算法进行傅里叶变换
	for (k = 0; k < r; k++)					//第k级蝶形运算
	{
		for (j = 0; j < 1 << k; j++)		//第j级蝶形运算，共有1<<k次
		{
			bfsize = 1 << (r - k);			//bfsize点蝶形运算
			for (i = 0; i < bfsize / 2; i++)
			{
				p = j * bfsize;
				X2[i + p] = X1[i + p] + X1[i + p + bfsize / 2];
				X2[i + p + bfsize / 2] = (X1[i + p] - X1[i + p + bfsize / 2]) * W[i * (1 << k)];
			}
		}
		//交换X1（时域）和X2（频域），为下一次蝶形运算做准备
		X = X1;
		X1 = X2;
		X2 = X;
	}

	//对频域结果重新排序
	for (j = 0; j < count; j++)
	{
		p = 0;
		for (i = 0; i < r; i++)
		{
			if (j & (1 << i))
				p += 1 << (r - i - 1);
		}
		FD[j] = X1[p];
	}

	delete []W;
	delete []X1;
	delete []X2;
}

void CImageProc::IFFT(complex<double>* FD, complex<double>* TD, int r)
{
	long count;
	int i;
	complex<double>* X;

	count = 1 << r;
	X = new complex<double>[count+1];
	memcpy(X, FD, sizeof(complex<double>) * count);

	//求频域的共轭
	for (i = 0; i < count; i++)
	{
		X[i] = complex<double>(X[i].real(), -X[i].imag());
	}

	FFT(X, TD, r);

	//求时域的共轭
	for (i = 0; i < count; i++)
	{
		TD[i] = complex<double>(TD[i].real() / count, -TD[i].imag() / count);
	}

	delete []X;
	
}

//pBits:输入数据
//pBits_FFT:傅立叶变换后的输出数组
void CImageProc::Fourier(int pH, int pW, double* pBits, complex<double>* pBits_FFT)
{
	int pitch;
	GetPitch(&pitch);
	int width, height;
	double dTemp;			//暂存频域计算结果
	int x, y, i, j;				//循环变量

	width = 1 << pW;
	height = 1 << pH;

	complex<double>* TD = new complex<double>[width * height]();
	complex<double>* FD = new complex<double>[width * height]();


	//将图片信息按顺序写入时域复数数组中
	for (x = 0; x < nHeight; x++)
	{
		for (y = 0; y < pitch; y++)
		{
			TD[y + x * width] = complex<double>(pBits[(nHeight - 1 - x) * pitch + y], 0);
			TD[y + x * width] = complex<double>(TD[y + x * width].real() * pow(-1.0, x + y), 0);
		}
	}

	//y方向的傅里叶变换
	for (x = 0; x < height; x++)
	{
		FFT(&TD[width * x], &FD[width * x], pW);
	}

	//保存变换结果,将纵列转换为横行（坐标轴的转换）
	for (y = 0; y < height; y++)
	{
		for (x = 0; x < width; x++)
		{
			TD[y + x * height] = FD[x + y * width];
		}
	}

	//x方向的傅里叶变换
	for (y = 0; y < width; y++)
	{
		FFT(&TD[y * height], &FD[y * height], pH);
	}

	//将傅里叶变换结果写入外部数组中
	memcpy(pBits_FFT, FD, sizeof(complex<double>) * width * height);

	//频谱信息写入数据区中
	double max, min;
	
	double* num = new double[width * height];
	for (i = 0; i < width * height; i++)
		num[i] = sqrt(FD[i].real() * FD[i].real() + FD[i].imag() * FD[i].imag());

	Max_Min_FFT(num, &max, &min, height, width);
	
	for (x = 0; x < height; x++)		//行
	{	
		for (y = 0; y < width; y++)			//列
		{
			dTemp = sqrt(FD[y * height + x].real() * FD[y * height + x].real() +
				FD[y * height + x].imag() * FD[y * height + x].imag()) / 100;
			if (dTemp > 255)
				dTemp = 255;
			pBits_Spectrum[(height - 1 - x) * width + y] = dTemp;
		}
	}
	delete[]TD;
	delete[]FD;
	delete[]num;
}

//获得扩展图像宽高的幂
void CImageProc::GetPower(int* pW, int* pH)
{
	int width, height;		//傅里叶变换的宽度和高度
	
	width = height = 1;
	*pW = *pH = 0;

	//计算傅立叶变换的宽度和高度的幂
	while (width * 2 < nWidth)
	{
		width *= 2;
		(*pW)++;
	}

	while (height * 2 < nHeight)
	{
		height *= 2;
		(*pH)++;
	}

	(*pW)++;
	(*pH)++;
}


// 逆傅里叶变换函数
//pBits:输出数据
//FD:输入频域数据
void CImageProc::Inverse_Fourier(double* pBits, complex<double>* FD, int pH, int pW)
{
	int pitch;
	GetPitch(&pitch);
	int width, height;
	double dTemp;			//暂存时域计算结果
	int x, y;				//循环变量

	width = 1 << pW;
	height = 1 << pH;
	double* temp = new double[width * height];

	complex<double>* TD = new complex<double>[width * height];

	//y方向的变换
	for (y = 0; y < width; y++)
		IFFT(&FD[y * height], &TD[y * height], pH);

	//纵列变为横行
	for (x = 0; x < height; x++)
		for (y = 0; y < width; y++)
			FD[x * width + y] = TD[y * height + x];

	//x方向变换
	for (x = 0; x < height; x++)
		IFFT(&FD[x * width], &TD[x * width], pW);

	//将逆变换结果的实部写入外部数组
	for (x = 0; x < nHeight; x++)
		for (y = 0; y < nWidth; y++)
			pBits[(nHeight - 1 - x) * pitch + y] = (TD[x * width + y].real() * pow(-1.0, x + y));

	delete []TD;
}


void CImageProc::CreatNewFFTFileHeader(int height, int width)
{
	//重建文件信息头
	int i;
	fft_pBits = new BYTE[height * width]();
	fft_pBFH = new BITMAPFILEHEADER[14];
	fft_pBIH = new BITMAPINFOHEADER[40];

	for (i = 0; i < 14; i++)
		fft_pBFH[i] = pBFH[i];

	for (i = 0; i < 40; i++)
		fft_pBIH[i] = pBIH[i];

	fft_pBFH->bfSize = pBFH->bfSize - nWidth * nHeight + height * width;
	fft_pBIH->biWidth = width;
	fft_pBIH->biHeight = height;
	fft_pBIH->biSizeImage = width * height;	
}


void CImageProc::Max_Min_FFT(double* num, double* max, double* min, int height, int width)
{
	int i;
	*max = DBL_MIN;
	*min = DBL_MAX;

	for (i = 0; i < height * width; i++)
	{
		if (num[i] >= *max)
			*max = num[i];
		else if (num[i] <= *min)
			*min = num[i];
	}
}


// 同态滤波生成函数
void CImageProc::Homo(int pW, int pH)
{
	HomoDlg Filter;
	if (Filter.DoModal() == IDOK) {}
	int D = Filter.D;
	double c = Filter.c;
	double low = Filter.low;
	double high = Filter.high;

	int w = pow(2, pW);//列
	int h = pow(2, pH);//行

	int i, j;
	double Duv = 0;
	double temp = 0;
	for (j = 0; j < h; j++)
	{
		for (i = 0; i < w; i++)
		{
			Duv = pow((i - w / 2), 2) + pow((j - h / 2), 2);
			temp = exp(-c * Duv / pow(D, 2));
			homo[j * w + i] = (high - low) * (1.0 - temp) + low;
		}
	}

	/*for (j = 0; j < w; j++)
	{
		for (i = 0; i < h; i++)
		{
			Duv = pow((i - h / 2), 2) + pow((j - w / 2), 2);
			temp = exp(-c * Duv / pow(D, 2));
			homo[i * w + j] = (high - low) * (1.0 - temp) + low;
		}
	}*/
}

//同态滤波处理函数
//pBits:输入数据
//pFilterBits:滤波后输出数据
void CImageProc::HomoFilter(BYTE* pBits, BYTE* pFilterBits, int pW, int pH)
{
	double* pBits_ln;
	double* pBits_temp_homo;
	int pitch;
	GetPitch(&pitch);
	int x, y;
	int width, height;
	width = 1 << pW;
	height = 1 << pH;

	pBits_ln = new double[width * height];					//对数变换后的数据
	pBits_temp_homo = new double[nHeight * pitch];			//临时存储同态滤波后数据

	//数据取对数
	for (x = 0; x < nHeight * pitch; x++)
		pBits_ln[x] = log(pBits[x] + 1);
	//for (y = 0; y < nHeight; y++)
	//	for (x = 0; x < pitch; x++)
	//		pBits_ln[(nHeight - 1 - y) * pitch + x] = log(pBits[(nHeight - 1 - y) * pitch + x] + 1);//防止0

	//傅立叶变换
	Fourier(pH, pW, pBits_ln, pBits_FFT);

	//同态滤波器核生成
	homo = new double[width * height]();		//为存储同态滤波的数组分配空间
	Homo(pW, pH);

	//相乘操作
	for (x = 0; x < height; x++)
		for (y = 0; y < width; y++)
			pBits_FFT[x * width + y] = complex<double>(pBits_FFT[x * width + y].real() * homo[x * width + y],
				pBits_FFT[x * width + y].imag() * homo[x * width + y]);
	
	//傅立叶逆变换
	Inverse_Fourier(pBits_temp_homo, pBits_FFT, pH, pW);

	//恢复数值
	for (x = 0; x < nHeight * pitch; x++)
		pBits_temp_homo[x] = exp(pBits_temp_homo[x]) - 1;
	//放缩
	double max, min;
	Max_Min_FFT(pBits_temp_homo, &max, &min, nHeight, pitch);

	for (x = 0; x < nHeight * pitch; x++)
		pFilterBits[x] = (pBits_temp_homo[x] - min) * 255 / (max - min);

	delete[]pBits_ln;
	delete[]pBits_temp_homo;
	delete[]homo;
}


// 巴特沃斯高通滤波器
void CImageProc::BHPF(double* pBits_Array, int wp, int hp)
{
	// TODO: 在此处添加实现代码.
	BHPFDlg HF;
	if (HF.DoModal() == IDOK) {
	}
	int Fc0 = HF.bhpf_D0;
	int pow0 = HF.bhpf_n;

	int w = pow(2, wp);//列
	int h = pow(2, hp);//行

	int Duv = 0;
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			Duv = pow((i - h / 2), 2) + pow((j - w / 2), 2);
			pBits_Array[i * w + j] = 1 / (1 + pow(Fc0 / sqrt(Duv), 2 * pow0));
		}
	}
}


// 巴特沃斯低通滤波器
void CImageProc::BLPF(double* pBits_Array, int wp, int hp)
{
	BLPFDlg LF;
	if (LF.DoModal() == IDOK) {}
	int Fc0 = LF.blpf_D0;
	int pow0 = LF.blpf_n;

	int w = pow(2, wp);//列
	int h = pow(2, hp);//行

	int Duv = 0;
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			Duv = pow((i - h / 2), 2) + pow((j - w / 2), 2);
			pBits_Array[i * w + j] = 1 / (1 + pow(sqrt(Duv) / Fc0, 2 * pow0));
		}
	}

}


// 理想高通滤波器
void CImageProc::IHPF(double* pBits_Array, int wp, int hp)
{
	IHPFDlg HF;
	if (HF.DoModal() == IDOK) {
	}
	int Fc0 = HF.ihpf_D0;

	int w = pow(2, wp);//列
	int h = pow(2, hp);//行

	for (int i = 0; i < h; i++)
		for (int j = 0; j < w; j++)
		{
			if (((i - h / 2) * (i - h / 2) + (j - w / 2) * (j - w / 2)) < Fc0 * Fc0)
				pBits_Array[i * w + j] = 0;
			else
				pBits_Array[i * w + j] = 1;
		}
}


// 理想低通滤波器
void CImageProc::ILPF(double* pBits_Array, int wp, int hp)
{
	ILPFDlg LF;
	if (LF.DoModal() == IDOK) {
	}
	int Fc0 = LF.ilpf_D0;

	int w = pow(2, wp);//列
	int h = pow(2, hp);//行

	for (int i = 0; i < h; i++)
		for (int j = 0; j < w; j++)
		{
			if (((i - h / 2) * (i - h / 2) + (j - w / 2) * (j - w / 2)) > Fc0 * Fc0)
				pBits_Array[i * w + j] = 0;
			else
				pBits_Array[i * w + j] = 1;
		}
}


void CImageProc::FreFilter(complex<double>* FD, double* pFilterBits, int wp, int hp)
{
	//原图进行傅里叶变化后的数据pBits_FFT
	int w = pow(2, wp);//列
	int h = pow(2, hp);//行

	int i;
	int j;
	for (i = 0; i < h; i++) {
		for (j = 0; j < w; j++) {
			FD[i * w + j] = complex<double>(FD[i * w + j].real() * pFilterBits[i * w + j], FD[i * w + j].imag() * pFilterBits[i * w + j]);
		}
	}
}

// 计算频谱
void CImageProc::Spectrum(complex<double>* FD, int height, int width)
{
	int x, y;
	double dTemp;
	for (x = 0; x < height; x++)		//行
	{
		for (y = 0; y < width; y++)			//列
		{
			dTemp = sqrt(FD[y * height + x].real() * FD[y * height + x].real() +
				FD[y * height + x].imag() * FD[y * height + x].imag()) / 100;
			if (dTemp > 255)
				dTemp = 255;
			pBits_Spectrum[(height - 1 - x) * width + y] = dTemp;
		}
	}
}

//
double CImageProc::Ellipse(int n, int i, int j)
{
	int X = nWidth / 2;
	int Y = nHeight / 2;
	switch (n)
	{
	case 1://a
		return pow(Y - j, 2) / pow(Y * 0.92, 2) + pow(i - X, 2) / pow(X * 0.69, 2);
		break;
	case 2://b
		return pow(Y - j + 0.0184 * Y, 2) / pow(Y * 0.874, 2) + pow(i - X, 2) / pow(X * 0.6624, 2);
		break;
	case 3://c
		return pow((i - X - 0.22 * X) * cos(72 / 180.0 * pi) + (Y - j) * sin(72 / 180.0 * pi), 2) / pow(Y * 0.31, 2) +
			pow(-(i - X - 0.22 * X) * sin(72 / 180.0 * pi) + (Y - j) * cos(72 / 180.0 * pi), 2) / pow(X * 0.11, 2);
		break;
	case 4://d
		return pow((i - X + 0.22 * X) * cos(108 / 180.0 * pi) + (Y - j) * sin(108 / 180.0 * pi), 2) / pow(Y * 0.41, 2) +
			pow(-(i - X + 0.22 * X) * sin(108 / 180.0 * pi) + (Y - j) * cos(108 / 180.0 * pi), 2) / pow(X * 0.16, 2);
		break;
	case 5://e
		return pow(Y - j - 0.35 * Y, 2) / pow(Y * 0.25, 2) + pow(i - X, 2) / pow(X * 0.21, 2);
		break;
	case 6://f
		return pow(i - X, 2) / pow(X * 0.046, 2) + pow(Y - j - 0.1 * Y, 2) / pow(Y * 0.046, 2);
		break;
	case 7://g
		return pow(i - X, 2) / pow(X * 0.046, 2) + pow(Y - j + 0.1 * Y, 2) / pow(Y * 0.046, 2);
		break;
	case 8://h
		return pow(i - X + 0.08 * X, 2) / pow(X * 0.046, 2) + pow(Y - j + 0.605 * Y, 2) / pow(Y * 0.023, 2);
		break;
	case 9://i
		return pow(i - X, 2) / pow(X * 0.023, 2) + pow(Y - j + 0.605 * Y, 2) / pow(Y * 0.023, 2);
		break;
	case 10://j
		return pow(Y - j + 0.605 * Y, 2) / pow(Y * 0.046, 2) + pow(i - X - 0.06 * X, 2) / pow(X * 0.023, 2);
		break;
	}
}

void CImageProc::SheepLogan(BYTE* pBits)
{
	int pitch;
	GetPitch(&pitch);
	int nNumColor = pBIH->biBitCount;

	for (int j = 0; j < nHeight; j++)
	{
		for (int i = 0; i < nWidth; i++)
		{
			if (nNumColor == 8)
			{
				for (int index = 0; index < 255; index++)
				{
					pQUAD[index].rgbRed = index;
					pQUAD[index].rgbBlue = index;
					pQUAD[index].rgbGreen = index;
				}
				if (Ellipse(1, i, j) > 1)//背景全黑
				{
					pBits[(nHeight - 1 - j) * pitch + i] = 0;//在1号圆以外赋值为全黑0
				}
				else
				{
					if (Ellipse(2, i, j) > 1)
					{
						pBits[(nHeight - 1 - j) * pitch + i] = 255;//在2号圆以外赋值为全白色255
					}
					else//以下圆在头内，有多个圆需要考虑
					{
						pBits[(nHeight - 1 - j) * pitch + i] = (int)(1.2 / 2.0 * 255 + 0.5);//先把2圆内的所有涂成1.02/2.0在255之中比例的灰度
						if (Ellipse(3, i, j) <= 1 || Ellipse(4, i, j) <= 1)
						{
							pBits[(nHeight - 1 - j) * pitch + i] = (int)(0.3 / 2.0 * 255 + 0.5);//在第3或者4个圆之内，涂成1/2在255之中比例的灰度
						}
						if (Ellipse(5, i, j) <= 1 || Ellipse(6, i, j) <= 1 || Ellipse(8, i, j) <= 1 || Ellipse(9, i, j) <= 1 || Ellipse(10, i, j) <= 1)
						{
							pBits[(nHeight - 1 - j) * pitch + i] = (int)(1.45 / 2.0 * 255 + 0.5);//5 6 8 9 10这几个未重叠区域，1.03/2在255之中比例的灰度
						}
						if (Ellipse(4, i, j) <= 1 && Ellipse(5, i, j) <= 1)//45共有区域，且
						{
							pBits[(nHeight - 1 - j) * pitch + i] = (int)(1.01 / 2.0 * 255 + 0.5);//4 5之间，1.01/2在255之中比例的灰度
						}
						if ((Ellipse(5, i, j) <= 1 && Ellipse(6, i, j) <= 1) || Ellipse(7, i, j) <= 1)//5 6之间和7右半内
						{
							pBits[(nHeight - 1 - j) * pitch + i] = (int)(1.6 / 2.0 * 255 + 0.5);//1.04/2在255之中比例的灰度
						}
						if (Ellipse(4, i, j) <= 1 && Ellipse(7, i, j) <= 1)
						{
							pBits[(nHeight - 1 - j) * pitch + i] = (int)(1.02 / 2.0 * 255 + 0.5); // 4 7之间，1.02 / 2在255之中比例的灰度
						}
					}
				}
			}
			else if (nNumColor == 24)
			{
				if (Ellipse(1, i, j) > 1)//背景全黑
				{
					pBits[(nHeight - 1 - j) * pitch + 3 * i] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 1] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 2] = 0;//在1号圆以外赋值为全黑0
				}
				else
				{
					if (Ellipse(2, i, j) > 1)
					{
						pBits[(nHeight - 1 - j) * pitch + 3 * i] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 1] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 2] = 255;//在2号圆以外赋值为全白色255
					}
					else//以下圆在头内，有多个圆需要考虑
					{
						pBits[(nHeight - 1 - j) * pitch + 3 * i] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 1] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 2] = (int)(1.2 / 2.0 * 255 + 0.5);//先把2圆内的所有涂成1.02/2.0在255之中比例的灰度
						if (Ellipse(3, i, j) <= 1 || Ellipse(4, i, j) <= 1)
						{
							pBits[(nHeight - 1 - j) * pitch + 3 * i] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 1] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 2] = (int)(0.3 / 2.0 * 255 + 0.5);//在第3或者4个圆之内，涂成1/2在255之中比例的灰度
						}
						if (Ellipse(5, i, j) <= 1 || Ellipse(6, i, j) <= 1 || Ellipse(8, i, j) <= 1 || Ellipse(9, i, j) <= 1 || Ellipse(10, i, j) <= 1)
						{
							pBits[(nHeight - 1 - j) * pitch + 3 * i] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 1] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 2] = (int)(1.45 / 2.0 * 255 + 0.5);//5 6 8 9 10这几个未重叠区域，1.03/2在255之中比例的灰度
						}
						if (Ellipse(4, i, j) <= 1 && Ellipse(5, i, j) <= 1)//45共有区域，且
						{
							pBits[(nHeight - 1 - j) * pitch + 3 * i] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 1] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 2] = (int)(1.01 / 2.0 * 255 + 0.5);//4 5之间，1.01/2在255之中比例的灰度
						}
						if ((Ellipse(5, i, j) <= 1 && Ellipse(6, i, j) <= 1) || Ellipse(7, i, j) <= 1)//5 6之间和7右半内
						{
							pBits[(nHeight - 1 - j) * pitch + 3 * i] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 1] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 2] = (int)(1.6 / 2.0 * 255 + 0.5);//1.04/2在255之中比例的灰度
						}
						if (Ellipse(4, i, j) <= 1 && Ellipse(7, i, j) <= 1)
						{
							pBits[(nHeight - 1 - j) * pitch + 3 * i] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 1] = pBits[(nHeight - 1 - j) * pitch + 3 * i + 2] = (int)(1.02 / 2.0 * 255 + 0.5); // 4 7之间，1.02 / 2在255之中比例的灰度
						}
					}
				}
			}
		}
	}
}

void CImageProc::DirectBackprojection()
{
	// 创建新的位图信息指针
	double* NpBits = (double*)malloc(sizeof(double)*nWidth * nHeight);
	//初始化
	for (int i = 0; i < nWidth * nHeight; i++)
	{
		NpBits[i] = (double)0;
	}
	//修改调色板
	for (int index=0;index<255;index++)
	{
		pQUAD[index].rgbRed = index;
		pQUAD[index].rgbBlue = index;
		pQUAD[index].rgbGreen = index;
	}
	int pitch;
	GetPitch(&pitch);
	int g[180][1000] = { 0 };
	for (int theta = 0; theta < 180; theta++)
	{
		//计算旋转角度的弧度
		float radians = theta * PI / 180.0f;
		float sinVal = sin(radians);
		float cosVal = cos(radians);
		// 遍历每个像素点
		for (int y = 0; y < nHeight; y++)
		{
			for (int x = 0; x < nWidth; x++)
			{
				int s = sinVal * (y-nHeight /2) + cosVal * (nWidth/2-x);
				g[theta][s + 500] += pBits[(nHeight - 1 - y) * pitch + x];
				//double s = sinVal * (y - nHeight / 2) + cosVal * (nWidth / 2 - x);
				//int s_l = floor(s);
				//int s_h = s_l+1;
				//int ratio = s - s_l;
				//g[theta][s_l + 500] += (pBits[(nHeight - 1 - y) * pitch + x] * ratio);
				//g[theta][s_h + 500] += (pBits[(nHeight - 1 - y) * pitch + x] * (1 - ratio));
			}
		}
	}
	for (int theta = 0; theta < 180; theta++)
	{
		//计算旋转角度的弧度
		float radians = theta * PI / 180.0f;
		float sinVal = sin(radians);
		float cosVal = cos(radians);
		// 遍历每个像素点
		for (int y = 0; y < nHeight; y++)
		{
			for (int x = 0; x < nWidth; x++)
			{
				int s = sinVal * (y - nHeight / 2) + cosVal * (nWidth / 2 - x);
				NpBits[(nHeight - 1 - y) * pitch + x] += g[theta][s+500];
				//double s = sinVal * (y - nHeight / 2) + cosVal * (nWidth / 2 - x);
				//int s_l = floor(s);
				//int s_h = s_l+1;
				//int ratio = (s - s_l) / s;
				//NpBits[(nHeight - 1 - y) * pitch + x] += g[theta][s_l + 500]*ratio+g[theta][s_h + 500]*(1 - ratio);

			}
		}
	}
	// 查找最大值和最小值
	double minValue = INT_MAX;
	double maxValue = 0;
	for (int i = 0; i < nWidth * nHeight; i++)
	{
		minValue = min(minValue, NpBits[i]);
		maxValue = max(maxValue, NpBits[i]);
	}

	// 线性变换到0-255
	for (int i = 0; i < nWidth * nHeight; i++)
	{
		double d = (NpBits[i] - minValue)/(maxValue - minValue);
		pBits[i] = d * 255;
	}
	free(NpBits);
}

//基于中心面片的傅里叶重建函数
void CImageProc::CTFourierReconstruction()
{
	for (int index = 0; index < 255; index++)
	{
		pQUAD[index].rgbRed = index;
		pQUAD[index].rgbBlue = index;
		pQUAD[index].rgbGreen = index;
	}
	int pitch;
	GetPitch(&pitch);
	int length = sqrt(nWidth * nWidth + nHeight * nHeight)+2;
	//double g[180][length] = { 0 };//会报错
	//double g[180][1416] = { 0 };
	//double FFT[1000][1000] = { 0 };
	//double G[180][1416] = { 0 };
	double* g = (double*)malloc(sizeof(double) * length * 180);
	double* FFT= (double*)malloc(sizeof(double) * nWidth * nHeight);
	double* G = (double*)malloc(sizeof(double) * length * 180);
	//初始化
	for (int i = 0; i < length * 180; i++)
	{
		g[i] = 0;
		G[i] = 0;
	}
	for (int i = 0; i < nWidth * nHeight; i++)
	{
		FFT[i] = 0;
	}

	//投影
	for (int theta = 0; theta < 180; theta++)
	{
		//计算旋转角度的弧度
		float radians = theta * PI / 180.0f;
		float sinVal = sin(radians);
		float cosVal = cos(radians);
		// 遍历每个像素点
		for (int y = 0; y < nHeight; y++)
		{
			for (int x = 0; x < nWidth; x++)
			{
				int s = sinVal * (y - nHeight / 2) + cosVal * (nWidth / 2 - x);
				g[theta * length + s + length/2+1] += pBits[(nHeight - 1 - y) * pitch + x];
				//int s_l = floor(s);
				//int s_h = ceil(s);
				//int ratio = (s - s_l) / s;
				//g[theta][s_l + length / 2 + 1] += (pBits[(nHeight - 1 - y) * pitch + x] * ratio);
				//g[theta][s_h + length / 2 + 1] += (pBits[(nHeight - 1 - y) * pitch + x] * (1 - ratio));
			}
		}
	}

	//一维傅里叶变换
	std::vector<float> g1(length); // 一维数组g1[s]
	//cv::Mat bmpMat(length, 180, CV_8UC1); // 假设位图为8位图像
	for (int theta = 0; theta < 180; theta++)
	{
		for (int s = 0; s < length; s++)
		{
			g1[s] = (float)g[theta*length+s + length / 2 + 1];
		}
		cv::Mat gMat(1, length, CV_32F, g1.data());
		cv::Mat fourierTransform;
		cv::dft(gMat, fourierTransform, cv::DFT_ROWS | cv::DFT_COMPLEX_OUTPUT);
		// 获取指向数据的指针
		float* C1pBits = reinterpret_cast<float*>(fourierTransform.data);
		// 使用 pBits 指针访问数据
		for (int i = 0; i < nHeight * nWidth * 2; i += 2)
		{ // 此处以复数两个浮点数为一个元素进行遍历
			// 实部和虚部分别在 pBits[i] 和 pBits[i + 1] 中访问
			float real = C1pBits[i];//断点，可能是因为内存占用太大，访问溢出了，感觉要查一下数组大小是不是对的
			float imag = C1pBits[i + 1];
			G[theta*length+i / 2] = (double)sqrt(real * real + imag * imag);
		}
	}

	//线性插值
	for (int v = 0; v < nHeight; v++)
	{
		for (int u = 0; u < nWidth; u++)
		{
			u = u - nWidth / 2;
			v = nHeight / 2 - v;
			double my_theta = atan2(v, u) / PI * 180;
			double my_s;
			if(v>=0)
				my_s = sqrt(u * u + v * v);
			else
				my_s = -sqrt(u * u + v * v);
			int l_theta = floor(my_theta);
			int h_theta = ceil(my_theta);
			int l_s = floor(my_s);
			int h_s = l_s+1;
			double s_ratio = (my_s - l_s) / my_s;
			double theta_ratio = (my_theta - l_theta) / my_theta;
			/*FFT[u][v] = (G[l_theta][l_s] * s_ratio + G[l_theta][h_s] * (1 - s_ratio)) * theta_ratio
				+ (G[h_theta][l_s] * s_ratio + G[h_theta][h_s] * (1 - s_ratio)) * (1 - theta_ratio);*/
			FFT[v * nWidth + u] = (G[l_theta * length + l_s] * s_ratio + G[l_theta * length + h_s] * (1 - s_ratio)) * theta_ratio
				+ (G[h_theta * length + l_s] * s_ratio + G[h_theta * length + h_s] * (1 - s_ratio)) * (1 - theta_ratio);
		}
	}

	//二维傅里叶逆变换
	// 创建复数数组
	cv::Mat complexArray(1000, 1000, CV_64FC2);
	// 将实数数组的值复制到复数数组的实部
	for (int i = 0; i < 1000; i++) {
		for (int j = 0; j < 1000; j++) {
			complexArray.at<cv::Vec2d>(i, j)[0] = FFT[j * nWidth + i];
		}
	}
	// 执行二维傅里叶逆变换
	cv::Mat inverseTransform;
	cv::idft(complexArray, inverseTransform, cv::DFT_SCALE | cv::DFT_REAL_OUTPUT);
	// 获取指向数据的指针
	float* CpBits = reinterpret_cast<float*>(inverseTransform.data);
	// 使用 pBits 指针访问数据
	for (int i = 0; i < nHeight * nWidth * 2; i += 2)
	{
		float real = CpBits[i];
		float imag = CpBits[i + 1];
		pBits[i / 2] = sqrt(real * real + imag * imag);
	}
	free(g);
	free(FFT);
	free(G);
}
