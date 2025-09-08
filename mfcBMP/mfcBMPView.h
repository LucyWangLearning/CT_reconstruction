
// mfcBMPView.h: CmfcBMPView 类的接口
//

#pragma once


class CmfcBMPView : public CView
{
protected: // 仅从序列化创建
	CmfcBMPView() noexcept;
	DECLARE_DYNCREATE(CmfcBMPView)

// 特性
public:
	CmfcBMPDoc* GetDocument() const;

// 操作
public:
	double RedRatio[256], GreenRatio[256], BlueRatio[256];
	double nRedRatio[256], nGreenRatio[256], nBlueRatio[256];
	int RedMax, GreenMax, BlueMax;
	int RedMin, GreenMin, BlueMin;
	//int SumRedPix, SumGreenPix, SumBluePix;

// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~CmfcBMPView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnZftYt();
	afx_msg void OnDysLine();
	afx_msg void OnDysGlobal();
	afx_msg void OnDysLocal();
	afx_msg void OnDysSpecify();
	afx_msg void OnPepper();
	afx_msg void OnImpulse();
	afx_msg void OnGaussian();
	afx_msg void OnMean();
	afx_msg void OnMax();
	afx_msg void OnMedian();
	afx_msg void OnSobel();
	afx_msg void OnLaplace();
	afx_msg void OnAdd();
	afx_msg void OnMultiply();
	afx_msg void OnGamma();
	afx_msg void OnFft();
	afx_msg void OnHomo();
	afx_msg void OnButHigh();
	afx_msg void OnButLow();
	afx_msg void OnIdealHigh();
	afx_msg void OnIdealLow();
	afx_msg void OnCode();
	afx_msg void OnSlmodel();
	afx_msg void OnDbproject();
	afx_msg void OnCbproject();
};

#ifndef _DEBUG  // mfcBMPView.cpp 中的调试版本
inline CmfcBMPDoc* CmfcBMPView::GetDocument() const
   { return reinterpret_cast<CmfcBMPDoc*>(m_pDocument); }
#endif

