#include "pch.h"
#include "CDlgHuffman.h"
//
//IMPLEMENT_DYNAMIC(CDlgHuffman, CDialog)
//
//CDlgHuffman::CDlgHuffman(CWnd* pParent /*=NULL*/)
//	: CDialog(CDlgHuffman::IDD, pParent)
//	, m_dEntropy(0)
//	, m_dCodLength(0)
//	, m_dRatio(0)
//	, yasuolv(0)
//{
//	m_dEntropy = 0.0;
//	m_dCodLength = 0.0;
//	m_dRatio = 0.0;
//	HuffmanCodeInit();
//
//}
//
//CDlgHuffman::~CDlgHuffman()
//{
//}
//
//void CDlgHuffman::DoDataExchange(CDataExchange* pDX)
//{
//	CDialog::DoDataExchange(pDX);
//	DDX_Control(pDX, IDC_LIST3, m_lstTable);
//	DDX_Text(pDX, IDC_EDIT1, m_dEntropy);
//	DDX_Text(pDX, IDC_EDIT2, m_dCodLength);
//	DDX_Text(pDX, IDC_EDIT3, m_dRatio);
//	DDX_Text(pDX, IDC_EDIT4, yasuolv);
//}
//
//
//BEGIN_MESSAGE_MAP(CDlgHuffman, CDialog)
//	ON_BN_CLICKED(IDC_BUTTON1, &CDlgHuffman::OnBnClickedButton1)
//	ON_BN_CLICKED(IDC_BUTTON2, &CDlgHuffman::OnBnClickedButton2)
//	ON_BN_CLICKED(IDC_BUTTON3, &CDlgHuffman::OnBnClickedButton3)
//END_MESSAGE_MAP()
//
//
//// CDlgHuffman 消息处理程序
//
//
//BOOL CDlgHuffman::OnInitDialog()
//{
//	CDialog::OnInitDialog();
//	// 循环变量
//
//	return TRUE;  // return TRUE unless you set the focus to a control
//	// 异常:  OCX 属性页应返回 FALSE
//}
//
//
//void CDlgHuffman::OnBnClickedButton1()
//{
//	m_lstTable.DeleteAllItems();
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//	// TODO:  在此添加控件通知处理程序代码
//	LONG i;
//	LONG j;
//	LONG k;
//
//	// 中间变量
//	double dT;
//
//	// 字符串变量
//	CString str2View;
//
//	// 控件 ListCtrl 的 ITEM
//	LV_ITEM lvItem;
//	// 保存控件 ListCtrl 中添加的 ITEM 编号
//	int nItem2View;
//	// 保存计算中间结果的数组
//	double* dTemp;
//
//	// 数组用来存放灰度值和其位置之间的映射
//	int* n4Turn;
//
//	m_dEntropy = 0.0;
//	m_dCodLength = 0.0;
//	m_strCode = new CString[nColorNum];
//	n4Turn = new int[nColorNum];
//	dTemp = new double[nColorNum];
//
//	// 令 dTemp 赋值
//	// 开始的灰度值按灰度值大小排列相同
//	for (i = 0; i < nColorNum; i++)
//	{
//		dTemp[i] = dProba[i];
//		n4Turn[i] = i;
//	}
//
//	// 用冒泡法
//	for (j = 0; j < nColorNum - 1; j++)
//	{
//		for (i = 0; i < nColorNum - j - 1; i++)
//		{
//			if (dTemp[i] > dTemp[i + 1])
//			{
//				dT = dTemp[i];
//				dTemp[i] = dTemp[i + 1];
//				dTemp[i + 1] = dT;
//				// 将 i 和 i+1 灰度的位置值互换
//				for (k = 0; k < nColorNum; k++)
//				{
//					if (n4Turn[k] == i)
//						n4Turn[k] = i + 1;
//					else if (n4Turn[k] == i + 1)
//						n4Turn[k] = i;
//				}
//			}
//		}
//	}
//
//	// 从概率大于 0 处开始编码
//	for (i = 0; i < nColorNum - 1; i++)
//	{
//		if (dTemp[i] > 0)
//			break;
//	}
//
//	for (; i < nColorNum - 1; i++)
//	{
//		// 更新 m_strCode
//		for (k = 0; k < nColorNum; k++)
//		{
//			// 灰度值是否 i
//			if (n4Turn[k] == i)
//			{
//				// 灰度值较小的码字加 1
//				m_strCode[k] = "1" + m_strCode[k];
//			}
//			else if (n4Turn[k] == i + 1)
//			{
//				// 灰度值较小的码字加 0
//				m_strCode[k] = "0" + m_strCode[k];
//			}
//		}
//
//		// 概率最小的两个概率相加，保存在 dTemp[i + 1]中
//		dTemp[i + 1] += dTemp[i];
//		// 改变映射关系
//		for (k = 0; k < nColorNum; k++)
//		{
//			// 将位置为 i 的灰度值 i 改为灰度值 i+1
//			if (n4Turn[k] == i)
//				n4Turn[k] = i + 1;
//		}
//
//		// 重新排序
//		for (j = i + 1; j < nColorNum - 1; j++)
//		{
//			if (dTemp[j] > dTemp[j + 1])
//			{
//				// 互换
//				dT = dTemp[j];
//				dTemp[j] = dTemp[j + 1];
//				dTemp[j + 1] = dT;
//
//				// // 将 i 和 i+1 灰度的位置值互换
//				for (k = 0; k < nColorNum; k++)
//				{
//					if (n4Turn[k] == j)
//						n4Turn[k] = j + 1;
//					else if (n4Turn[k] == j + 1)
//						n4Turn[k] = j;
//				}
//			}
//			else
//				// 退出循环
//				break;
//		}
//	}
//	// 计算图像熵
//	for (i = 0; i < nColorNum; i++)
//	{
//		if (dProba[i] > 0)
//		{
//
//			m_dEntropy -= dProba[i] * log(dProba[i]) / log(2.0);
//		}
//	}
//	// 计算平均码字长度
//	for (i = 0; i < nColorNum; i++)
//	{
//		// 累加
//		m_dCodLength += dProba[i] * m_strCode[i].GetLength();
//	}
//
//	// 计算编码效率
//	m_dRatio = m_dEntropy / m_dCodLength;
//	//计算压缩率
//	yasuolv = m_dCodLength / 8;
//	UpdateData(FALSE);
//
//
//
//	m_lstTable.ModifyStyle(LVS_TYPEMASK, LVS_REPORT);
//	// TODO:  在此添加额外的初始化
//	m_lstTable.InsertColumn(0, "灰度值", LVCFMT_LEFT, 60, 0);
//	m_lstTable.InsertColumn(1, "概率值", LVCFMT_LEFT, 78, 0);
//	m_lstTable.InsertColumn(2, "哈夫曼编码", LVCFMT_LEFT, 110, 1);
//	m_lstTable.InsertColumn(3, "码字长度", LVCFMT_LEFT, 78, 2);
//	// 设置样式为文本
//	lvItem.mask = LVIF_TEXT;
//	// 添加显示
//	for (i = 0; i < nColorNum; i++)
//	{
//		// 第一列显示
//		lvItem.iItem = m_lstTable.GetItemCount();
//		str2View.Format("%u", i);
//		lvItem.iSubItem = 0;
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str2View;
//		nItem2View = m_lstTable.InsertItem(&lvItem);
//
//		// 其他列显示
//		lvItem.iItem = nItem2View;
//
//		// 添加灰度值的概率值
//		lvItem.iSubItem = 1;
//		str2View.Format("%f", dProba[i]);
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str2View;
//		m_lstTable.SetItem(&lvItem);
//
//		// 添加哈夫曼编码
//		lvItem.iSubItem = 2;
//		lvItem.pszText = (LPTSTR)(LPCTSTR)m_strCode[i];
//		m_lstTable.SetItem(&lvItem);
//
//		// 添加码字长度
//		lvItem.iSubItem = 3;
//		str2View.Format("%u", m_strCode[i].GetLength());
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str2View;
//		m_lstTable.SetItem(&lvItem);
//	}
//
//
//	delete n4Turn;
//	delete dTemp;
//	m_dEntropy = 0.0;
//	m_dCodLength = 0.0;
//	m_dRatio = 0.0;
//
//}
//
//
//void CDlgHuffman::OnBnClickedButton2()
//{
//	m_lstTable.DeleteAllItems();
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//
//	// TODO:  在此添加控件通知处理程序代码
//	// 初始化变量
//
//	// 字符串变量
//
//	CString str;
//	str = "1";
//
//	// 循环变量
//	LONG i;
//	LONG j;
//	// 控件 ListCtrl 的 ITEM
//	LV_ITEM lvItem;
//	// 保存控件 ListCtrl 中添加的 ITEM 编号
//	int nItem2View;
//
//	// 中间变量
//	double dT;
//	LONG lTemp;
//
//	// 保存计算中间结果的数组
//	double* dTemp;
//	dTemp = new double[nColorNum];
//
//	// 数组用来存放灰度值和其位置之间的映射
//	LONG* l4Turn;
//	l4Turn = new LONG[nColorNum];
//
//	// 当前编码区间的概率和
//	double dAccum;
//	dAccum = 1.0;
//	// 已经编码灰度值概率的统计和
//	double dSum;
//	dSum = 0;
//
//	// 已编码灰度值
//	LONG lCount = 0;
//
//	// 起始位置
//	LONG lBegin;
//
//	// 指示编码是否已经完成一段
//	BOOL* bFinished;
//	bFinished = new BOOL[nColorNum];
//
//	// 分配内存
//	m_strCode = new CString[nColorNum];
//	for (i = 0; i < nColorNum; i++)
//	{
//
//		// 初始化为 FALSE
//		bFinished[i] = FALSE;
//		// 将概率赋值 dTemp 数组
//		dTemp[i] = dProba[i];
//
//		// 按灰度值大小顺序排列
//		l4Turn[i] = i;
//
//	}
//
//	for (j = 0; j < nColorNum - 1; j++)
//		for (i = 0; i < nColorNum - j - 1; i++)
//			if (dTemp[i] > dTemp[i + 1])
//			{
//				// 互换
//				dT = dTemp[i];
//				dTemp[i] = dTemp[i + 1];
//				dTemp[i + 1] = dT;
//
//				// 将 i 和 i+1 灰度的位置值互换
//				lTemp = l4Turn[i];
//				l4Turn[i] = l4Turn[i + 1];
//				l4Turn[i + 1] = lTemp;
//
//			}
//
//
//
//	// 从概率大于 0 处开始编码
//	for (lBegin = 0; lBegin < nColorNum - 1; lBegin++)
//		if (dTemp[lBegin] > 0)
//			break;
//	// 开始编码
//	while (lCount < nColorNum)
//	{
//		// 从概率大于零的灰度值开始编码
//		lCount = lBegin;
//
//		// 对区间进行分割，对每个区间的灰度值编码
//		for (i = lBegin; i < nColorNum; i++)
//		{
//			// 判断是否编码完成
//			if (bFinished[i] == FALSE)
//			{
//				// 增加当前编码区间的概率综合
//				dSum += dTemp[i];
//
//				// 判断是否超出总和的一半
//				if (dSum > dAccum / 2.0)
//				{
//					// 超出，追加的字符改为 0
//					str = "0";
//				}
//
//				// 追加字符
//				m_strCode[l4Turn[i]] = m_strCode[l4Turn[i]] + str;
//
//				// 判断是否编码完一段
//				if (dSum == dAccum)
//				{
//					// 完成一部分编码，重新计算 dAccum
//
//					// 初始化 dSum 为 0
//					dSum = 0;
//
//					// 判断是不是对所有灰度值已经编码一遍
//					if (i == nColorNum - 1)
//						j = lBegin;
//					else
//						j = i + 1;
//
//					// 保存 j 值
//					lTemp = j;
//					str = m_strCode[l4Turn[j]];
//
//					// 计算下一编码区间的概率总和
//					dAccum = 0;
//					for (; j < nColorNum; j++)
//					{
//						// 判断是否是同一段编码
//						if ((m_strCode[l4Turn[j]].Right(1) != str.Right(1))
//							|| (m_strCode[l4Turn[j]].GetLength() != str.GetLength()))
//							break;
//						// 当前区间的概率总和增加
//						dAccum += dTemp[j];
//					}
//
//					// 码字增加值为 1
//					str = "1";
//
//					// 判断该段编码已经完成
//					if (lTemp + 1 == j)
//						bFinished[lTemp] = TRUE;
//				}
//			}
//			else
//			{
//				// 开始下一轮编码
//				lCount++;
//
//				// 重新赋 2dSum 为 0
//				dSum = 0;
//
//				// 判断是不是对所有灰度值已经编码一遍
//				if (i == nColorNum - 1)
//					j = lBegin;
//				else
//					j = i + 1;
//
//				// 保存 j 值
//				lTemp = j;
//				str = m_strCode[l4Turn[j]];
//
//				// 计算下一编码区间的概率总和
//				dAccum = 0;
//				for (; j < nColorNum; j++)
//				{
//					// 判断是否是同一段编码
//					if ((m_strCode[l4Turn[j]].Right(1) != str.Right(1))
//						|| (m_strCode[l4Turn[j]].GetLength() != str.GetLength()))
//					{
//						break;
//					}
//
//					// 累加
//					dAccum += dTemp[j];
//				}
//
//				str = "1";
//
//				// 判断该段编码已经完成
//				if (lTemp + 1 == j)
//					bFinished[lTemp] = TRUE;
//			}
//		}
//	}
//
//	// 计算图像熵
//	for (i = 0; i < nColorNum; i++)
//	{
//		// 判断概率是否大于 0
//		if (dProba[i] > 0)
//		{
//			// 计算图像熵
//			m_dEntropy -= dProba[i] * log(dProba[i]) / log(2.0);
//		}
//	}
//
//	// 计算平均码字长度
//	for (i = 0; i < nColorNum; i++)
//	{
//		// 累加
//		m_dCodLength += dProba[i] * m_strCode[i].GetLength();
//	}
//
//	// 计算编码效率
//	m_dRatio = m_dEntropy / m_dCodLength;
//	//计算压缩率
//	yasuolv = m_dCodLength / 8;
//	// 保存变动
//	UpdateData(FALSE);
//	// 设置 List 控件样式
//	m_lstTable.ModifyStyle(LVS_TYPEMASK, LVS_REPORT);
//
//	// 给 List 控件添加 Header
//	m_lstTable.InsertColumn(0, "灰度值", LVCFMT_LEFT, 60, 0);
//	m_lstTable.InsertColumn(1, "灰度值概率", LVCFMT_LEFT, 78, 0);
//	m_lstTable.InsertColumn(2, "香农－弗诺编码", LVCFMT_LEFT, 110, 1);
//	m_lstTable.InsertColumn(3, "码字长度", LVCFMT_LEFT, 78, 2);
//
//	// 设置样式为文本
//	lvItem.mask = LVIF_TEXT;
//
//	// 添加显示
//	for (i = 0; i < nColorNum; i++)
//	{
//		// 第一列显示
//		lvItem.iItem = m_lstTable.GetItemCount();
//		str.Format("%u", i);
//		lvItem.iSubItem = 0;
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str;
//		nItem2View = m_lstTable.InsertItem(&lvItem);
//
//		// 其他列显示
//		lvItem.iItem = nItem2View;
//
//		// 添加灰度值出现的频率
//		lvItem.iSubItem = 1;
//		str.Format("%f", dProba[i]);
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str;
//		m_lstTable.SetItem(&lvItem);
//
//		// 添加香农－弗诺编码
//		lvItem.iSubItem = 2;
//		lvItem.pszText = (LPTSTR)(LPCTSTR)m_strCode[i];
//		m_lstTable.SetItem(&lvItem);
//
//		// 添加码字长度
//		lvItem.iSubItem = 3;
//		str.Format("%u", m_strCode[i].GetLength());
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str;
//		m_lstTable.SetItem(&lvItem);
//	}
//	delete l4Turn;
//	delete dTemp;
//	delete bFinished;
//	m_dEntropy = 0.0;
//	m_dCodLength = 0.0;
//	m_dRatio = 0.0;
//}
//
//
//void CDlgHuffman::OnBnClickedButton3()
//{
//	// TODO:  在此添加控件通知处理程序代码
//	m_lstTable.DeleteAllItems();
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//	m_lstTable.DeleteColumn(0);
//	LV_ITEM lvItem;
//	int nItem2View;
//	CString str2View;
//	int i, j, k, a, b;
//
//
//
//	for (i = 0; i < 256; i++)
//
//	{//创建初始节点
//
//
//		if (Num[i] > 0)
//
//		{
//
//			node[NodeNum].color = i;
//
//			node[NodeNum].num = Num[i];
//
//			node[NodeNum].lson = node[NodeNum].rson = -1;	//叶子节点无左右儿子
//
//			NodeNum++;
//
//		}
//
//	}
//	while (1)
//
//	{	//找到两个值最小的节点，合并成为新的节点
//
//		a = MinNode();
//
//		if (a == -1)
//
//			break;
//
//		b = MinNode();
//
//		if (b == -1)
//
//			break;
//
//
//
//		//构建新节点
//
//		node[NodeNum].color = -1;
//
//		node[NodeNum].num = node[a].num + node[b].num;
//
//		node[NodeNum].lson = a;
//
//		node[NodeNum].rson = b;
//
//		NodeNum++;
//
//		//node[a].mark = node[b].mark = 1;
//
//	}
//	//根据建好的Huffman树编码(深搜实现)
//
//	dfs(NodeStart, 0);
//	// 计算图像熵
//	for (i = 0; i < nColorNum; i++)
//	{
//		if (dProba[i] > 0)
//		{
//
//			m_dEntropy -= dProba[i] * log(dProba[i]) / log(2.0);
//		}
//	}
//	// 计算平均码字长度
//	for (i = 0; i < nColorNum; i++)
//		m_dCodLength += CodeLen[i] * dProba[i];
//
//	// 计算编码效率
//	m_dRatio = m_dEntropy / m_dCodLength;
//	//计算压缩率
//	yasuolv = m_dCodLength / 8;
//	UpdateData(FALSE);
//
//	m_lstTable.ModifyStyle(LVS_TYPEMASK, LVS_REPORT);
//	// TODO:  在此添加额外的初始化
//	m_lstTable.InsertColumn(0, "灰度值", LVCFMT_LEFT, 60, 0);
//	m_lstTable.InsertColumn(1, "概率值", LVCFMT_LEFT, 78, 0);
//	m_lstTable.InsertColumn(2, "哈夫曼编码", LVCFMT_LEFT, 110, 1);
//	m_lstTable.InsertColumn(3, "码字长度", LVCFMT_LEFT, 78, 2);
//	// 设置样式为文本
//	lvItem.mask = LVIF_TEXT;
//	for (i = 0; i < nColorNum; i++)
//	{
//		// 第一列显示
//		lvItem.iItem = m_lstTable.GetItemCount();
//		str2View.Format("%u", i);
//		lvItem.iSubItem = 0;
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str2View;
//		nItem2View = m_lstTable.InsertItem(&lvItem);
//
//		// 其他列显示
//		lvItem.iItem = nItem2View;
//
//		// 添加灰度值的概率值
//		lvItem.iSubItem = 1;
//		str2View.Format("%f", dProba[i]);
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str2View;
//		m_lstTable.SetItem(&lvItem);
//
//		// 添加哈夫曼编码
//		lvItem.iSubItem = 2;
//		lvItem.pszText = (LPTSTR)(LPCTSTR)CodeStr[i];
//		m_lstTable.SetItem(&lvItem);
//
//
//		lvItem.iSubItem = 3;
//		str2View.Format("%u", CodeLen[i]);
//		lvItem.pszText = (LPTSTR)(LPCTSTR)str2View;
//		m_lstTable.SetItem(&lvItem);
//	}
//
//	m_dEntropy = 0.0;
//	m_dCodLength = 0.0;
//	m_dRatio = 0.0;
//
//}
//void CDlgHuffman::HuffmanCodeInit()
//{
//	int i;//初始化哈夫曼树
//
//	for (i = 0; i < 600; i++)
//
//	{
//
//		node[i].color = -1;
//
//		node[i].lson = node[i].rson = -1;
//
//		node[i].num = -1;
//
//		node[i].mark = 0;
//
//	}
//
//	NodeNum = 0;
//
//}
//
//char CodeTmp[300];
//
//
//
//int CDlgHuffman::MinNode()
//
//{
//
//	int i, j = -1;
//
//	for (i = 0; i < NodeNum; i++)
//
//		if (!node[i].mark)
//
//			if (j == -1 || node[i].num < node[j].num)
//
//				j = i;
//
//	if (j != -1)
//
//	{
//
//		NodeStart = j;
//
//		node[j].mark = 1;
//
//	}
//
//	return j;
//
//}
//
//
//
//void CDlgHuffman::dfs(int pos, int len)
//{
//	//遍历左儿子
//
//	if (node[pos].lson != -1)
//
//	{
//
//		CodeTmp[len] = '1';
//
//		dfs(node[pos].lson, len + 1);
//
//	}
//
//	else
//
//	{
//
//		if (node[pos].color != -1)
//
//		{
//
//			CodeLen[node[pos].color] = len;
//
//			CodeTmp[len] = '\0';
//
//			strcpy_s(CodeStr[node[pos].color], CodeTmp);
//
//		}
//
//	}
//
//
//
//	//遍历右儿子
//
//	if (node[pos].lson != -1)
//
//	{
//
//		CodeTmp[len] = '0';
//
//		dfs(node[pos].rson, len + 1);
//
//	}
//
//	else {
//
//		if (node[pos].color != -1)
//
//		{
//
//			CodeLen[node[pos].color] = len;
//
//			CodeTmp[len] = '\0';
//
//			strcpy_s(CodeStr[node[pos].color], CodeTmp);
//
//		}
//
//	}
//}


