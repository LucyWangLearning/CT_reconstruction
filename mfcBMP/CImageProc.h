#pragma once
#include "complex"

// CImageProc

using namespace std;

class CImageProc : public CWnd
{
	DECLARE_DYNAMIC(CImageProc)

public:
	HGLOBAL m_hDib;
	BYTE* pDib;
	BITMAPFILEHEADER* pBFH;
	BITMAPINFOHEADER* pBIH;
	RGBQUAD* pQUAD;

	BYTE* pBits;				//原图字节数组
	BYTE* pBits_Line;			//存储线性变换结果的数组
	BYTE* pBits_Global;			//存储全局均衡化结果的数组
	BYTE* pBits_Local;			//存储局部均衡化结果的数组

	BYTE* pBits_Noise;			//存储噪音化结果的数组

	BYTE* pBits_Mean;			//存储均值滤波结果的数组
	BYTE* pBits_Max;			//存储最大值滤波结果的数组
	BYTE* pBits_Median;			//存储中值滤波结果的数组

	BYTE* pBits_Sobel;			//存储sobel算子检测结果的数组
	int* Laplace;				//存储laplace算子检测结果的数组
	BYTE* pBits_Laplace;		//laplace转换后数组

	BYTE* pBits_Add1;			//存储加法运算后的结果
	BYTE* pBits_Add2;
	BYTE* pBits_Multiply;		//存储乘法运算后的结果
	BYTE* pBits_GammaTrans;		//存储幂律变换后的结果

	complex<double>* pBits_FFT;			//存储fft运算后的结果
	BYTE* pBits_IFFT;					//存储ifft运算的结果
	BYTE* pBits_Spectrum;				//存储fft运算后的频谱数据

	BYTE* pBits_IHPF;					//理想高通滤波后结果
	BYTE* pBits_ILPF;					//理想低通滤波后结果
	BYTE* pBits_BHPF;					//巴特沃斯高通滤波后结果
	BYTE* pBits_BLPF;					//巴特沃斯低通滤波后结果
	BYTE* pBits_Homo;					//同态滤波结果

	//BYTE* pBits_P;						//空白位图结果
	
	double* homo;;						//同态滤波器矩阵
	double* ideal_low;					//理想低通矩阵
	double* ideal_high;					//理想高通矩阵
	double* but_low;					//巴特沃斯低通矩阵
	double* but_high;					//巴特沃斯高通矩阵

	int nWidth;
	int nHeight;
	int nNumColors;

	//新位图的文件信息
	HGLOBAL nm_hDib;
	BYTE* npDib;
	BITMAPFILEHEADER* npBFH;
	BITMAPINFOHEADER* npBIH;
	RGBQUAD* npQUAD;
	BYTE* npBits;

	int NWidth;
	int NHeight;
	int NNumColors;

	//fft频谱图文件头信息
	BITMAPFILEHEADER* fft_pBFH;
	BITMAPINFOHEADER* fft_pBIH;
	BYTE* fft_pBits;

	float* projData;						//存放CT重建投影数据的数组
	BYTE* reconData;						//中心面片反投影结果
	
	CImageProc();
	virtual ~CImageProc();

protected:
	DECLARE_MESSAGE_MAP()
public:
	//打开图片，显示图片
	void OpenFile();
	void OpenNewFile();
	void LoadBmp(CString stFileName, HGLOBAL* m_hDib, BYTE** pDib,
		BITMAPFILEHEADER** pBFH, BITMAPINFOHEADER** pBIH, RGBQUAD** pQUAD, BYTE** pBits,
		int* nWidth, int* Height, int* nNumColors);
	void ShowBMP(CDC* pDC, BYTE* pbits, int x, int y, int nWidth, int nHeight, BITMAPINFOHEADER* pBIH);
	void GetPitch(int* pitch);
	void GetNewPitch(int* pitch);
	/*绘制直方图*/
	void GetColor(CClientDC* dc, long x, long y);
	void ShowHistroRGB(int red[], int green[], int blue[], double redratio[], double greenratio[], double blueratio[],
		int nNumColors, int nWidth, int nHeight, BITMAPINFOHEADER* pBIH, BYTE* pBits, RGBQUAD* pQUAD);
	/*计算RGB最值*/
	void Min_MaxRGB(int* RedMax, int* RedMin, int* GreenMax, int* GreenMin, int* BlueMax, int* BlueMin, BYTE* pBits);
	/*线性变换*/
	void LinearTransformation(BYTE* pBits_Line, int* RedMax, int* RedMin, int* GreenMax, int* GreenMin, int* BlueMax, int* BlueMin);
	/*直方图均衡化*/
	void GlobalHistogramProc(double redratio[], double greenratio[], double blueratio[], BYTE* pBits);
	void LocalHistogramProc(int red[], int green[], int blue[], BYTE* pBits);
	/*直方图规格化*/
	void HistogramSpecification(double RedRatio[], double GreenRatio[], double BlueRatio[],
		double nRedRatio[], double nGreenRatio[], double nBlueRatio[]);
	/*添加噪声*/
	void AddSaltPepperNoise();
	void AddImpulseNoise();
	void AddGaussianNoise();
	double generateGaussianNoise(double mu, double sigma);
	/*滤波函数*/
	void MeanFiltering(BYTE* pBits);
	void MedianFiltering(BYTE* pBits);
	void MaxFiltering(BYTE* pBits);
	void QuickSort(int a[], int low, int high);
	/*边缘检测*/
	void SobelFilter(BYTE* pBits);
	void GetSobelArrary(int size, int ax[], int ay[]);
	void LaplaceFilter(BYTE* pBits);
	void GetLaplaceArrary(int size, int a[]);
	void LaplaceTurn(int* pBits);
	void Max_Min_Laplace(int* pBits, int* max, int* min);
	/*图片四则运算*/
	BYTE* AddBmp(BYTE* pbits1, BYTE* pbits2);
	BYTE* MultiplyBmp(BYTE* pbits1, BYTE* pbits2);
	BYTE* gammaTrans(BYTE* pBits);
	/*直接计算sobel算子*/
	/*long int Factorial(int n);
	int Pascal(int k, int n);
	int Smooth(int k, int w);
	int Diff(int k, int w);*/
	void FFT(complex<double>* TD, complex<double>* FD, int r);
	void IFFT(complex<double>* FD, complex<double>* TD, int r);
	//傅立叶变换函数
	void Fourier(int pH, int pW, double* pBits, complex<double> *pBits_FFT);
	// 逆傅里叶变换函数
	void Inverse_Fourier(double* pBits, complex<double>* FD, int pH, int pW);
	//得到扩展后图像的宽高的幂
	void GetPower(int* pW, int* pH);
	
	
	void CreatNewFFTFileHeader(int height, int width);
	void Max_Min_FFT(double* num, double* max, double* min, int height, int weight);
	// 同态滤波生成函数
	void Homo(int pW, int pH);
	void HomoFilter(BYTE* pBits, BYTE* pFilterBits, int pW, int pH);
	// 巴特沃斯高通滤波器
	void BHPF(double* pBits_Array, int wp, int hp);
	// 巴特沃斯低通滤波器
	void BLPF(double* pBits_Array, int wp, int hp);
	// 理想高通滤波器
	void IHPF(double* pBits_Array, int wp, int hp);
	// 理想低通滤波器
	void ILPF(double* pBits_Array, int wp, int hp);
	void FreFilter(complex<double>* FD, double* pFilterBits, int wp, int hp);
	// 计算频谱
	void Spectrum(complex<double>* pBits_FFT, int height, int width);
	//椭圆参数
	double Ellipse(int n, int i, int j);
	//产生S-L头模型
	void SheepLogan(BYTE* pBits);
	//投影函数
	//void GetProjectionData(BYTE* pBits, int width, int height, float* projData);
	//直接反投影
	//BYTE* DirectBackprojection(float* projData, int width, int height);
	//BYTE* DirectBackprojection();
	void DirectBackprojection();
	//基于中心面片的傅里叶重建
	void CTFourierReconstruction();
};


